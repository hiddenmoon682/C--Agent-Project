#include "ToolExecutor.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QElapsedTimer>

namespace CppAgent {

ToolExecutor::ToolExecutor(QObject* parent)
    : QObject(parent)
{
    connect(&m_process, &QProcess::readyReadStandardOutput,
            this, &ToolExecutor::onReadyReadStdout);
    connect(&m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &ToolExecutor::onProcessFinished);
    connect(&m_process, &QProcess::errorOccurred,
            this, &ToolExecutor::onProcessError);
    connect(&m_timeout, &QTimer::timeout,
            this, &ToolExecutor::onTimeout);

    m_timeout.setSingleShot(true);
}

void ToolExecutor::execute(const QString& toolPath,
                           const QVariantMap& parameters,
                           int timeoutMs)
{
    if (m_process.state() != QProcess::NotRunning) {
        emit resultReady({false, toolPath, parameters, {},
                          "Another tool is already running", -1, 0});
        return;
    }

    m_toolName  = toolPath;
    m_params    = parameters;
    m_startTime = QDateTime::currentMSecsSinceEpoch();

    // Serialize parameters to JSON on stdin
    QJsonObject input;
    input["parameters"] = QJsonObject::fromVariantMap(parameters);

    m_process.setProgram(toolPath);
    m_process.start(QIODevice::ReadWrite);

    if (m_process.waitForStarted(3000)) {
        // Send JSON input to the tool
        QByteArray data = QJsonDocument(input).toJson(QJsonDocument::Compact);
        m_process.write(data);
        m_process.closeWriteChannel();

        // Start timeout
        m_timeout.start(timeoutMs);
    } else {
        emit resultReady({false, toolPath, parameters, {},
                          "Failed to start process: " + m_process.errorString(),
                          -1, 0});
    }
}

void ToolExecutor::cancel()
{
    m_timeout.stop();
    if (m_process.state() != QProcess::NotRunning) {
        m_process.terminate();
        if (!m_process.waitForFinished(3000)) {
            m_process.kill();
        }
    }
}

void ToolExecutor::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    m_timeout.stop();

    qint64 duration = QDateTime::currentMSecsSinceEpoch() - m_startTime;

    ToolResult result;
    result.toolName   = m_toolName;
    result.parameters = m_params;
    result.exitCode   = exitCode;
    result.durationMs = duration;

    if (exitStatus == QProcess::CrashExit) {
        result.success = false;
        result.errorMessage = "Tool crashed";
    } else if (exitCode != 0) {
        result.success = false;
        result.errorMessage = QString("Exit code %1: %2")
            .arg(exitCode)
            .arg(QString::fromUtf8(m_process.readAllStandardError()));
    } else {
        result.success = true;
        result.output  = QString::fromUtf8(m_process.readAllStandardOutput());
    }

    emit resultReady(result);
}

void ToolExecutor::onProcessError(QProcess::ProcessError error)
{
    m_timeout.stop();

    QString errorStr;
    switch (error) {
        case QProcess::FailedToStart: errorStr = "Failed to start"; break;
        case QProcess::Timedout:      errorStr = "Timed out";       break;
        default:                      errorStr = "Unknown error";   break;
    }

    emit resultReady({false, m_toolName, m_params, {},
                      errorStr, -1,
                      QDateTime::currentMSecsSinceEpoch() - m_startTime});
}

void ToolExecutor::onReadyReadStdout()
{
    while (m_process.canReadLine()) {
        QByteArray line = m_process.readLine().trimmed();
        if (!line.isEmpty()) {
            emit partialOutput(QString::fromUtf8(line));
        }
    }
}

void ToolExecutor::onTimeout()
{
    cancel();
    emit resultReady({false, m_toolName, m_params, {},
                      "Tool timed out", -1,
                      QDateTime::currentMSecsSinceEpoch() - m_startTime});
}

} // namespace CppAgent
