#include "AgentPanel.h"
#include "core/AgentManager.h"
#include "core/Agent.h"
#include "common/Constants.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>

namespace CppAgent {

AgentPanel::AgentPanel(AgentManager* manager, QWidget* parent)
    : QWidget(parent)
    , m_manager(manager)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    // ── Tree ─────────────────────────────────────────────────
    m_tree = new QTreeWidget(this);
    m_tree->setHeaderLabels({"Agent", "State"});
    m_tree->setRootIsDecorated(false);
    m_tree->setAlternatingRowColors(true);
    m_tree->header()->setStretchLastSection(false);
    m_tree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_tree->setColumnWidth(1, 100);
    layout->addWidget(m_tree);

    connect(m_tree, &QTreeWidget::itemSelectionChanged,
            this, &AgentPanel::updateButtonsForSelection);

    // ── Buttons ──────────────────────────────────────────────
    auto* btnLayout = new QHBoxLayout();

    m_btnAdd = new QPushButton("+", this);
    m_btnAdd->setToolTip("Add Agent");
    m_btnAdd->setFixedWidth(32);

    m_btnStart = new QPushButton("Start", this);
    m_btnPause = new QPushButton("Pause", this);
    m_btnStop  = new QPushButton("Stop", this);

    btnLayout->addWidget(m_btnAdd);
    btnLayout->addWidget(m_btnStart);
    btnLayout->addWidget(m_btnPause);
    btnLayout->addWidget(m_btnStop);
    layout->addLayout(btnLayout);

    connect(m_btnStart, &QPushButton::clicked, this, &AgentPanel::onStartClicked);
    connect(m_btnPause, &QPushButton::clicked, this, &AgentPanel::onPauseClicked);
    connect(m_btnStop,  &QPushButton::clicked, this, &AgentPanel::onStopClicked);

    updateButtonsForSelection();

    // ── Manager signals ──────────────────────────────────────
    connect(m_manager, &AgentManager::agentAdded,
            this, &AgentPanel::onAgentAdded);
    connect(m_manager, &AgentManager::agentRemoved,
            this, &AgentPanel::onAgentRemoved);
    connect(m_manager, &AgentManager::agentStateChanged,
            this, &AgentPanel::onAgentStateChanged);
}

QTreeWidgetItem* AgentPanel::findAgentItem(const QString& agentId) const
{
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
        auto* item = m_tree->topLevelItem(i);
        if (item->data(0, Qt::UserRole).toString() == agentId) {
            return item;
        }
    }
    return nullptr;
}

void AgentPanel::onAgentAdded(const QString& agentId, const QString& name)
{
    auto* item = new QTreeWidgetItem(m_tree);
    item->setText(0, name);
    item->setText(1, "Idle");
    item->setData(0, Qt::UserRole, agentId);
}

void AgentPanel::onAgentRemoved(const QString& agentId)
{
    auto* item = findAgentItem(agentId);
    if (item) delete item;
}

void AgentPanel::onAgentStateChanged(const QString& agentId, AgentState state)
{
    auto* item = findAgentItem(agentId);
    if (!item) return;

    item->setText(1, agentStateToString(state));

    QColor color;
    switch (state) {
        case AgentState::Running:  color = QColor(60,  180, 60);  break;
        case AgentState::Paused:   color = QColor(220, 160, 50);  break;
        case AgentState::Error:    color = QColor(220, 60,  60);  break;
        case AgentState::Completed:color = QColor(80,  160, 220); break;
        default:                   color = QColor(180, 180, 180); break;
    }
    item->setForeground(1, color);
}

void AgentPanel::onStartClicked()
{
    auto selected = m_tree->selectedItems();
    if (selected.isEmpty()) return;
    QString agentId = selected.first()->data(0, Qt::UserRole).toString();
    auto* agent = m_manager->agent(agentId);
    if (agent) {
        if (agent->state() == AgentState::Paused) {
            m_manager->resumeAgent(agentId);
        } else {
            m_manager->startAgent(agentId);
        }
    }
}

void AgentPanel::onPauseClicked()
{
    auto selected = m_tree->selectedItems();
    if (selected.isEmpty()) return;
    m_manager->pauseAgent(selected.first()->data(0, Qt::UserRole).toString());
}

void AgentPanel::onStopClicked()
{
    auto selected = m_tree->selectedItems();
    if (selected.isEmpty()) return;
    m_manager->stopAgent(selected.first()->data(0, Qt::UserRole).toString());
}

void AgentPanel::updateButtonsForSelection()
{
    bool hasSelection = !m_tree->selectedItems().isEmpty();
    m_btnStart->setEnabled(hasSelection);
    m_btnPause->setEnabled(hasSelection);
    m_btnStop->setEnabled(hasSelection);
}

} // namespace CppAgent
