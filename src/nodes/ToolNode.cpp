#include "ToolNode.h"
#include "core/ToolExecutor.h"
#include "core/SharedContext.h"

namespace CppAgent {

ToolNode::ToolNode(const NodeDescriptor& descriptor,
                   SharedContext* context,
                   MessageBus* bus,
                   QObject* parent)
    : NodeBase(descriptor, context, bus, parent)
{
    m_toolPath  = descriptor.properties["toolPath"].toString();
    m_timeoutMs = descriptor.properties["timeoutMs"].toInt(60000);
}

QList<PortDefinition> ToolNode::inputPorts() const
{
    return {{"parameters", PortDataType::Json, PortDirection::Input}};
}

QList<PortDefinition> ToolNode::outputPorts() const
{
    return {
        {"result", PortDataType::Json,   PortDirection::Output},
        {"stdout", PortDataType::String, PortDirection::Output}
    };
}

void ToolNode::execute(const QHash<QString, DataPacket>& inputs)
{
    setState(NodeState::Running);

    if (m_toolPath.isEmpty()) {
        emit errorOccurred(m_descriptor.id, "ToolNode: no toolPath configured");
        return;
    }

    QVariantMap params;
    if (inputs.contains("parameters")) {
        params = inputs["parameters"].value.toMap();
    }

    auto* executor = new ToolExecutor(this);

    connect(executor, &ToolExecutor::partialOutput, this, [this](const QString& line) {
        emit logMessage(m_descriptor.id, LogLevel::Debug, line);
    });

    connect(executor, &ToolExecutor::resultReady, this, [this](const ToolResult& result) {
        if (result.success) {
            setState(NodeState::Success);

            DataPacket dp;
            dp.sourceNodeId   = m_descriptor.id;
            dp.sourcePortName = "result";
            QJsonObject res;
            res["success"]   = true;
            res["output"]    = QJsonValue::fromVariant(result.output);
            res["exitCode"]  = 0;
            res["durationMs"] = result.durationMs;
            dp.value = res;
            emit finished(m_descriptor.id, dp);

            // Also send raw stdout
            DataPacket stdoutPkt;
            stdoutPkt.sourceNodeId   = m_descriptor.id;
            stdoutPkt.sourcePortName = "stdout";
            stdoutPkt.value          = result.output.toString();
            emit finished(m_descriptor.id, stdoutPkt);
        } else {
            setState(NodeState::Failed);
            emit errorOccurred(m_descriptor.id, result.errorMessage);
        }
    });

    executor->execute(m_toolPath, params, m_timeoutMs);
}

} // namespace CppAgent
