#pragma once

#include "core/ComponentCatalog.h"

#include <QRectF>
#include <QColor>
#include <QIcon>

class QPainter;

namespace UI {

// یوتیلیتی استاتیک برای رسم نماد مداری (شماتیک) استاندارد هر نوع قطعه.
// هم در پیش‌نمایش کتابخانه و هم روی بوم طراحی (PlaceholderComponentItem)
// استفاده می‌شود تا ظاهر قطعات در همه‌جا یکسان و حرفه‌ای باشد.
class ComponentSymbolPainter
{
public:
    // inputCount فقط برای گیت‌های منطقی معنا دارد (AND/OR/NAND/XOR)؛ برای
    // بقیه‌ی انواع قطعه نادیده گرفته می‌شود. باید با تعداد ورودی واقعیِ
    // LogicGateModel مربوطه هماهنگ باشد تا خطوط ورودی رسم‌شده دقیقاً روی
    // محل واقعی پایه‌ها (PlaceholderComponentItem::localPinPoints) بیفتند.
    static void paint(QPainter *painter, Core::ComponentType type,
                       const QRectF &rect, const QColor &color, int inputCount = 2);

    // آیکون دایره‌ای کوچک با رنگ مشخص، برای نمایش دسته‌بندی در لیست‌ها
    static QIcon categoryDotIcon(const QColor &color, int diameter = 12);
};

} // namespace UI
