#ifndef CPPAGENT_NODEBASE_H
#define CPPAGENT_NODEBASE_H

#include <QObject>
#include <QStringList>
#include "common/Types.h"

namespace CppAgent {

class SharedContext;
class MessageBus;

struct PortDefinition {
    QString      name;
    PortDataType type   = PortDataType::Any;
    PortDirection direction = PortDirection::Input;
};

/// Abstract base for all workflow node types.
/// Subclasses implement execute() — called by WorkflowEngine on a worker thread.
class NodeBase : public QObject {
    Q_OBJECT
public:
    explicit NodeBase(const NodeDescriptor& descriptor,
                      SharedContext* context,
                      MessageBus* bus,
                      QObject* parent = nullptr);

    virtual ~NodeBase() = default;

    QString nodeId() const { return m_descriptor.id; }
    QString nodeType() const { return m_descriptor.type; }
    NodeState state() const { return m_state; }

    virtual QList<PortDefinition> inputPorts() const  { return {}; }
    virtual QList<PortDefinition> outputPorts() const { return {}; }

    /// Called by the engine to run this node. Must emit finished() or
    /// errorOccurred() exactly once when done.
    virtual void execute(const QHash<QString, DataPacket>& inputs) = 0;

    /// Fallback when a required input fails. Override to provide
    /// graceful degradation instead of simply failing.
    virtual void handleMissingInput(const QString& portName) { Q_UNUSED(portName); }

signals:
    void stateChanged(const QString& nodeId, NodeState state);
    void finished(const QString& nodeId, const DataPacket& output);
    void errorOccurred(const QString& nodeId, const QString& message);
    void logMessage(const QString& nodeId, LogLevel level, const QString& msg);

protected:
    void setState(NodeState s);

    NodeDescriptor  m_descriptor;
    SharedContext*  m_sharedContext = nullptr;
    MessageBus*     m_messageBus    = nullptr;
    NodeState       m_state = NodeState::Idle;
};

} // namespace CppAgent

#endif // CPPAGENT_NODEBASE_H
