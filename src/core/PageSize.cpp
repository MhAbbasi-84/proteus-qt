#include "PageSize.h"

#include <algorithm>

namespace Core {

QSizeF PageSize::baseSizeMm(PageSizeType type)
{
    switch (type) {
    case PageSizeType::A4:     return QSizeF(210.0, 297.0);
    case PageSizeType::A3:     return QSizeF(297.0, 420.0);
    case PageSizeType::A2:     return QSizeF(420.0, 594.0);
    case PageSizeType::A1:     return QSizeF(594.0, 841.0);
    case PageSizeType::A0:     return QSizeF(841.0, 1189.0);
    case PageSizeType::Custom: return QSizeF(297.0, 210.0);
    }
    return QSizeF(210.0, 297.0);
}

QString PageSize::displayName(PageSizeType type)
{
    switch (type) {
    case PageSizeType::A4:     return QStringLiteral("A4");
    case PageSizeType::A3:     return QStringLiteral("A3");
    case PageSizeType::A2:     return QStringLiteral("A2");
    case PageSizeType::A1:     return QStringLiteral("A1");
    case PageSizeType::A0:     return QStringLiteral("A0");
    case PageSizeType::Custom: return QStringLiteral("Custom");
    }
    return QString();
}

QVector<PageSizeType> PageSize::standardTypes()
{
    return {
        PageSizeType::A4,
        PageSizeType::A3,
        PageSizeType::A2,
        PageSizeType::A1,
        PageSizeType::A0,
        PageSizeType::Custom
    };
}

QSizeF PageSize::effectiveSizeMm() const
{
    QSizeF base = (type == PageSizeType::Custom)
                      ? QSizeF(customWidthMm, customHeightMm)
                      : baseSizeMm(type);

    double w = base.width();
    double h = base.height();

    const bool baseIsPortrait = h >= w;
    const bool wantPortrait   = (orientation == PageOrientation::Portrait);

    if (baseIsPortrait != wantPortrait)
        std::swap(w, h);

    return QSizeF(w, h);
}

} // namespace Core
