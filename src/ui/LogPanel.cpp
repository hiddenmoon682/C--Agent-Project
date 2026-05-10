#include "LogPanel.h"
#include "common/Constants.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QTextBlock>
#include <QTextCursor>

namespace CppAgent {

LogPanel::LogPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    // ── Toolbar ──────────────────────────────────────────────
    auto* toolbar = new QHBoxLayout();

    toolbar->addWidget(new QLabel("Level:", this));
    m_levelFilter = new QComboBox(this);
    m_levelFilter->addItem("All",     -1);
    m_levelFilter->addItem("Debug",   static_cast<int>(LogLevel::Debug));
    m_levelFilter->addItem("Info",    static_cast<int>(LogLevel::Info));
    m_levelFilter->addItem("Warning", static_cast<int>(LogLevel::Warning));
    m_levelFilter->addItem("Error",   static_cast<int>(LogLevel::Error));
    m_levelFilter->addItem("Fatal",   static_cast<int>(LogLevel::Fatal));
    m_levelFilter->setCurrentIndex(0);
    toolbar->addWidget(m_levelFilter);

    toolbar->addWidget(new QLabel("Agent:", this));
    m_agentFilter = new QComboBox(this);
    m_agentFilter->addItem("All", "");
    toolbar->addWidget(m_agentFilter);

    toolbar->addStretch();

    auto* clearBtn = new QPushButton("Clear", this);
    connect(clearBtn, &QPushButton::clicked, this, &LogPanel::clearLogs);
    toolbar->addWidget(clearBtn);

    layout->addLayout(toolbar);

    // ── Log output ───────────────────────────────────────────
    m_textEdit = new QPlainTextEdit(this);
    m_textEdit->setReadOnly(true);
    m_textEdit->setMaximumBlockCount(Constants::MAX_LOG_ENTRIES);
    m_textEdit->setFont(QFont("Consolas", 9));
    m_textEdit->setStyleSheet("QPlainTextEdit { background-color: #1a1a1e; color: #d0d0d0; }");
    layout->addWidget(m_textEdit);

    connect(m_levelFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &LogPanel::onFilterChanged);
    connect(m_agentFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &LogPanel::onFilterChanged);
}

void LogPanel::appendLog(const QString& agentId, LogLevel level, const QString& message)
{
    m_entryCount++;

    // Check if we need to add this agent to the filter
    bool found = false;
    for (int i = 0; i < m_agentFilter->count(); ++i) {
        if (m_agentFilter->itemData(i).toString() == agentId) {
            found = true;
            break;
        }
    }
    if (!found) {
        m_agentFilter->addItem(agentId, agentId);
    }

    LogEntry entry{agentId, level, message, QDateTime::currentDateTime()};
    m_allEntries.append(entry);

    // Apply filters
    int levelFilter = m_levelFilter->currentData().toInt();
    QString agentFilter = m_agentFilter->currentData().toString();

    if (levelFilter >= 0 && static_cast<int>(level) < levelFilter) return;
    if (!agentFilter.isEmpty() && agentId != agentFilter) return;

    QColor color = colorForLevel(level);
    QString timeStr = entry.timestamp.toString("HH:mm:ss.zzz");
    QString line = QString("[%1] [%2] [%3] %4\n")
        .arg(timeStr, agentId, logLevelToString(level), message);

    m_textEdit->moveCursor(QTextCursor::End);
    m_textEdit->textCursor().insertHtml(
        QString("<span style='color:%1'>%2</span>")
            .arg(color.name(), line.toHtmlEscaped())
    );

    // Auto-scroll
    m_textEdit->moveCursor(QTextCursor::End);
}

void LogPanel::clearLogs()
{
    m_textEdit->clear();
    m_allEntries.clear();
    m_entryCount = 0;
}

void LogPanel::onFilterChanged()
{
    m_textEdit->clear();
    int levelFilter = m_levelFilter->currentData().toInt();
    QString agentFilter = m_agentFilter->currentData().toString();

    for (const auto& entry : m_allEntries) {
        if (levelFilter >= 0 && static_cast<int>(entry.level) < levelFilter) continue;
        if (!agentFilter.isEmpty() && entry.agentId != agentFilter) continue;

        QColor color = colorForLevel(entry.level);
        QString timeStr = entry.timestamp.toString("HH:mm:ss.zzz");
        QString line = QString("[%1] [%2] [%3] %4\n")
            .arg(timeStr, entry.agentId, logLevelToString(entry.level), entry.message);

        m_textEdit->moveCursor(QTextCursor::End);
        m_textEdit->textCursor().insertHtml(
            QString("<span style='color:%1'>%2</span>")
                .arg(color.name(), line.toHtmlEscaped())
        );
    }
    m_textEdit->moveCursor(QTextCursor::End);
}

QColor LogPanel::colorForLevel(LogLevel level) const
{
    switch (level) {
        case LogLevel::Debug:   return QColor(140, 140, 150);
        case LogLevel::Info:    return QColor(200, 200, 200);
        case LogLevel::Warning: return QColor(230, 180, 80);
        case LogLevel::Error:   return QColor(230, 80,  80);
        case LogLevel::Fatal:   return QColor(255, 40,  40);
    }
    return QColor(200, 200, 200);
}

} // namespace CppAgent
