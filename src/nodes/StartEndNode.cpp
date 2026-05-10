#include "StartEndNode.h"
#include "core/SharedContext.h"

namespace CppAgent {

// ── StartNode ──────────────────────────────────────────────────

StartNode::StartNode(const NodeDescriptor& descriptor,
                     SharedContext* context,
                     MessageBus* bus,
                     QObject* parent)
    : NodeBase(descriptor, context, bus, parent) {}

QList<PortDefinition> StartNode::outputPorts() const
{
    return {{"output", PortDataType::Json, PortDirection::Output}};
}

void StartNode::execute(const QHash<QString, DataPacket>&)
{
    setState(NodeState::Running);

    // Emit initial payload from node properties
    DataPacket dp;
    dp.sourceNodeId   = m_descriptor.id;
    dp.sourcePortName = "output";
    dp.value          = m_descriptor.properties["initialPayload"].toObject();

    setState(NodeState::Success);
    emit finished(m_descriptor.id, dp);

    emit logMessage(m_descriptor.id, LogLevel::Info, "Workflow started");
}

// ── EndNode ────────────────────────────────────────────────────

EndNode::EndNode(const NodeDescriptor& descriptor,
                 SharedContext* context,
                 MessageBus* bus,
                 QObject* parent)
    : NodeBase(descriptor, context, bus, parent) {}

QList<PortDefinition> EndNode::inputPorts() const
{
    return {{"input", PortDataType::Any, PortDirection::Input}};
}

void EndNode::execute(const QHash<QString, DataPacket>& inputs)
{
    setState(NodeState::Running);

    DataPacket finalData = inputs.value("input");

    // Store final output in shared context for other agents to read
    m_sharedContext->put(
        QString("workflow.%1.result").arg(m_descriptor.id),
        finalData.value
    );

    emit logMessage(m_descriptor.id, LogLevel::Info,
                    QString("Workflow completed with output: %1")
                        .arg(finalData.value.toString()));

    setState(NodeState::Success);
    emit finished(m_descriptor.id, finalData);
}

} // namespace CppAgent
