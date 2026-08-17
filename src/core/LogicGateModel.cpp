#include "LogicGateModel.h"

namespace Core {

LogicGateModel::LogicGateModel(LogicGateKind kind)
    : m_kind(kind)
    , m_inputCount(minimumInputCount(kind))
    , m_propagationDelayNs(defaultPropagationDelayNs(kind))
{
}

QString LogicGateModel::kindName() const
{
    switch (m_kind) {
    case LogicGateKind::AND:  return QStringLiteral("AND");
    case LogicGateKind::OR:   return QStringLiteral("OR");
    case LogicGateKind::NOT:  return QStringLiteral("NOT");
    case LogicGateKind::XOR:  return QStringLiteral("XOR");
    case LogicGateKind::NAND: return QStringLiteral("NAND");
    }
    return QStringLiteral("?");
}

int LogicGateModel::minimumInputCount(LogicGateKind kind)
{
    return (kind == LogicGateKind::NOT) ? 1 : 2;
}

void LogicGateModel::setInputCount(int count)
{
    const int minimum = minimumInputCount(m_kind);
    if (m_kind == LogicGateKind::NOT) {
        m_inputCount = 1; // NOT همیشه دقیقاً یک ورودی دارد، قابل تغییر نیست
        return;
    }
    m_inputCount = (count < minimum) ? minimum : count;
}

double LogicGateModel::defaultPropagationDelayNs(LogicGateKind kind)
{
    // مقادیر معمول و تقریبی خانواده‌ی منطقی TTL برای هر نوع گیت؛ کاربر
    // می‌تواند پیش از شروع شبیه‌سازی این مقدار را برای هر نمونه تغییر دهد
    switch (kind) {
    case LogicGateKind::NOT:  return 5.0;
    case LogicGateKind::AND:
    case LogicGateKind::OR:   return 7.0;
    case LogicGateKind::NAND: return 6.0;
    case LogicGateKind::XOR:  return 9.0;
    }
    return 7.0;
}

void LogicGateModel::setPropagationDelayNs(double nanoseconds)
{
    m_propagationDelayNs = (nanoseconds < 0.0) ? 0.0 : nanoseconds;
}

LogicLevel LogicGateModel::evaluate(const QVector<LogicLevel> &inputs, QString *warningOut) const
{
    // قانون یکسان برای همه‌ی گیت‌ها: هر ورودی Undefined (به هر دلیلی:
    // ولتاژ در بازه‌ی ممنوعه، شناور بودن سیم، یا تقابل چند درایور) کل
    // خروجی را Undefined می‌کند و هشدار استاندارد پروژه صادر می‌شود.
    for (LogicLevel input : inputs) {
        if (input == LogicLevel::Undefined) {
            if (warningOut)
                *warningOut = LogicReference::floatingInputWarning();
            return LogicLevel::Undefined;
        }
    }

    if (inputs.isEmpty())
        return LogicLevel::Undefined;

    switch (m_kind) {
    case LogicGateKind::NOT:
        return (inputs.first() == LogicLevel::High) ? LogicLevel::Low : LogicLevel::High;

    case LogicGateKind::AND: {
        for (LogicLevel input : inputs)
            if (input == LogicLevel::Low)
                return LogicLevel::Low;
        return LogicLevel::High;
    }

    case LogicGateKind::NAND: {
        for (LogicLevel input : inputs)
            if (input == LogicLevel::Low)
                return LogicLevel::High;
        return LogicLevel::Low;
    }

    case LogicGateKind::OR: {
        for (LogicLevel input : inputs)
            if (input == LogicLevel::High)
                return LogicLevel::High;
        return LogicLevel::Low;
    }

    case LogicGateKind::XOR: {
        // تعمیم N-ورودی: خروجی High است اگر تعداد ورودی‌های High فرد باشد
        int highCount = 0;
        for (LogicLevel input : inputs)
            if (input == LogicLevel::High)
                ++highCount;
        return (highCount % 2 == 1) ? LogicLevel::High : LogicLevel::Low;
    }
    }

    return LogicLevel::Undefined;
}

} // namespace Core
