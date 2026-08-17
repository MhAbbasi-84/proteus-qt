#pragma once

#include <QString>

namespace Core {

// سطح منطقی یک سیگنال دیجیتال. علاوه بر High/Low، وضعیت Undefined هم
// به‌صراحت مدل شده چون طبق مستند پروژه، رفتار مدار در این وضعیت باید
// قابل تشخیص باشد (نه فقط یک 0/1 پیش‌فرض).
enum class LogicLevel {
    Low,
    High,
    Undefined,
};

// نگه‌دارنده‌ی سراسری (Global/Static) آستانه‌های ولتاژ منطقی. تمام
// قطعات دیجیتال (گیت‌ها، فلیپ‌فلاپ‌ها) برای تشخیص High/Low/Undefined
// از همین یک منبع مشترک استفاده می‌کنند تا در کل برنامه سازگار بماند.
//
// سه بازه:
//   ولتاژ <= lowThreshold   → Low
//   ولتاژ >= highThreshold  → High
//   بین این دو              → Undefined (ناحیه‌ی ممنوعه‌ی منطقی)
class LogicReference
{
public:
    static double lowThresholdVolts();
    static double highThresholdVolts();
    static void setThresholds(double lowVolts, double highVolts);

    // ولتاژ ایده‌آل معادل هر سطح منطقی (برای تبدیل خروجی گیت به ولتاژ)
    static double idealVoltsFor(LogicLevel level, double supplyVolts = 5.0);

    // دسته‌بندی یک مقدار ولتاژ در یکی از سه سطح منطقی
    static LogicLevel classifyVoltage(double volts);

    static QString levelName(LogicLevel level);

    // پیام هشدار استاندارد پروژه برای استفاده از یک ورودی/سیگنال Undefined
    static QString floatingInputWarning();

private:
    static double s_lowThresholdVolts;
    static double s_highThresholdVolts;
};

} // namespace Core
