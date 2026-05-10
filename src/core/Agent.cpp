#include "Agent.h"
#include "SharedContext.h"
#include "WorkflowEngine.h"
#include "MessageBus.h"
#include "common/Constants.h"
#include <QTimer>

namespace CppAgent {

Agent::Agent(const AgentConfig& config, SharedContext* context, QObject* parent)
    : QObject(parent)
    , m_config(config)
    , m_sharedContext(context)
{
    m_workerThread = new QThread(this);
    m_workerThread->setObjectName(QString("Agent_%1").arg(m_config.id));
}

Agent::~Agent()
{
    stop();
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait(5000);
    }
}

void Agent::setState(AgentState s)
{
    if (m_state == s) return;
    m_state = s;
    emit stateChanged(m_config.id, m_state);

    MessageBus::instance()->publish(
        Constants::TOPIC_AGENT_STATE,
        {{"agentId", m_config.id}, {"state", agentStateToString(m_state)}}
    );
}

void Agent::start()
{
    if (m_state == AgentState::Running) return;
    setState(AgentState::Running);
    m_stopRequested = false;

    // Move this agent to its worker thread for isolation
    this->moveToThread(m_workerThread);
    m_workerThread->start();

    emit logMessage(m_config.id, LogLevel::Info,
                    QString("Agent '%1' started on thread '%2'")
                        .arg(m_config.name, m_workerThread->objectName()));

    // Kick off the main execution loop
    QMetaObject::invokeMethod(this, &Agent::runLoop, Qt::QueuedConnection);
}

void Agent::pause()
{
    if (m_state != AgentState::Running) return;
    setState(AgentState::Paused);
    emit logMessage(m_config.id, LogLevel::Info, "Agent paused");
}

void Agent::resume()
{
    if (m_state != AgentState::Paused) return;
    setState(AgentState::Running);
    emit logMessage(m_config.id, LogLevel::Info, "Agent resumed");
}

void Agent::stop()
{
    if (m_state == AgentState::Idle || m_state == AgentState::Completed) return;
    m_stopRequested = true;
    setState(AgentState::Idle);
    emit logMessage(m_config.id, LogLevel::Info, "Agent stopped");
}

void Agent::sendInput(const QJsonObject& input)
{
    if (m_state != AgentState::WaitingForInput) return;
    m_sharedContext->put(QString("input.%1").arg(m_config.id), input);
    setState(AgentState::Running);
}

void Agent::runLoop()
{
    // ── Main agent loop (runs in worker thread) ─────────────────
    emit logMessage(m_config.id, LogLevel::Debug, "Workflow loop started");

    if (!m_config.workflowFile.isEmpty()) {
        auto wf = WorkflowDescriptor::loadFromFile(m_config.workflowFile);
        if (!wf.nodes.isEmpty()) {
            auto* engine = new WorkflowEngine(MessageBus::instance(),
                                              m_sharedContext, this);
            engine->loadWorkflow(wf);

            // Forward engine signals
            connect(engine, &WorkflowEngine::executionFinished, this, [this]() {
                emit logMessage(m_config.id, LogLevel::Info, "Workflow completed");
                setState(AgentState::Completed);
            });
            connect(engine, &WorkflowEngine::executionError, this, [this](const QString& nid, const QString& err) {
                emit logMessage(m_config.id, LogLevel::Error,
                                QString("Node '%1' error: %2").arg(nid, err));
                emit errorOccurred(m_config.id, err);
                setState(AgentState::Error);
            });

            engine->execute();
        }
    }

    if (!m_stopRequested) {
        setState(AgentState::Completed);
        emit logMessage(m_config.id, LogLevel::Info, "Workflow loop finished");
    }
}

} // namespace CppAgent
