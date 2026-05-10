#include "SharedContext.h"

namespace CppAgent {

SharedContext::SharedContext(QObject* parent)
    : QObject(parent) {}

void SharedContext::put(const QString& key, const QVariant& value)
{
    {
        QWriteLocker lock(&m_lock);
        m_data[key] = value;
    }
    emit keyChanged(key, value);
}

QVariant SharedContext::get(const QString& key, const QVariant& defaultValue) const
{
    QReadLocker lock(&m_lock);
    return m_data.value(key, defaultValue);
}

bool SharedContext::contains(const QString& key) const
{
    QReadLocker lock(&m_lock);
    return m_data.contains(key);
}

void SharedContext::remove(const QString& key)
{
    {
        QWriteLocker lock(&m_lock);
        m_data.remove(key);
    }
    emit keyRemoved(key);
}

QStringList SharedContext::keys() const
{
    QReadLocker lock(&m_lock);
    return m_data.keys();
}

void SharedContext::clear()
{
    QStringList oldKeys;
    {
        QWriteLocker lock(&m_lock);
        oldKeys = m_data.keys();
        m_data.clear();
    }
    for (const auto& k : oldKeys) {
        emit keyRemoved(k);
    }
}

} // namespace CppAgent
