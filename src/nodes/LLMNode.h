#ifndef CPPAGENT_LLMNODE_H
#define CPPAGENT_LLMNODE_H

#include "NodeBase.h"

namespace CppAgent {

class LLMClient;

/// Sends a prompt to an LLM and streams the response to downstream nodes.
///
/// Input ports:
///   - "prompt"     (String)   — the user/system message to send
///   - "context"    (Json)     — optional context from upstream nodes
///
/// Output ports:
///   - "response"   (String)   — the full LLM response
///   - "stream"     (Stream)   — real-time token stream for UI display
class LLMNode : public NodeBase {
    Q_OBJECT
public:
    explicit LLMNode(const NodeDescriptor& descriptor,
                     SharedContext* context,
                     MessageBus* bus,
                     QObject* parent = nullptr);

    QList<PortDefinition> inputPorts() const override;
    QList<PortDefinition> outputPorts() const override;

    void execute(const QHash<QString, DataPacket>& inputs) override;

private:
    QString m_model;
    QString m_apiKey;
    double  m_temperature = 0.7;
    int     m_maxTokens   = 4096;
};

} // namespace CppAgent

#endif // CPPAGENT_LLMNODE_H
