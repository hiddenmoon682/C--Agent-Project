#ifndef CPPAGENT_CONFIGDIALOG_H
#define CPPAGENT_CONFIGDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QComboBox>
#include "common/Types.h"

namespace CppAgent {

/// Dialog for creating/editing an agent configuration.
class ConfigDialog : public QDialog {
    Q_OBJECT
public:
    explicit ConfigDialog(QWidget* parent = nullptr);

    void setConfig(const AgentConfig& config);
    AgentConfig config() const;

    static AgentConfig getConfig(QWidget* parent, const AgentConfig& existing = {});

private:
    void setupUi();

    QLineEdit*  m_nameEdit = nullptr;
    QLineEdit*  m_idEdit = nullptr;
    QComboBox*  m_modelCombo = nullptr;
    QTextEdit*  m_systemPromptEdit = nullptr;
    QLineEdit*  m_workflowFileEdit = nullptr;
    QSpinBox*   m_maxIterationsSpin = nullptr;
    QSpinBox*   m_timeoutSpin = nullptr;
};

} // namespace CppAgent

#endif // CPPAGENT_CONFIGDIALOG_H
