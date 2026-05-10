#include "LLMNode.h"
#include "core/LLMClient.h"
#include "core/SharedContext.h"
#include <QJsonDocument>

namespace CppAgent {

LLMNode::LLMNode(const NodeDescriptor& descriptor,
                 SharedContext* context,
                 MessageBus* bus,
                 QObject* parent)
    : NodeBase(descriptor, context, bus, parent)
{
    // Pull configuration from node properties
    m_model       = descriptor.properties["model"].toString("claude-sonnet-4-6");
    m_apiKey      = descriptor.properties["apiKey"].toString();
    m_temperature = descriptor.properties["temperature"].toDouble(0.7);
    m_maxTokens   = descriptor.properties["maxTokens"].toInt(4096);

    if (m_apiKey.isEmpty()) {
        // Fallback to shared context or env var
        m_apiKey = qgetenv("ANTHROPIC_API_KEY");
    }
}

QList<PortDefinition> LLMNode::inputPorts() const
{
    return {
        {"prompt",  PortDataType::String, PortDirection::Input},
        {"context", PortDataType::Json,   PortDirection::Input}
    };
}

QList<PortDefinition> LLMNode::outputPorts() const
{
    return {
        {"response", PortDataType::String, PortDirection::Output},
        {"stream",   PortDataType::Stream, PortDirection::Output}
    };
}

void LLMNode::execute(const QHash<QString, DataPacket>& inputs)
{
    setState(NodeState::Running);

    QString prompt = inputs.value("prompt").value.toString();
    if (prompt.isEmpty()) {
        emit errorOccurred(m_descriptor.id, "LLMNode: empty prompt");
        return;
    }

    auto* client = new LLMClient(this);
    client->setModel(m_model);
    client->setApiKey(m_apiKey);

    // Forward streaming chunks as output
    connect(client, &LLMClient::chunkReceived, this, [this, client](const QString&, const QString& delta) {
        DataPacket dp;
        dp.sourceNodeId   = m_descriptor.id;
        dp.sourcePortName = "stream";
        dp.value          = delta;
        emit finished(m_descriptor.id, dp);
        // Note: "stream" port emits multiple packets — the engine should
        // accumulate them for the downstream node.
    });

    // On full response
    connect(client, &LLMClient::finished, this, [this](const QString&, const QJsonObject& response) {
        DataPacket dp;
        dp.sourceNodeId   = m_descriptor.id;
        dp.sourcePortName = "response";

        // Extract text content from Anthropic response format
        QJsonArray content = response["content"].toArray();
        QStringList texts;
        for (const auto& block : content) {
            QJsonObject blk = block.toObject();
            if (blk["type"] == "text") {
                texts.append(blk["text"].toString());
            }
        }
        dp.value = texts.join("\n");

        setState(NodeState::Success);
        emit finished(m_descriptor.id, dp);
    });

    connect(client, &LLMClient::error, this, [this](const QString&, const QString& err) {
        setState(NodeState::Failed);
        emit errorOccurred(m_descriptor.id, err);
    });

    // Build messages
    QJsonArray messages;
    QJsonObject userMsg;
    userMsg["role"]    = "user";
    userMsg["content"] = prompt;
    messages.append(userMsg);

    // Inject context if available
    if (inputs.contains("context")) {
        QJsonObject ctxMsg;
        ctxMsg["role"]    = "user";
        ctxMsg["content"] = QString("Context:\n%1")
            .arg(QString::fromUtf8(QJsonDocument(inputs["context"].value.toJsonObject()).toJson()));
        messages.prepend(ctxMsg);
    }

    client->sendMessage({}, messages, {}, m_maxTokens);
}

} // namespace CppAgent
