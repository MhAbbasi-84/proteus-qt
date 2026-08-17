#pragma once

#include "LogicTypes.h"

namespace Core {

// مدل رفتاری یک فلیپ‌فلاپ نوع D با ورودی‌های D و CLK و خروجی Q.
// مقدار D فقط در لحظه‌ی «لبه‌ی بالارونده»ی CLK (گذار از Low به High)
// در Q ذخیره می‌شود؛ در بقیه‌ی حالات (از جمله وقتی CLK ثابت روی High
// می‌ماند) خروجی تغییر نمی‌کند.
//
// این مدل کاملاً مستقل از نرخ فراخوانی (Frame Rate) موتور شبیه‌سازی
// است: به‌جای Polling دوره‌ای، صرفاً سطح CLK را نسبت به آخرین سطح
// دیده‌شده مقایسه می‌کند؛ پس چه updateClock() هر فریم صدا زده شود چه
// فقط هر بار که واقعاً چیزی تغییر کرده، رفتار منطقی یکسان می‌ماند.
class DFlipFlopModel
{
public:
    DFlipFlopModel();

    LogicLevel output() const { return m_q; }

    // با هر تغییر ولتاژ/سطح D یا CLK فراخوانی شود. اگر لبه‌ی بالارونده
    // تشخیص داده شود، dInput در خروجی Q ذخیره می‌شود (اگر dInput خودش
    // Undefined باشد، Q هم Undefined می‌شود و هشدار استاندارد پروژه در
    // warningOut قرار می‌گیرد).
    void updateClock(LogicLevel newClockLevel, LogicLevel dInput, QString *warningOut = nullptr);

    // بازنشانی به حالت اولیه (Q=Low، بدون لبه‌ی قبلی)
    void reset();

private:
    LogicLevel m_previousClock;
    LogicLevel m_q;
};

} // namespace Core
