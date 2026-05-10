#ifndef CPPAGENT_LOGPANEL_H
#define CPPAGENT_LOGPANEL_H

#include <QWidget>
#include <QPlainTextEdit>
#include <QComboBox>
#include <QToolBar>
#include "common/Types.h"

namespace CppAgent {

/// Real-time scrolling log viewer with level and agent filtering.
class LogPanel : public QWidget {
    Q_OBJECT
public:
    explicit LogPanel(QWidget* parent = nullptr);

public slots:
    void appendLog(const QString& agentId, LogLevel level, const QString& message);
    void clearLogs();

private slots:
    void onFilterChanged();

private:
    QColor colorForLevel(LogLevel level) const;

    struct LogEntry {
        QString   agentId;
        LogLevel  level;
        QString   message;
        QDateTime timestamp;
    };

    QPlainTextEdit*  m_textEdit = nullptr;
    QComboBox*       m_levelFilter = nullptr;
    QComboBox*       m_agentFilter = nullptr;
    QList<LogEntry>  m_allEntries;
    int              m_entryCount = 0;
};

} // namespace CppAgent

#endif // CPPAGENT_LOGPANEL_H
