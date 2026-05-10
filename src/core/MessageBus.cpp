#include "MessageBus.h"
#include <QMetaObject>
#include <QMetaMethod>
#include <QThread>

namespace CppAgent {

MessageBus* MessageBus::s_instance = nullptr;

MessageBus* MessageBus::instance()
{
    if (!s_instance) {
        s_instance = new MessageBus();
    }
    return s_instance;
}

MessageBus::MessageBus(QObject* parent)
    : QObject(parent) {}

void MessageBus::publish(const QString& topic, const QJsonObject& payload)
{
    QMutexLocker lock(&m_mutex);

    const auto subs = m_subscriptions.values(topic);
    for (const auto& sub : subs) {
        if (!sub.receiver) continue;

        // Use Qt::QueuedConnection so cross-thread delivery is safe.
        // The slot must accept const QJsonObject&.
        QMetaObject::invokeMethod(
            sub.receiver,
            sub.slot.mid(1).toUtf8().constData(), // strip leading '1' from SLOT signature
            Qt::QueuedConnection,
            Q_ARG(QJsonObject, payload)
        );
    }

    // Also emit our own signal so QML / local observers can listen.
    emit messagePublished(topic, payload);
}

void MessageBus::subscribe(const QString& topic, QObject* receiver, const char* slot)
{
    QMutexLocker lock(&m_mutex);
    m_subscriptions.insert(topic, {receiver, QString::fromUtf8(slot)});
}

void MessageBus::unsubscribe(const QString& topic, QObject* receiver)
{
    QMutexLocker lock(&m_mutex);
    auto it = m_subscriptions.find(topic);
    while (it != m_subscriptions.end() && it.key() == topic) {
        if (it.value().receiver == receiver) {
            it = m_subscriptions.erase(it);
        } else {
            ++it;
        }
    }
}

void MessageBus::unsubscribeAll(QObject* receiver)
{
    QMutexLocker lock(&m_mutex);
    auto it = m_subscriptions.begin();
    while (it != m_subscriptions.end()) {
        if (it.value().receiver == receiver) {
            it = m_subscriptions.erase(it);
        } else {
            ++it;
        }
    }
}

} // namespace CppAgent
