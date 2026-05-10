#include "ConfigDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QLabel>

namespace CppAgent {

ConfigDialog::ConfigDialog(QWidget* parent)
    : QDialog(parent)
{
    setupUi();
}

void ConfigDialog::setupUi()
{
    setWindowTitle("Agent Configuration");
    setMinimumWidth(500);

    auto* mainLayout = new QVBoxLayout(this);

    // ── Form ────────────────────────────────────────────────
    auto* form = new QFormLayout();

    m_nameEdit = new QLineEdit("Untitled Agent", this);
    form->addRow("Name:", m_nameEdit);

    m_idEdit = new QLineEdit(this);
    m_idEdit->setReadOnly(true);
    m_idEdit->setPlaceholderText("Auto-generated");
    form->addRow("ID:", m_idEdit);

    m_modelCombo = new QComboBox(this);
    m_modelCombo->setEditable(true);
    m_modelCombo->addItems({
        "claude-opus-4-7",
        "claude-sonnet-4-6",
        "claude-haiku-4-5",
        "deepseek-v4-pro"
    });
    form->addRow("Model:", m_modelCombo);

    m_systemPromptEdit = new QTextEdit(this);
    m_systemPromptEdit->setPlaceholderText("You are a helpful AI assistant...");
    m_systemPromptEdit->setMaximumHeight(120);
    form->addRow("System Prompt:", m_systemPromptEdit);

    m_workflowFileEdit = new QLineEdit(this);
    m_workflowFileEdit->setPlaceholderText("path/to/workflow.wag");
    form->addRow("Workflow File:", m_workflowFileEdit);

    m_maxIterationsSpin = new QSpinBox(this);
    m_maxIterationsSpin->setRange(1, 999);
    m_maxIterationsSpin->setValue(25);
    form->addRow("Max Iterations:", m_maxIterationsSpin);

    m_timeoutSpin = new QSpinBox(this);
    m_timeoutSpin->setRange(10, 3600);
    m_timeoutSpin->setValue(300);
    m_timeoutSpin->setSuffix(" sec");
    form->addRow("Timeout:", m_timeoutSpin);

    mainLayout->addLayout(form);

    // ── Buttons ──────────────────────────────────────────────
    auto* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(buttonBox);
}

void ConfigDialog::setConfig(const AgentConfig& config)
{
    m_nameEdit->setText(config.name);
    m_idEdit->setText(config.id);
    m_modelCombo->setCurrentText(config.model);
    m_systemPromptEdit->setPlainText(config.systemPrompt);
    m_workflowFileEdit->setText(config.workflowFile);
    m_maxIterationsSpin->setValue(config.maxIterations);
    m_timeoutSpin->setValue(config.timeoutSec);
}

AgentConfig ConfigDialog::config() const
{
    AgentConfig cfg;
    if (!m_idEdit->text().isEmpty()) {
        cfg.id = m_idEdit->text();
    }
    cfg.name          = m_nameEdit->text();
    cfg.model         = m_modelCombo->currentText();
    cfg.systemPrompt  = m_systemPromptEdit->toPlainText();
    cfg.workflowFile  = m_workflowFileEdit->text();
    cfg.maxIterations = m_maxIterationsSpin->value();
    cfg.timeoutSec    = m_timeoutSpin->value();
    return cfg;
}

AgentConfig ConfigDialog::getConfig(QWidget* parent, const AgentConfig& existing)
{
    ConfigDialog dlg(parent);
    if (!existing.name.isEmpty()) {
        dlg.setConfig(existing);
    }
    if (dlg.exec() == QDialog::Accepted) {
        return dlg.config();
    }
    return {}; // empty config signals cancellation
}

} // namespace CppAgent
