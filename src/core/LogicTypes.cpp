#include "LogicTypes.h"

namespace Core {

// پیش‌فرض‌های متداول منطق TTL/CMOS ۵ولتی: زیر ۰.۸ ولت Low، بالای ۲.۰ ولت
// High، و بازه‌ی میانی (۰.۸ تا ۲.۰) به‌صراحت Undefined (ناحیه‌ی ممنوعه)
double LogicReference::s_lowThresholdVolts  = 0.8;
double LogicReference::s_highThresholdVolts = 2.0;

double LogicReference::lowThresholdVolts()  { return s_lowThresholdVolts; }
double LogicReference::highThresholdVolts() { return s_highThresholdVolts; }

void LogicReference::setThresholds(double lowVolts, double highVolts)
{
    if (lowVolts >= highVolts)
        return; // ورودی نامعتبر؛ آستانه‌های قبلی دست‌نخورده می‌مانند

    s_lowThresholdVolts = lowVolts;
    s_highThresholdVolts = highVolts;
}

double LogicReference::idealVoltsFor(LogicLevel level, double supplyVolts)
{
    switch (level) {
    case LogicLevel::Low:       return 0.0;
    case LogicLevel::High:      return supplyVolts;
    case LogicLevel::Undefined: return (supplyVolts + 0.0) / 2.0; // میانه، صرفاً نمایشی
    }
    return 0.0;
}

LogicLevel LogicReference::classifyVoltage(double volts)
{
    if (volts <= s_lowThresholdVolts)
        return LogicLevel::Low;
    if (volts >= s_highThresholdVolts)
        return LogicLevel::High;
    return LogicLevel::Undefined;
}

QString LogicReference::levelName(LogicLevel level)
{
    switch (level) {
    case LogicLevel::Low:       return QStringLiteral("Low");
    case LogicLevel::High:      return QStringLiteral("High");
    case LogicLevel::Undefined: return QStringLiteral("Undefined");
    }
    return QStringLiteral("Undefined");
}

QString LogicReference::floatingInputWarning()
{
    return QStringLiteral("Floating input detected.");
}

} // namespace Core
