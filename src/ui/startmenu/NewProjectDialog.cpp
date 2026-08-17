#include "NewProjectDialog.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QGroupBox>

using Core::PageSize;
using Core::PageSizeType;
using Core::PageOrientation;

namespace UI {

NewProjectDialog::NewProjectDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("New Project"));
    setMinimumWidth(380);
    setupUi();
}

void NewProjectDialog::setupUi()
{
    auto *mainLayout = new QVBoxLayout(this);

    // --- نام پروژه ---
    auto *formLayout = new QFormLayout();
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText(tr("e.g. Audio Amplifier Circuit"));
    m_nameEdit->setText(tr("Untitled Project"));
    formLayout->addRow(tr("Project Name:"), m_nameEdit);
    mainLayout->addLayout(formLayout);

    // --- انتخاب ابعاد صفحه ---
    auto *pageGroupBox = new QGroupBox(tr("Design Page Size"), this);
    auto *pageLayout = new QVBoxLayout(pageGroupBox);

    auto *sizeRowLayout = new QHBoxLayout();
    sizeRowLayout->addWidget(new QLabel(tr("Size:"), this));

    m_pageSizeCombo = new QComboBox(this);
    for (PageSizeType type : PageSize::standardTypes())
        m_pageSizeCombo->addItem(PageSize::displayName(type), static_cast<int>(type));
    sizeRowLayout->addWidget(m_pageSizeCombo);
    pageLayout->addLayout(sizeRowLayout);

    // جهت صفحه
    auto *orientationLayout = new QHBoxLayout();
    m_portraitRadio = new QRadioButton(tr("Portrait"), this);
    m_landscapeRadio = new QRadioButton(tr("Landscape"), this);
    m_landscapeRadio->setChecked(true);

    auto *orientationGroup = new QButtonGroup(this);
    orientationGroup->addButton(m_portraitRadio);
    orientationGroup->addButton(m_landscapeRadio);

    orientationLayout->addWidget(m_portraitRadio);
    orientationLayout->addWidget(m_landscapeRadio);
    pageLayout->addLayout(orientationLayout);

    // ابعاد سفارشی (فقط وقتی Custom انتخاب شود نمایش داده می‌شود)
    m_customSizeWidget = new QWidget(this);
    auto *customLayout = new QFormLayout(m_customSizeWidget);
    customLayout->setContentsMargins(0, 4, 0, 0);

    m_customWidthSpin = new QDoubleSpinBox(this);
    m_customWidthSpin->setRange(10.0, 5000.0);
    m_customWidthSpin->setSuffix(tr(" mm"));
    m_customWidthSpin->setValue(297.0);

    m_customHeightSpin = new QDoubleSpinBox(this);
    m_customHeightSpin->setRange(10.0, 5000.0);
    m_customHeightSpin->setSuffix(tr(" mm"));
    m_customHeightSpin->setValue(210.0);

    customLayout->addRow(tr("Width:"), m_customWidthSpin);
    customLayout->addRow(tr("Height:"), m_customHeightSpin);

    m_customSizeWidget->setVisible(false);
    pageLayout->addWidget(m_customSizeWidget);

    mainLayout->addWidget(pageGroupBox);

    connect(m_pageSizeCombo, &QComboBox::currentIndexChanged,
            this, &NewProjectDialog::onPageSizeTypeChanged);

    // --- دکمه‌های تایید/انصراف ---
    auto *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttonBox->button(QDialogButtonBox::Ok)->setText(tr("Create Project"));
    buttonBox->button(QDialogButtonBox::Cancel)->setText(tr("Cancel"));

    connect(buttonBox, &QDialogButtonBox::accepted, this, &NewProjectDialog::onAcceptClicked);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addWidget(buttonBox);
}

void NewProjectDialog::onPageSizeTypeChanged(int index)
{
    const auto type = static_cast<PageSizeType>(m_pageSizeCombo->itemData(index).toInt());
    m_customSizeWidget->setVisible(type == PageSizeType::Custom);
    adjustSize();
}

bool NewProjectDialog::validateInput(QString *errorMessage) const
{
    if (m_nameEdit->text().trimmed().isEmpty()) {
        if (errorMessage)
            *errorMessage = tr("Please enter a project name.");
        return false;
    }

    const auto type = static_cast<PageSizeType>(m_pageSizeCombo->currentData().toInt());
    if (type == PageSizeType::Custom) {
        if (m_customWidthSpin->value() <= 0 || m_customHeightSpin->value() <= 0) {
            if (errorMessage)
                *errorMessage = tr("Custom page dimensions must be greater than zero.");
            return false;
        }
    }

    return true;
}

void NewProjectDialog::onAcceptClicked()
{
    QString error;
    if (!validateInput(&error)) {
        QMessageBox::warning(this, tr("Invalid Input"), error);
        return;
    }
    accept();
}

QString NewProjectDialog::projectName() const
{
    return m_nameEdit->text().trimmed();
}

PageSize NewProjectDialog::selectedPageSize() const
{
    PageSize size;
    size.type = static_cast<PageSizeType>(m_pageSizeCombo->currentData().toInt());
    size.orientation = m_portraitRadio->isChecked()
                            ? PageOrientation::Portrait
                            : PageOrientation::Landscape;
    size.customWidthMm  = m_customWidthSpin->value();
    size.customHeightMm = m_customHeightSpin->value();
    return size;
}

} // namespace UI
