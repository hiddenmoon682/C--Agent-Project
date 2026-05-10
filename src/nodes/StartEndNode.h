#ifndef CPPAGENT_STARTENDNODE_H
#define CPPAGENT_STARTENDNODE_H

#include "NodeBase.h"

namespace CppAgent {

/// Start node: entry point of a workflow. Has no inputs, one output.
/// Emits a configurable initial payload.
class StartNode : public NodeBase {
    Q_OBJECT
public:
    explicit StartNode(const NodeDescriptor& descriptor,
                       SharedContext* context,
                       MessageBus* bus,
                       QObject* parent = nullptr);

    QList<PortDefinition> outputPorts() const override;
    void execute(const QHash<QString, DataPacket>& inputs) override;
};

/// End node: terminal point of a workflow. Has one input, no outputs.
/// Logs the final payload and marks the workflow complete.
class EndNode : public NodeBase {
    Q_OBJECT
public:
    explicit EndNode(const NodeDescriptor& descriptor,
                     SharedContext* context,
                     MessageBus* bus,
                     QObject* parent = nullptr);

    QList<PortDefinition> inputPorts() const override;
    void execute(const QHash<QString, DataPacket>& inputs) override;
};

} // namespace CppAgent

#endif // CPPAGENT_STARTENDNODE_H
