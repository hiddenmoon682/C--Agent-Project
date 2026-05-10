#ifndef CPPAGENT_SHAREDCONTEXT_H
#define CPPAGENT_SHAREDCONTEXT_H

#include <QObject>
#include <QReadWriteLock>
#include <QVariantMap>

namespace CppAgent {

/// Thread-safe key-value store used as the "blackboard" for multi-agent
/// collaboration. Agents read task assignments and write results here.
class SharedContext : public QObject {
    Q_OBJECT
public:
    explicit SharedContext(QObject* parent = nullptr);

    void put(const QString& key, const QVariant& value);
    QVariant get(const QString& key, const QVariant& defaultValue = {}) const;
    bool contains(const QString& key) const;
    void remove(const QString& key);
    QStringList keys() const;
    void clear();

signals:
    void keyChanged(const QString& key, const QVariant& value);
    void keyRemoved(const QString& key);

private:
    QVariantMap m_data;
    mutable QReadWriteLock m_lock;
};

} // namespace CppAgent

#endif // CPPAGENT_SHAREDCONTEXT_H
