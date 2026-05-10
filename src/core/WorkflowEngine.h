#ifndef CPPAGENT_WORKFLOWENGINE_H
#define CPPAGENT_WORKFLOWENGINE_H

#include <QObject>
#include <QHash>
#include <QQueue>
#include "common/Types.h"

namespace CppAgent {

class MessageBus;
class SharedContext;

/// Parses a WorkflowDescriptor (DAG) and executes nodes in topological order.
/// Parallel branches are dispatched via QtConcurrent.
/// Emits signals so the UI can visualize execution progress in real-time.
class WorkflowEngine : public QObject {
    Q_OBJECT
public:
    explicit WorkflowEngine(MessageBus* bus,
                            SharedContext* context,
                            QObject* parent = nullptr);

    bool loadWorkflow(const WorkflowDescriptor& wf);
    void execute();
    void pause();
    void resume();
    void stop();
    void step(); // single-step (breakpoint mode)

    bool isRunning() const { return m_running; }
    bool isPaused() const { return m_paused; }
    WorkflowDescriptor workflow() const { return m_workflow; }

signals:
    void nodeStateChanged(const QString& nodeId, NodeState state);
    void nodeOutputReady(const QString& nodeId, const DataPacket& output);
    void executionStarted();
    void executionPaused();
    void executionResumed();
    void executionFinished();
    void executionError(const QString& nodeId, const QString& error);

private:
    void buildExecutionPlan();
    void executeNextBatch();
    void onNodeFinished(const QString& nodeId, bool success, const DataPacket& output);
    QList<NodeDescriptor> getReadyNodes() const;

    WorkflowDescriptor           m_workflow;
    QHash<QString, NodeState>    m_nodeStates;
    QHash<QString, DataPacket>   m_nodeOutputs;
    QHash<QString, QStringList>  m_dependencies;   // nodeId -> ids it depends on
    QHash<QString, QStringList>  m_dependents;     // nodeId -> ids that depend on it
    QQueue<QString>              m_executionQueue;
    MessageBus*   m_bus      = nullptr;
    SharedContext* m_context  = nullptr;
    bool m_running = false;
    bool m_paused  = false;
    bool m_stopRequested = false;
    int  m_activeNodeCount = 0;
};

} // namespace CppAgent

#endif // CPPAGENT_WORKFLOWENGINE_H
