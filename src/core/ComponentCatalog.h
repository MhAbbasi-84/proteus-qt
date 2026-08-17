#pragma once

#include <QString>
#include <QVector>
#include <QColor>

namespace Core {

// نوع فنی هر قطعه؛ برای رسم نماد شماتیک و رفتار آینده (شبیه‌سازی) استفاده می‌شود
enum class ComponentType {
    Resistor,
    Capacitor,
    Inductor,
    Diode,
    LED,
    ZenerDiode,
    Transistor,
    Battery,
    DCSource,
    ACSource,
    PulseGenerator,   // تولیدکننده کلاک (موج مربعی) برای مدارهای ترتیبی
    Ground,
    Switch,
    PushButton,       // دکمه فشاری: فقط تا زمان نگه‌داشتن کلیک، خروجی HIGH است
    SevenSegmentDisplay,
    ANDGate,
    ORGate,
    NOTGate,
    XORGate,
    NANDGate,
    DFlipFlop,
    Transformer,
    Connector,
};

// دسته‌بندی استاندارد الکترونیکی برای سازماندهی کتابخانه
enum class ComponentCategory {
    Analog,
    Digital,
    PowerSources,
    InteractiveIO,   // قطعات تعاملی و خروجی ساده: کلید، دکمه، LED، سون‌سگمنت
    Converters,
    Connectors,
};

// تعریف یک قطعه در کتابخانه: شناسه یکتا، نام نمایشی، دسته و نوع فنی
struct ComponentDefinition {
    QString           id;
    QString           name;
    ComponentCategory category = ComponentCategory::Analog;
    ComponentType     type     = ComponentType::Resistor;
};

// کاتالوگ ثابت قطعات داخلی برنامه. در بخش‌های بعدی می‌توان این را به
// بارگذاری از فایل/دیتابیس نیز گسترش داد بدون تغییر رابط کاربری.
class ComponentCatalog
{
public:
    static QVector<ComponentCategory> allCategories();
    static QVector<ComponentDefinition> allComponents();
    static QVector<ComponentDefinition> componentsInCategory(ComponentCategory category);

    static QString categoryName(ComponentCategory category);
    static QColor  categoryColor(ComponentCategory category);

    // جستجوی یک قطعه بر اساس شناسه‌ی یکتا؛ در صورت نبود، تعریف پیش‌فرض برمی‌گرداند
    static ComponentDefinition findById(const QString &id, bool *found = nullptr);
};

} // namespace Core
