#ifndef CPPAGENT_AGENT_H
#define CPPAGENT_AGENT_H

#include <QObject>
#include <QThread>
#include "common/Types.h"

namespace CppAgent {

class SharedContext;
class WorkflowEngine;

/// Represents a single AI agent with its own execution thread.
/// Each agent owns a WorkflowEngine and communicates via MessageBus.
class Agent : public QObject {
    Q_OBJECT
public:
    explicit Agent(const AgentConfig& config,
                   SharedContext* context,
                   QObject* parent = nullptr);
    ~Agent() override;

    QString     id()    const { return m_config.id; }
    QString     name()  const { return m_config.name; }
    AgentState  state() const { return m_state; }
    AgentConfig config() const { return m_config; }

public slots:
    void start();
    void pause();
    void resume();
    void stop();
    void sendInput(const QJsonObject& input);

signals:
    void stateChanged(const QString& agentId, AgentState newState);
    void logMessage(const QString& agentId, LogLevel level, const QString& message);
    void outputGenerated(const QString& agentId, const QJsonObject& output);
    void errorOccurred(const QString& agentId, const QString& error);

private:
    void setState(AgentState s);
    void runLoop();

    AgentConfig     m_config;
    AgentState      m_state = AgentState::Idle;
    SharedContext*  m_sharedContext = nullptr;
    QThread*        m_workerThread = nullptr;
    bool            m_stopRequested = false;
};

} // namespace CppAgent

#endif // CPPAGENT_AGENT_H
