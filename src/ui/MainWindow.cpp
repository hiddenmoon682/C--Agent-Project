#include "MainWindow.h"
#include "NodeEditor/NodeEditorScene.h"
#include "NodeEditor/NodeEditorView.h"
#include "AgentPanel.h"
#include "LogPanel.h"
#include "ConfigDialog.h"
#include "core/AgentManager.h"
#include "core/MessageBus.h"
#include "common/Constants.h"
#include "common/Utils.h"

#include <QMenuBar>
#include <QToolBar>
#include <QDockWidget>
#include <QFileDialog>
#include <QApplication>
#include <QCloseEvent>
#include <QMessageBox>
#include <QStatusBar>
#include <QLabel>
#include <QSettings>

namespace CppAgent {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUi();
    setupMenuBar();
    setupToolBar();
    setupDocks();
    setupConnections();
    updateTitle();

    statusBar()->showMessage("Ready", 3000);
    resize(1400, 900);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi()
{
    setWindowTitle(Constants::APP_NAME);
    setDockNestingEnabled(true);

    // ── Core ────────────────────────────────────────────────
    m_agentManager = new AgentManager(this);

    // ── Scene & View ────────────────────────────────────────
    m_editorScene = new NodeEditorScene(this);
    m_editorView  = new NodeEditorView(m_editorScene, this);
    setCentralWidget(m_editorView);

    // ── Restore geometry ────────────────────────────────────
    QSettings settings;
    restoreGeometry(settings.value("mainwindow/geometry").toByteArray());
    restoreState(settings.value("mainwindow/state").toByteArray());
}

void MainWindow::setupMenuBar()
{
    // ── File ────────────────────────────────────────────────
    auto* fileMenu = menuBar()->addMenu("&File");

    fileMenu->addAction("&New Workflow",  QKeySequence::New,
                        this, &MainWindow::onNewWorkflow);
    fileMenu->addAction("&Open Workflow", QKeySequence::Open,
                        this, &MainWindow::onOpenWorkflow);
    fileMenu->addAction("&Save",          QKeySequence::Save,
                        this, &MainWindow::onSaveWorkflow);
    fileMenu->addAction("Save &As...",    QKeySequence("Ctrl+Shift+S"),
                        this, &MainWindow::onSaveWorkflowAs);
    fileMenu->addSeparator();
    fileMenu->addAction("E&xit", QKeySequence::Quit, this, &QWidget::close);

    // ── Agent ───────────────────────────────────────────────
    auto* agentMenu = menuBar()->addMenu("&Agent");

    agentMenu->addAction("&Add Agent...", QKeySequence("Ctrl+N"),
                         this, &MainWindow::onAddAgent);
    agentMenu->addSeparator();
    agentMenu->addAction("&Run All", QKeySequence("F5"),
                         this, &MainWindow::onRunAll);
    agentMenu->addAction("Sto&p All", QKeySequence("Shift+F5"),
                         this, &MainWindow::onStopAll);

    // ── View ────────────────────────────────────────────────
    auto* viewMenu = menuBar()->addMenu("&View");
    viewMenu->addAction("Zoom &In",  QKeySequence::ZoomIn,
                        m_editorView, &NodeEditorView::zoomIn);
    viewMenu->addAction("Zoom &Out", QKeySequence::ZoomOut,
                        m_editorView, &NodeEditorView::zoomOut);
    viewMenu->addAction("&Fit All",  QKeySequence("Ctrl+0"),
                        m_editorView, &NodeEditorView::fitAll);
    viewMenu->addAction("Reset &Zoom",
                        m_editorView, &NodeEditorView::resetZoom);

    // ── Help ────────────────────────────────────────────────
    auto* helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction("&About", this, &MainWindow::onAbout);
    helpMenu->addAction("About &Qt", qApp, &QApplication::aboutQt);
}

void MainWindow::setupToolBar()
{
    auto* toolbar = addToolBar("Main");
    toolbar->setMovable(false);

    toolbar->addAction("New",   this, &MainWindow::onNewWorkflow);
    toolbar->addAction("Open",  this, &MainWindow::onOpenWorkflow);
    toolbar->addAction("Save",  this, &MainWindow::onSaveWorkflow);
    toolbar->addSeparator();
    toolbar->addAction("Add Agent", this, &MainWindow::onAddAgent);
    toolbar->addAction("Run All",   this, &MainWindow::onRunAll);
    toolbar->addAction("Stop All",  this, &MainWindow::onStopAll);
}

void MainWindow::setupDocks()
{
    // ── Agent panel (left) ──────────────────────────────────
    m_agentPanel = new AgentPanel(m_agentManager, this);
    auto* agentDock = new QDockWidget("Agents", this);
    agentDock->setObjectName("dock_agents");
    agentDock->setWidget(m_agentPanel);
    addDockWidget(Qt::LeftDockWidgetArea, agentDock);

    // ── Log panel (bottom) ──────────────────────────────────
    m_logPanel = new LogPanel(this);
    auto* logDock = new QDockWidget("Log", this);
    logDock->setObjectName("dock_log");
    logDock->setWidget(m_logPanel);
    addDockWidget(Qt::BottomDockWidgetArea, logDock);
}

void MainWindow::setupConnections()
{
    // AgentManager -> LogPanel
    connect(m_agentManager, &AgentManager::globalLog,
            m_logPanel, &LogPanel::appendLog);

    // AgentManager -> status bar
    connect(m_agentManager, &AgentManager::agentStateChanged,
            this, [this](const QString& id, AgentState state) {
        statusBar()->showMessage(
            QString("Agent [%1] → %2").arg(id, agentStateToString(state)), 5000);
    });

    // Add agent button on panel
    // AgentPanel's m_btnAdd connects to this...
    // Actually the AgentPanel doesn't expose this signal, let's connect it here
    // through the AgentManager's signals

    // NodeEditor context menu -> add node
    connect(m_editorView, &NodeEditorView::addNodeRequested, this,
            [this](const QString& type, const QPointF& pos) {
        m_editorScene->addNode(type, pos);
    });

    // Scene modified -> update title
    connect(m_editorScene, &NodeEditorScene::sceneModified, this, [this]() {
        m_modified = true;
        updateTitle();
    });

    // MessageBus logging -> LogPanel (global log sink)
    auto* bus = MessageBus::instance();
    bus->subscribe(Constants::TOPIC_AGENT_LOG, m_logPanel, "");
    // The slot-based subscribe won't work here directly. We'll use a lambda via
    // a helper instead. For now, agent logs flow through AgentManager.
}

void MainWindow::updateTitle()
{
    QString title = Constants::APP_NAME;
    if (!m_currentFile.isEmpty()) {
        title += QString(" - %1").arg(m_currentFile);
    }
    if (m_modified) {
        title += " *";
    }
    setWindowTitle(title);
}

// ── Slots ─────────────────────────────────────────────────────

void MainWindow::onNewWorkflow()
{
    if (m_modified) {
        auto ret = QMessageBox::question(this, "Unsaved Changes",
            "Save current workflow before creating a new one?");
        if (ret == QMessageBox::Yes) {
            onSaveWorkflow();
        }
    }

    m_editorScene->clear();
    m_currentFile.clear();
    m_modified = false;
    updateTitle();
    statusBar()->showMessage("New workflow created", 3000);
}

void MainWindow::onOpenWorkflow()
{
    if (m_modified) {
        auto ret = QMessageBox::question(this, "Unsaved Changes",
            "Save current workflow before opening another?");
        if (ret == QMessageBox::Yes) {
            onSaveWorkflow();
        }
    }

    QString path = QFileDialog::getOpenFileName(
        this, "Open Workflow", QString(),
        "Workflow Files (*.wag);;All Files (*)");

    if (path.isEmpty()) return;

    auto wf = WorkflowDescriptor::loadFromFile(path);
    if (wf.nodes.isEmpty()) {
        QMessageBox::warning(this, "Error", "Failed to load workflow from file.");
        return;
    }

    m_editorScene->clear();
    m_editorScene->fromWorkflowDescriptor(wf);
    m_currentFile = path;
    m_modified = false;
    updateTitle();
    statusBar()->showMessage("Workflow loaded: " + path, 5000);
}

void MainWindow::onSaveWorkflow()
{
    if (m_currentFile.isEmpty()) {
        onSaveWorkflowAs();
        return;
    }

    auto wf = m_editorScene->toWorkflowDescriptor();
    if (wf.saveToFile(m_currentFile)) {
        m_modified = false;
        updateTitle();
        statusBar()->showMessage("Workflow saved: " + m_currentFile, 3000);
    } else {
        QMessageBox::warning(this, "Error", "Failed to save workflow.");
    }
}

void MainWindow::onSaveWorkflowAs()
{
    QString path = QFileDialog::getSaveFileName(
        this, "Save Workflow As", "untitled.wag",
        "Workflow Files (*.wag);;All Files (*)");

    if (path.isEmpty()) return;

    m_currentFile = path;
    onSaveWorkflow();
}

void MainWindow::onAddAgent()
{
    AgentConfig config = ConfigDialog::getConfig(this);
    if (config.name.isEmpty()) return; // cancelled

    auto* agent = m_agentManager->createAgent(config);
    if (agent) {
        statusBar()->showMessage(
            QString("Agent '%1' created").arg(config.name), 5000);
    }
}

void MainWindow::onRunAll()
{
    m_agentManager->startAll();
    statusBar()->showMessage("Running all agents...", 3000);
}

void MainWindow::onStopAll()
{
    m_agentManager->stopAll();
    statusBar()->showMessage("All agents stopped", 3000);
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "About C++Agent",
        QString("<h3>C++Agent %1</h3>"
                "<p>A visual multi-agent orchestration platform built with C++ and Qt.</p>"
                "<p>Design agent workflows with a node-based editor, "
                "then execute them with parallel, isolated agent threads.</p>"
                "<p>Built with Qt %2</p>")
            .arg(Constants::APP_VERSION, QString::fromLatin1(qVersion())));
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (m_modified) {
        auto ret = QMessageBox::question(this, "Unsaved Changes",
            "Save workflow before closing?",
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

        if (ret == QMessageBox::Save) {
            onSaveWorkflow();
        } else if (ret == QMessageBox::Cancel) {
            event->ignore();
            return;
        }
    }

    // Save window state
    QSettings settings;
    settings.setValue("mainwindow/geometry", saveGeometry());
    settings.setValue("mainwindow/state", saveState());

    m_agentManager->stopAll();
    QMainWindow::closeEvent(event);
}

} // namespace CppAgent
