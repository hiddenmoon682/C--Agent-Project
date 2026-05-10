#ifndef CPPAGENT_LLMCLIENT_H
#define CPPAGENT_LLMCLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonObject>
#include <QJsonArray>

namespace CppAgent {

/// Async HTTP client for LLM API calls.
///
/// Supports:
///   - Standard request/response
///   - SSE (Server-Sent Events) streaming via the chunkReceived signal
///   - Multiple concurrent requests
///   - Configurable endpoint, API key, model, and timeout
class LLMClient : public QObject {
    Q_OBJECT
public:
    explicit LLMClient(QObject* parent = nullptr);

    void setEndpoint(const QString& url);
    void setApiKey(const QString& key);
    void setModel(const QString& model);
    void setTimeout(int seconds);

    /// Send a chat completion request. The response (or error) is delivered
    /// via the finished signal when the full response has been received.
    /// For streaming, connect to chunkReceived() — it fires as SSE data arrives.
    void sendMessage(const QString& systemPrompt,
                     const QJsonArray& messages,
                     const QJsonArray& tools = {},
                     int maxTokens = 4096);

    /// Cancel the current in-flight request.
    void cancel();

signals:
    void finished(const QString& requestId, const QJsonObject& response);
    void chunkReceived(const QString& requestId, const QString& deltaText);
    void error(const QString& requestId, const QString& errorMessage);

private slots:
    void onReplyFinished();
    void onReadyRead();
    void onSseData(const QString& requestId, const QByteArray& data);

private:
    QNetworkAccessManager* m_nam = nullptr;
    QString m_endpoint;
    QString m_apiKey;
    QString m_model;
    int     m_timeoutSec = 120;
    QNetworkReply* m_activeReply = nullptr;
    QString m_currentRequestId;
    QByteArray m_sseBuffer;
};

} // namespace CppAgent

#endif // CPPAGENT_LLMCLIENT_H
