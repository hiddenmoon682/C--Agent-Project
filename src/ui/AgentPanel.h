#ifndef CPPAGENT_AGENTPANEL_H
#define CPPAGENT_AGENTPANEL_H

#include <QWidget>
#include <QTreeWidget>
#include <QPushButton>
#include "common/Types.h"

namespace CppAgent {

class AgentManager;

/// Shows a list of all agents with their states, providing
/// start/pause/stop controls for each.
class AgentPanel : public QWidget {
    Q_OBJECT
public:
    explicit AgentPanel(AgentManager* manager, QWidget* parent = nullptr);

private slots:
    void onAgentAdded(const QString& agentId, const QString& name);
    void onAgentRemoved(const QString& agentId);
    void onAgentStateChanged(const QString& agentId, AgentState state);
    void onStartClicked();
    void onStopClicked();
    void onPauseClicked();

private:
    QTreeWidgetItem* findAgentItem(const QString& agentId) const;
    void updateButtonsForSelection();

    AgentManager*   m_manager = nullptr;
    QTreeWidget*    m_tree = nullptr;
    QPushButton*    m_btnStart = nullptr;
    QPushButton*    m_btnPause = nullptr;
    QPushButton*    m_btnStop = nullptr;
    QPushButton*    m_btnAdd = nullptr;
};

} // namespace CppAgent

#endif // CPPAGENT_AGENTPANEL_H
