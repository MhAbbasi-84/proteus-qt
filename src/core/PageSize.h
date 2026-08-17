#pragma once

#include <QString>
#include <QSizeF>
#include <QVector>

namespace Core {

// انواع استاندارد ابعاد صفحه طراحی (بر حسب میلی‌متر)
enum class PageSizeType {
    A4,
    A3,
    A2,
    A1,
    A0,
    Custom
};

enum class PageOrientation {
    Portrait,
    Landscape
};

struct PageSize {
    PageSizeType    type        = PageSizeType::A4;
    PageOrientation orientation = PageOrientation::Landscape;

    // فقط زمانی استفاده می‌شود که type برابر Custom باشد
    double customWidthMm  = 297.0;
    double customHeightMm = 210.0;

    // ابعاد پایه (بدون در نظر گرفتن جهت صفحه) بر حسب میلی‌متر
    static QSizeF baseSizeMm(PageSizeType type);

    // نام قابل‌نمایش هر نوع، برای نمایش در UI
    static QString displayName(PageSizeType type);

    // لیست همه‌ی انواع استاندارد، برای پر کردن QComboBox
    static QVector<PageSizeType> standardTypes();

    // ابعاد نهایی صفحه با اعمال جهت (portrait/landscape) و مقادیر سفارشی
    QSizeF effectiveSizeMm() const;
};

} // namespace Core
