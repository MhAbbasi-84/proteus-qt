#pragma once

#include <QDialog>

#include "core/PageSize.h"

class QLineEdit;
class QComboBox;
class QDoubleSpinBox;
class QRadioButton;
class QWidget;

namespace UI {

// دیالوگ ایجاد پروژه جدید: دریافت نام پروژه و ابعاد/جهت صفحه‌ی طراحی.
// رابط کاربری به‌صورت برنامه‌نویسی (بدون فایل .ui) ساخته می‌شود.
class NewProjectDialog : public QDialog
{
    Q_OBJECT
public:
    explicit NewProjectDialog(QWidget *parent = nullptr);

    QString projectName() const;
    Core::PageSize selectedPageSize() const;

private slots:
    void onPageSizeTypeChanged(int index);
    void onAcceptClicked();

private:
    void setupUi();
    bool validateInput(QString *errorMessage) const;

    QLineEdit      *m_nameEdit         = nullptr;
    QComboBox      *m_pageSizeCombo    = nullptr;
    QRadioButton   *m_portraitRadio    = nullptr;
    QRadioButton   *m_landscapeRadio   = nullptr;
    QWidget        *m_customSizeWidget = nullptr;
    QDoubleSpinBox *m_customWidthSpin  = nullptr;
    QDoubleSpinBox *m_customHeightSpin = nullptr;
};

} // namespace UI
