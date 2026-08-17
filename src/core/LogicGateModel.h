#pragma once

#include "LogicTypes.h"

#include <QString>
#include <QVector>

namespace Core {

// نوع گیت منطقی پشتیبانی‌شده
enum class LogicGateKind {
    AND,
    OR,
    NOT,
    XOR,
    NAND,
};

// مدل رفتاری (نه گرافیکی) یک گیت منطقی: تعداد ورودی، تأخیر انتشار و
// تابع خالص evaluate() که وضعیت منطقی ورودی‌ها را می‌گیرد و خروجی را
// طبق جدول درستی همان گیت برمی‌گرداند. این کلاس مستقل از UI و بوم
// طراحی است تا بتواند مستقیماً توسط موتور شبیه‌سازیِ بخش‌های بعدی
// (که مقادیر واقعی ولتاژ را از گراف سیم‌ها می‌خواند) استفاده شود.
//
// قانون Undefined: اگر حتی یکی از ورودی‌ها Undefined باشد (چه به خاطر
// ولتاژ در بازه‌ی ممنوعه، چه ورودی شناور/Floating، چه تقابل چند منبع
// روی یک سیم)، خروجی هم Undefined می‌شود و پیام هشدار استاندارد پروژه
// ("Floating input detected.") در warningOut قرار می‌گیرد.
class LogicGateModel
{
public:
    explicit LogicGateModel(LogicGateKind kind);

    LogicGateKind kind() const { return m_kind; }
    QString kindName() const;

    // تعداد ورودی‌های این نمونه از گیت. NOT همیشه ۱ است؛ برای بقیه
    // حداقل ۲ و قابل افزایش (تعمیم N-ورودی برای AND/OR/NAND/XOR)
    int inputCount() const { return m_inputCount; }
    void setInputCount(int count);
    static int minimumInputCount(LogicGateKind kind);

    double propagationDelayNs() const { return m_propagationDelayNs; }
    void setPropagationDelayNs(double nanoseconds);
    static double defaultPropagationDelayNs(LogicGateKind kind);

    // ارزیابی خالص جدول درستی؛ اندازه‌ی inputs لازم نیست دقیقاً برابر
    // inputCount باشد (با هر تعداد ورودی داده‌شده کار می‌کند)
    LogicLevel evaluate(const QVector<LogicLevel> &inputs, QString *warningOut = nullptr) const;

private:
    LogicGateKind m_kind;
    int m_inputCount;
    double m_propagationDelayNs;
};

} // namespace Core
