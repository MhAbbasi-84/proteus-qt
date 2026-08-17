#include "ComponentPropertiesDialog.h"
#include "core/LogicGateModel.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QFrame>

namespace UI {

ComponentPropertiesDialog::ComponentPropertiesDialog(const QString &componentTypeName,
                                                       const QString &valueFieldLabel,
                                                       const QString &currentLabel,
                                                       const QString &currentValue,
                                                       Core::LogicGateModel *gateModel,
                                                       QWidget *parent)
    : QDialog(parent)
    , m_gateModel(gateModel)
{
    setWindowTitle(tr("Component Properties"));
    setMinimumWidth(320);
    setupUi(componentTypeName, valueFieldLabel);

    m_labelEdit->setText(currentLabel);
    if (m_hasValueField)
        m_valueEdit->setText(currentValue);

    if (m_gateModel) {
        m_inputCountSpin->setValue(m_gateModel->inputCount());
        m_delaySpin->setValue(m_gateModel->propagationDelayNs());
    }
}

void ComponentPropertiesDialog::setupUi(const QString &componentTypeName, const QString &valueFieldLabel)
{
    auto *mainLayout = new QVBoxLayout(this);

    auto *formLayout = new QFormLayout();

    auto *typeLabel = new QLabel(componentTypeName, this);
    typeLabel->setStyleSheet("font-weight: bold;");
    formLayout->addRow(tr("Component:"), typeLabel);

    m_labelEdit = new QLineEdit(this);
    m_labelEdit->setPlaceholderText(tr("e.g. R1"));
    formLayout->addRow(tr("Reference Designator:"), m_labelEdit);

    m_hasValueField = !valueFieldLabel.isEmpty();
    if (m_hasValueField) {
        m_valueEdit = new QLineEdit(this);
        m_valueEdit->setPlaceholderText(tr("e.g. 1k"));
        formLayout->addRow(valueFieldLabel + ":", m_valueEdit);
    }

    mainLayout->addLayout(formLayout);

    // --- فیلدهای اضافه‌ی مخصوص گیت‌های منطقی (بخش ۶) ---
    if (m_gateModel) {
        auto *separator = new QFrame(this);
        separator->setFrameShape(QFrame::HLine);
        mainLayout->addWidget(separator);

        auto *gateFormLayout = new QFormLayout();

        // NOT همیشه دقیقاً یک ورودی دارد و قابل تغییر نیست
        const bool inputCountEditable = (m_gateModel->kind() != Core::LogicGateKind::NOT);

        m_inputCountSpin = new QSpinBox(this);
        m_inputCountSpin->setRange(Core::LogicGateModel::minimumInputCount(m_gateModel->kind()), 8);
        m_inputCountSpin->setEnabled(inputCountEditable);
        gateFormLayout->addRow(tr("Input Count:"), m_inputCountSpin);

        m_delaySpin = new QDoubleSpinBox(this);
        m_delaySpin->setRange(0.0, 1000.0);
        m_delaySpin->setSuffix(tr(" ns"));
        m_delaySpin->setDecimals(1);
        gateFormLayout->addRow(tr("Propagation Delay:"), m_delaySpin);

        mainLayout->addLayout(gateFormLayout);
    }

    auto *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(buttonBox);
}

QString ComponentPropertiesDialog::label() const
{
    return m_labelEdit->text().trimmed();
}

QString ComponentPropertiesDialog::value() const
{
    return m_hasValueField ? m_valueEdit->text().trimmed() : QString();
}

int ComponentPropertiesDialog::inputCount() const
{
    return m_inputCountSpin ? m_inputCountSpin->value() : 0;
}

double ComponentPropertiesDialog::propagationDelayNs() const
{
    return m_delaySpin ? m_delaySpin->value() : 0.0;
}

} // namespace UI
