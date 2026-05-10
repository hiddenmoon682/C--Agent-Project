#ifndef CPPAGENT_TOOLNODE_H
#define CPPAGENT_TOOLNODE_H

#include "NodeBase.h"

namespace CppAgent {

class ToolExecutor;

/// Executes an external tool (script, binary, etc.) with parameters
/// from upstream nodes and forwards the result downstream.
///
/// Input ports:
///   - "parameters" (Json) — tool parameters (merged with config)
///
/// Output ports:
///   - "result"     (Json) — { success, output, errorMessage, exitCode }
///   - "stdout"     (String) — raw stdout for log display
class ToolNode : public NodeBase {
    Q_OBJECT
public:
    explicit ToolNode(const NodeDescriptor& descriptor,
                      SharedContext* context,
                      MessageBus* bus,
                      QObject* parent = nullptr);

    QList<PortDefinition> inputPorts() const override;
    QList<PortDefinition> outputPorts() const override;

    void execute(const QHash<QString, DataPacket>& inputs) override;

private:
    QString m_toolPath;
    int     m_timeoutMs = 60000;
};

} // namespace CppAgent

#endif // CPPAGENT_TOOLNODE_H
