#ifndef CPPAGENT_MAINWINDOW_H
#define CPPAGENT_MAINWINDOW_H

#include <QMainWindow>
#include "common/Types.h"

namespace CppAgent {

class NodeEditorScene;
class NodeEditorView;
class AgentManager;
class AgentPanel;
class LogPanel;

/// Main application window.
/// Layout:
///   - Left dock: AgentPanel (agent list + controls)
///   - Center:    NodeEditor (graphical workflow editor)
///   - Bottom dock: LogPanel (scrolling log viewer)
///   - Menu bar + toolbar
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onNewWorkflow();
    void onOpenWorkflow();
    void onSaveWorkflow();
    void onSaveWorkflowAs();
    void onAddAgent();
    void onRunAll();
    void onStopAll();
    void onAbout();

private:
    void setupUi();
    void setupMenuBar();
    void setupToolBar();
    void setupDocks();
    void setupConnections();
    void updateTitle();

    // ── Core ──────────────────────────────────────────────
    AgentManager*     m_agentManager  = nullptr;

    // ── Editor ────────────────────────────────────────────
    NodeEditorScene*  m_editorScene   = nullptr;
    NodeEditorView*   m_editorView    = nullptr;

    // ── Panels ────────────────────────────────────────────
    AgentPanel*       m_agentPanel    = nullptr;
    LogPanel*         m_logPanel      = nullptr;

    // ── State ─────────────────────────────────────────────
    QString           m_currentFile;
    bool              m_modified      = false;
};

} // namespace CppAgent

#endif // CPPAGENT_MAINWINDOW_H
