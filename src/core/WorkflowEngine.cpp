#include "WorkflowEngine.h"
#include "MessageBus.h"
#include "SharedContext.h"
#include "common/Constants.h"
#include <QtConcurrent/QtConcurrent>
#include <QDebug>

namespace CppAgent {

WorkflowEngine::WorkflowEngine(MessageBus* bus, SharedContext* context, QObject* parent)
    : QObject(parent)
    , m_bus(bus)
    , m_context(context)
{
}

bool WorkflowEngine::loadWorkflow(const WorkflowDescriptor& wf)
{
    m_workflow = wf;
    m_nodeStates.clear();
    m_nodeOutputs.clear();
    m_dependencies.clear();
    m_dependents.clear();
    m_executionQueue.clear();

    // Build dependency graph from connections
    for (const auto& conn : wf.connections) {
        m_dependencies[conn.targetNodeId].append(conn.sourceNodeId);
        m_dependents[conn.sourceNodeId].append(conn.targetNodeId);
    }

    // Initialize all nodes to Idle
    for (const auto& node : wf.nodes) {
        m_nodeStates[node.id] = NodeState::Idle;
        if (!m_dependencies.contains(node.id)) {
            m_dependencies[node.id] = {};
        }
    }

    return true;
}

void WorkflowEngine::buildExecutionPlan()
{
    m_executionQueue.clear();

    // Enqueue all nodes with zero dependencies (start nodes)
    for (auto it = m_dependencies.constBegin(); it != m_dependencies.constEnd(); ++it) {
        if (it.value().isEmpty()) {
            m_executionQueue.enqueue(it.key());
            m_nodeStates[it.key()] = NodeState::Queued;
        }
    }
}

void WorkflowEngine::execute()
{
    if (m_running) return;
    m_running = true;
    m_paused = false;
    m_stopRequested = false;

    emit executionStarted();
    buildExecutionPlan();
    executeNextBatch();
}

void WorkflowEngine::pause()
{
    m_paused = true;
    emit executionPaused();
}

void WorkflowEngine::resume()
{
    m_paused = false;
    emit executionResumed();
    executeNextBatch();
}

void WorkflowEngine::stop()
{
    m_stopRequested = true;
    m_running = false;
    emit executionFinished();
}

void WorkflowEngine::step()
{
    // Single-step: enqueue one node, execute it, then pause
    auto ready = getReadyNodes();
    if (!ready.isEmpty()) {
        auto& node = ready.first();
        m_executionQueue.enqueue(node.id);
    }
    executeNextBatch();
    m_paused = true;
}

QList<NodeDescriptor> WorkflowEngine::getReadyNodes() const
{
    // Nodes that are Idle and have all dependencies satisfied (Success/Skipped)
    QList<NodeDescriptor> ready;
    for (const auto& node : m_workflow.nodes) {
        if (m_nodeStates.value(node.id) != NodeState::Idle) continue;

        bool allDepsReady = true;
        for (const auto& depId : m_dependencies.value(node.id)) {
            NodeState depState = m_nodeStates.value(depId, NodeState::Failed);
            if (depState != NodeState::Success && depState != NodeState::Skipped) {
                allDepsReady = false;
                break;
            }
        }
        if (allDepsReady) {
            ready.append(node);
        }
    }
    return ready;
}

void WorkflowEngine::executeNextBatch()
{
    if (m_paused || m_stopRequested) return;

    // Collect all nodes currently ready to run
    auto readyNodes = getReadyNodes();
    if (readyNodes.isEmpty() && m_activeNodeCount == 0) {
        m_running = false;
        emit executionFinished();
        return;
    }

    for (const auto& node : readyNodes) {
        m_nodeStates[node.id] = NodeState::Running;
        m_activeNodeCount++;
        emit nodeStateChanged(node.id, NodeState::Running);

        // Execute node asynchronously
        QtConcurrent::run([this, node]() {
            // ── Node execution (placeholder — real logic in node subclasses) ──
            // In the full system, NodeRegistry would instantiate the proper
            // node type and call its execute() method.
            //
            // For now, we just simulate success after a brief delay.
            QThread::msleep(50);

            DataPacket output;
            output.sourceNodeId   = node.id;
            output.sourcePortName = "default";

            // Publish node result
            QJsonObject payload;
            payload["nodeId"] = node.id;
            payload["state"]  = nodeStateToString(NodeState::Success);
            m_bus->publish(Constants::TOPIC_NODE_STATE, payload);

            // Use QMetaObject to safely update state from worker thread
            QMetaObject::invokeMethod(this, [this, nodeId = node.id, output]() {
                onNodeFinished(nodeId, true, output);
            }, Qt::QueuedConnection);
        });
    }
}

void WorkflowEngine::onNodeFinished(const QString& nodeId, bool success, const DataPacket& output)
{
    m_nodeStates[nodeId] = success ? NodeState::Success : NodeState::Failed;
    m_activeNodeCount--;

    emit nodeStateChanged(nodeId, m_nodeStates[nodeId]);

    if (!success) {
        emit executionError(nodeId, QString("Node '%1' failed").arg(nodeId));
        m_running = false;
        return;
    }

    m_nodeOutputs[nodeId] = output;
    emit nodeOutputReady(nodeId, output);

    // Kick off next batch (dependent nodes may now be ready)
    executeNextBatch();
}

} // namespace CppAgent
