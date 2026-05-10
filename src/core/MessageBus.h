#ifndef CPPAGENT_MESSAGEBUS_H
#define CPPAGENT_MESSAGEBUS_H

#include <QObject>
#include <QJsonObject>
#include <QMutex>
#include <QMultiHash>

namespace CppAgent {

/// Singleton pub/sub bus for agent-to-agent and module-to-module
/// communication. All messages are JSON payloads keyed by topic string.
/// Thread-safe — can publish/subscribe from any thread.
class MessageBus : public QObject {
    Q_OBJECT
public:
    static MessageBus* instance();

    /// Publish a message to all subscribers of @p topic.
    void publish(const QString& topic, const QJsonObject& payload);

    /// Subscribe @p receiver's @p slot to @p topic.
    /// The slot should have signature: void slotName(const QJsonObject&).
    void subscribe(const QString& topic, QObject* receiver, const char* slot);

    /// Unsubscribe @p receiver from @p topic.
    void unsubscribe(const QString& topic, QObject* receiver);

    /// Unsubscribe @p receiver from all topics.
    void unsubscribeAll(QObject* receiver);

signals:
    void messagePublished(const QString& topic, const QJsonObject& payload);

private:
    explicit MessageBus(QObject* parent = nullptr);
    static MessageBus* s_instance;

    struct Subscription {
        QObject* receiver = nullptr;
        QString  slot;
    };

    QMultiHash<QString, Subscription> m_subscriptions;
    QMutex m_mutex;
};

} // namespace CppAgent

#endif // CPPAGENT_MESSAGEBUS_H
