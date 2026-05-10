#include <QApplication>
#include <QStyleFactory>
#include <QDir>
#include <QStandardPaths>

#include "common/Constants.h"
#include "common/Types.h"
#include "common/Utils.h"
#include "ui/MainWindow.h"

using namespace CppAgent;

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // ── Application metadata ──────────────────────────────────
    app.setApplicationName(Constants::APP_NAME);
    app.setApplicationVersion(Constants::APP_VERSION);
    app.setOrganizationName(Constants::APP_ORG);
    app.setOrganizationDomain(Constants::APP_DOMAIN);

    // ── Style ─────────────────────────────────────────────────
    app.setStyle(QStyleFactory::create("Fusion"));

    // Dark theme palette
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window,          QColor(40, 40, 45));
    darkPalette.setColor(QPalette::WindowText,      Qt::white);
    darkPalette.setColor(QPalette::Base,            QColor(30, 30, 35));
    darkPalette.setColor(QPalette::AlternateBase,   QColor(45, 45, 50));
    darkPalette.setColor(QPalette::ToolTipBase,     QColor(240, 240, 240));
    darkPalette.setColor(QPalette::ToolTipText,     Qt::black);
    darkPalette.setColor(QPalette::Text,            Qt::white);
    darkPalette.setColor(QPalette::Button,          QColor(50, 50, 55));
    darkPalette.setColor(QPalette::ButtonText,      Qt::white);
    darkPalette.setColor(QPalette::BrightText,      Qt::red);
    darkPalette.setColor(QPalette::Link,            QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight,       QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    darkPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(128, 128, 128));
    darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(128, 128, 128));
    app.setPalette(darkPalette);

    // Stylesheet tweaks
    app.setStyleSheet(
        "QToolTip { color: #000000; background-color: #f0f0f0; border: 1px solid #888; }"
        "QDockWidget { titlebar-close-icon: none; }"
        "QStatusBar { border-top: 1px solid #555; }"
        "QMenuBar { background: #2a2a2e; }"
        "QMenuBar::item:selected { background: #444; }"
        "QMenu { background: #2a2a2e; border: 1px solid #555; }"
        "QMenu::item:selected { background: #3a3a44; }"
        "QToolBar { background: #2a2a2e; border-bottom: 1px solid #555; spacing: 4px; }"
    );

    // ── Register metatypes ────────────────────────────────────
    qRegisterMetaType<AgentState>("AgentState");
    qRegisterMetaType<NodeState>("NodeState");
    qRegisterMetaType<LogLevel>("LogLevel");
    qRegisterMetaType<DataPacket>("DataPacket");
    qRegisterMetaType<ToolResult>("ToolResult");

    // ── Ensure data directories exist ─────────────────────────
    Utils::ensureDirectoryExists(Utils::appDataPath());
    Utils::ensureDirectoryExists(Utils::appDataPath() + "/workflows");
    Utils::ensureDirectoryExists(Utils::appDataPath() + "/agents");
    Utils::ensureDirectoryExists(Utils::appDataPath() + "/logs");

    // ── Launch main window ────────────────────────────────────
    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}
