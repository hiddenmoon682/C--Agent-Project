#include "LLMClient.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QUuid>
#include <QTimer>

namespace CppAgent {

LLMClient::LLMClient(QObject* parent)
    : QObject(parent)
    , m_nam(new QNetworkAccessManager(this))
{
}

void LLMClient::setEndpoint(const QString& url)   { m_endpoint = url; }
void LLMClient::setApiKey(const QString& key)      { m_apiKey = key; }
void LLMClient::setModel(const QString& model)     { m_model = model; }
void LLMClient::setTimeout(int seconds)            { m_timeoutSec = seconds; }

void LLMClient::sendMessage(const QString& systemPrompt,
                            const QJsonArray& messages,
                            const QJsonArray& tools,
                            int maxTokens)
{
    if (m_activeReply) {
        emit error(m_currentRequestId, "A request is already in flight");
        return;
    }

    m_currentRequestId = QUuid::createUuid().toString(QUuid::WithoutBraces);

    QJsonObject body;
    body["model"]      = m_model;
    body["max_tokens"] = maxTokens;
    body["system"]     = systemPrompt;

    // Build messages array with system prompt
    QJsonArray msgs;
    if (!systemPrompt.isEmpty()) {
        QJsonObject sysMsg;
        sysMsg["role"]    = "system";
        sysMsg["content"] = systemPrompt;
        msgs.append(sysMsg);
    }
    for (const auto& msg : messages) {
        msgs.append(msg);
    }
    body["messages"] = msgs;

    if (!tools.isEmpty()) {
        body["tools"] = tools;
    }

    QNetworkRequest request{QUrl(m_endpoint)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setHeader(QNetworkRequest::UserAgentHeader, "CppAgent/0.1");
    request.setRawHeader("x-api-key", m_apiKey.toUtf8());
    request.setRawHeader("anthropic-version", "2023-06-01");
    request.setRawHeader("Accept", "text/event-stream, application/json");

    // Enable streaming
    body["stream"] = true;

    QByteArray jsonData = QJsonDocument(body).toJson(QJsonDocument::Compact);
    m_activeReply = m_nam->post(request, jsonData);

    // Timeout
    QTimer::singleShot(m_timeoutSec * 1000, this, [this]() {
        if (m_activeReply) {
            m_activeReply->abort();
            emit error(m_currentRequestId, "Request timed out");
            m_activeReply = nullptr;
        }
    });

    connect(m_activeReply, &QNetworkReply::finished,
            this, &LLMClient::onReplyFinished);
    connect(m_activeReply, &QNetworkReply::readyRead,
            this, &LLMClient::onReadyRead);
}

void LLMClient::cancel()
{
    if (m_activeReply) {
        m_activeReply->abort();
        m_activeReply = nullptr;
    }
}

void LLMClient::onReplyFinished()
{
    if (!m_activeReply) return;

    auto* reply = m_activeReply;
    m_activeReply = nullptr;

    if (reply->error() != QNetworkReply::NoError &&
        reply->error() != QNetworkReply::OperationCanceledError) {
        emit error(m_currentRequestId, reply->errorString());
        reply->deleteLater();
        return;
    }

    // Non-streaming fallback: parse full JSON response
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isObject()) {
        emit finished(m_currentRequestId, doc.object());
    }

    reply->deleteLater();
}

void LLMClient::onReadyRead()
{
    if (!m_activeReply) return;

    // Parse SSE data
    m_sseBuffer.append(m_activeReply->readAll());

    while (m_sseBuffer.contains('\n')) {
        int newlineIdx = m_sseBuffer.indexOf('\n');
        QByteArray line = m_sseBuffer.left(newlineIdx).trimmed();
        m_sseBuffer = m_sseBuffer.mid(newlineIdx + 1);

        if (line.startsWith("data: ")) {
            QByteArray data = line.mid(6);
            if (data == "[DONE]") continue;

            onSseData(m_currentRequestId, data);
        }
    }
}

void LLMClient::onSseData(const QString& requestId, const QByteArray& data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return;

    QJsonObject obj = doc.object();

    // Anthropic SSE format
    if (obj["type"] == "content_block_delta") {
        QJsonObject delta = obj["delta"].toObject();
        if (delta["type"] == "text_delta") {
            emit chunkReceived(requestId, delta["text"].toString());
        }
    } else if (obj["type"] == "message_stop") {
        // Stream complete — emit the full response
        emit finished(requestId, obj);
    }
}

} // namespace CppAgent
