#ifndef CPPAGENT_TOOLEXECUTOR_H
#define CPPAGENT_TOOLEXECUTOR_H

#include <QObject>
#include <QProcess>
#include <QTimer>
#include "common/Types.h"

namespace CppAgent {

/// Executes external tools in isolated QProcess instances.
/// Supports timeout, structured I/O (JSON on stdin, parsed stdout),
/// and safe termination of runaway processes.
class ToolExecutor : public QObject {
    Q_OBJECT
public:
    explicit ToolExecutor(QObject* parent = nullptr);

    /// Run a tool asynchronously. Results are delivered via the resultReady signal.
    void execute(const QString& toolPath,
                 const QVariantMap& parameters = {},
                 int timeoutMs = 60000);

    /// Cancel a running tool (sends SIGTERM / TerminateProcess).
    void cancel();

    bool isRunning() const { return m_process.state() != QProcess::NotRunning; }

signals:
    void resultReady(const ToolResult& result);
    void partialOutput(const QString& line);

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void onProcessError(QProcess::ProcessError error);
    void onReadyReadStdout();
    void onTimeout();

private:
    QProcess m_process;
    QTimer   m_timeout;
    QString  m_toolName;
    QVariantMap m_params;
    qint64   m_startTime = 0;
};

} // namespace CppAgent

#endif // CPPAGENT_TOOLEXECUTOR_H
