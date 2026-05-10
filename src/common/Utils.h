#ifndef CPPAGENT_UTILS_H
#define CPPAGENT_UTILS_H

#include <QString>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QDir>

namespace CppAgent {
namespace Utils {

// ── JSON helpers ───────────────────────────────────────────────
QJsonObject readJsonFile(const QString& path);
bool writeJsonFile(const QString& path, const QJsonObject& obj);

// ── ID generation ──────────────────────────────────────────────
QString generateId(const QString& prefix = "node");

// ── File system ────────────────────────────────────────────────
QString appDataPath();
void ensureDirectoryExists(const QString& path);

// ── String helpers ─────────────────────────────────────────────
QString truncateForDisplay(const QString& text, int maxLen = 100);

} // namespace Utils
} // namespace CppAgent

#endif // CPPAGENT_UTILS_H
