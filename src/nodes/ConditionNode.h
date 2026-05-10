#ifndef CPPAGENT_CONDITIONNODE_H
#define CPPAGENT_CONDITIONNODE_H

#include "NodeBase.h"

namespace CppAgent {

/// Evaluates a condition expression against inputs and routes execution
/// through "true" or "false" output ports.
///
/// Input ports:
///   - "input"      (Any)     — the value to test
///
/// Output ports:
///   - "true"       (Any)     — passes input through when condition holds
///   - "false"      (Any)     — passes input through when condition fails
class ConditionNode : public NodeBase {
    Q_OBJECT
public:
    explicit ConditionNode(const NodeDescriptor& descriptor,
                           SharedContext* context,
                           MessageBus* bus,
                           QObject* parent = nullptr);

    QList<PortDefinition> inputPorts() const override;
    QList<PortDefinition> outputPorts() const override;

    void execute(const QHash<QString, DataPacket>& inputs) override;

private:
    bool evaluate(const QVariant& value) const;

    QString m_operator   = "equals";   // equals, contains, isEmpty, isTrue
    QString m_operand;                 // comparison value (for equals/contains)
};

} // namespace CppAgent

#endif // CPPAGENT_CONDITIONNODE_H
