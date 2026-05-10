#include "ConditionNode.h"
#include "core/SharedContext.h"

namespace CppAgent {

ConditionNode::ConditionNode(const NodeDescriptor& descriptor,
                             SharedContext* context,
                             MessageBus* bus,
                             QObject* parent)
    : NodeBase(descriptor, context, bus, parent)
{
    m_operator = descriptor.properties["operator"].toString("equals");
    m_operand  = descriptor.properties["operand"].toString();
}

QList<PortDefinition> ConditionNode::inputPorts() const
{
    return {{"input", PortDataType::Any, PortDirection::Input}};
}

QList<PortDefinition> ConditionNode::outputPorts() const
{
    return {
        {"true",  PortDataType::Any, PortDirection::Output},
        {"false", PortDataType::Any, PortDirection::Output}
    };
}

void ConditionNode::execute(const QHash<QString, DataPacket>& inputs)
{
    setState(NodeState::Running);

    QVariant value = inputs.value("input").value;
    bool result = evaluate(value);

    setState(NodeState::Success);

    DataPacket dp;
    dp.sourceNodeId   = m_descriptor.id;
    dp.sourcePortName = result ? "true" : "false";
    dp.value          = value;
    emit finished(m_descriptor.id, dp);

    // Emit a second packet on the other port with a null value,
    // so downstream nodes on the other branch know to skip.
    DataPacket skipDp;
    skipDp.sourceNodeId   = m_descriptor.id;
    skipDp.sourcePortName = result ? "false" : "true";
    skipDp.value          = QVariant(); // null = skip signal
    emit finished(m_descriptor.id, skipDp);
}

bool ConditionNode::evaluate(const QVariant& value) const
{
    if (m_operator == "isTrue")  return value.toBool();
    if (m_operator == "isEmpty") return value.toString().isEmpty();
    if (m_operator == "equals")  return value.toString() == m_operand;
    if (m_operator == "contains") return value.toString().contains(m_operand);
    return false;
}

} // namespace CppAgent
