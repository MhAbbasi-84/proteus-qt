#pragma once

#include <QDialog>
#include <QString>

class QLineEdit;
class QLabel;
class QSpinBox;
class QDoubleSpinBox;

namespace Core {
class LogicGateModel;
}

namespace UI {

// دیالوگ ویرایش ویژگی‌های یک قطعه‌ی روی بوم (با دابل‌کلیک باز می‌شود).
// فیلدها ثابت نیستند: عنوان فیلد مقدار بسته به نوع قطعه تغییر می‌کند
// (مثلاً «Resistance (Ω)» برای مقاومت یا «Voltage (V)» برای منبع تغذیه).
// اگر قطعه مقدار فنی نداشته باشد (مثل زمین)، آن فیلد اصلاً نمایش داده نمی‌شود.
// اگر قطعه یک گیت منطقی باشد (gateModel غیر-nullptr)، دو فیلد اضافه
// برای تعداد ورودی و تأخیر انتشار (بخش ۶ - مدل رفتاری گیت‌ها) هم نمایش داده می‌شود.
class ComponentPropertiesDialog : public QDialog
{
    Q_OBJECT
public:
    ComponentPropertiesDialog(const QString &componentTypeName,
                               const QString &valueFieldLabel,
                               const QString &currentLabel,
                               const QString &currentValue,
                               Core::LogicGateModel *gateModel,
                               QWidget *parent = nullptr);

    QString label() const;
    QString value() const;

    bool hasGateFields() const { return m_gateModel != nullptr; }
    int inputCount() const;
    double propagationDelayNs() const;

private:
    void setupUi(const QString &componentTypeName, const QString &valueFieldLabel);

    QLineEdit *m_labelEdit = nullptr;
    QLineEdit *m_valueEdit = nullptr;
    bool m_hasValueField = false;

    Core::LogicGateModel *m_gateModel = nullptr;
    QSpinBox *m_inputCountSpin = nullptr;
    QDoubleSpinBox *m_delaySpin = nullptr;
};

} // namespace UI
