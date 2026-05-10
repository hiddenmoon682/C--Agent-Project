#include "Utils.h"
#include <QUuid>
#include <QStandardPaths>
#include <QCoreApplication>

namespace CppAgent {
namespace Utils {

QJsonObject readJsonFile(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QJsonDocument::fromJson(file.readAll()).object();
}

bool writeJsonFile(const QString& path, const QJsonObject& obj)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    return true;
}

QString generateId(const QString& prefix)
{
    return QString("%1_%2")
        .arg(prefix)
        .arg(QUuid::createUuid().toString(QUuid::Id128));
}

QString appDataPath()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    ensureDirectoryExists(path);
    return path;
}

void ensureDirectoryExists(const QString& path)
{
    QDir().mkpath(path);
}

QString truncateForDisplay(const QString& text, int maxLen)
{
    if (text.length() <= maxLen) return text;
    return text.left(maxLen - 3) + "...";
}

} // namespace Utils
} // namespace CppAgent
