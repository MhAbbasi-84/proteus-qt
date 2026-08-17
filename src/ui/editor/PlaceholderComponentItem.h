#pragma once

#include <QGraphicsItem>
#include <QString>
#include <QColor>
#include <QVector>
#include <QPointF>

#include "core/ComponentCatalog.h"
#include "core/LogicGateModel.h"
#include "core/DFlipFlopModel.h"

namespace UI {

// آیتم قابل‌جابجایی نماینده‌ی یک نمونه (Instance) از قطعه روی بوم.
// نماد شماتیک واقعی آن با ComponentSymbolPainter رسم می‌شود، پس ظاهر
// آن با کتابخانه‌ی قطعات کاملاً هماهنگ است. هر نمونه یک برچسب یکتا
// (Designator مثل R1، C2) و در صورت وجود، یک مقدار فنی (مثل 220R یا
// 5V) دارد که هر دو از پنجره‌ی ویژگی‌ها (دبل‌کلیک) قابل ویرایش‌اند.
//
// چرخش (۹۰/۱۸۰/۲۷۰) و قرینه‌سازی افقی/عمودی از طریق یک QTransform
// واحد اعمال می‌شوند؛ به همین دلیل مختصات پایه‌ها (scenePinPositions)
// همیشه بدون نیاز به محاسبه‌ی دستی مثلثاتی صحیح باقی می‌مانند و برای
// بخش سیم‌کشیِ بعدی آماده‌اند.
//
// اگر نوع قطعه یک گیت منطقی یا فلیپ‌فلاپ D باشد، این نمونه یک مدل
// رفتاری (Core::LogicGateModel / Core::DFlipFlopModel) هم نگه می‌دارد؛
// تعداد ورودی و تأخیر انتشار هر گیت از پنجره‌ی ویژگی‌ها قابل تنظیم است
// و برای موتور شبیه‌سازیِ بخش‌های بعدی آماده‌ی استفاده خواهد بود.
class PlaceholderComponentItem : public QGraphicsItem
{
public:
    explicit PlaceholderComponentItem(const Core::ComponentDefinition &definition,
                                       QGraphicsItem *parent = nullptr);
    ~PlaceholderComponentItem() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    QString label() const { return m_definition.name; }
    Core::ComponentDefinition definition() const { return m_definition; }

    QString designator() const { return m_designator; }
    void setDesignator(const QString &designator);

    QString value() const { return m_value; }
    void setValue(const QString &value);

    bool hasValueField() const { return m_hasValueField; }

    // چرخش ۹۰ درجه (پیش‌فرض ساعتگرد؛ در جهت مخالف با clockwise=false)
    void rotateStep(bool clockwise = true);
    void toggleMirrorHorizontal();
    void toggleMirrorVertical();

    // مقادیر مطلق چرخش/قرینه؛ برای بازسازی دقیق وضعیت هنگام بارگذاری
    // پروژه از فایل (بخش ۱۰) لازم است، جدا از عملگرهای نسبی بالا
    qreal rotationDegrees() const { return m_rotationDegrees; }
    void setRotationDegrees(qreal degrees);
    bool isMirroredHorizontal() const { return m_mirroredHorizontal; }
    bool isMirroredVertical() const { return m_mirroredVertical; }
    void setMirrored(bool horizontal, bool vertical);

    // مختصات پایه‌های قطعه روی صحنه (پس از اعمال چرخش/قرینه/جابجایی)
    QVector<QPointF> scenePinPositions() const;

    // تعداد پایه‌های این قطعه: قطعات معمولی همیشه دوپایه‌اند؛ گیت‌های
    // منطقی N+۱ پایه دارند (N ورودی + ۱ خروجی، طبق gateModel()->inputCount())
    // و فلیپ‌فلاپ D سه‌پایه است (D، CLK، Q)
    int pinCount() const { return localPinPoints().size(); }

    // هایلایت کردن یک پایه‌ی مشخص هنگام نزدیک شدن نشانگر موس (بخش
    // سیم‌کشی)؛ -1 یعنی هیچ پایه‌ای هایلایت نیست
    void setHighlightedPin(int pinIndex);
    int highlightedPin() const { return m_highlightedPinIndex; }

    // مدل رفتاری گیت منطقی (nullptr برای قطعاتی که گیت نیستند)
    Core::LogicGateModel *gateModel() const { return m_gateModel; }

    // مدل رفتاری فلیپ‌فلاپ D (nullptr برای قطعاتی که فلیپ‌فلاپ نیستند)
    Core::DFlipFlopModel *flipFlopModel() const { return m_flipFlopModel; }

    // پس از تغییر تعداد ورودی یک گیت (از پنجره‌ی ویژگی‌ها) فراخوانی شود
    // تا هم نماد گرافیکی دوباره رسم شود و هم سیم‌های متصل به پایه‌های
    // این قطعه مسیر خود را با چیدمان جدید پایه‌ها هماهنگ کنند
    void notifyPinsChanged();

    // بازنشانی شمارنده‌های تولید برچسب یکتا (هنگام بارگذاری/ساخت پروژه‌ی
    // جدید در همان اجرای برنامه فراخوانی می‌شود تا از R1 دوباره شروع شود)
    static void resetDesignatorCounters();

    // هنگام بارگذاری یک پروژه از فایل، برچسب‌های موجود (مثل R5) را با
    // این متد اعلام کنید تا شمارنده‌ی داخلی برای قطعات بعدی که کاربر
    // اضافه می‌کند از عددی بزرگ‌تر شروع شود (بدون برخورد نام)
    static void ensureDesignatorCounterAtLeast(const QString &fullDesignator);

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    void updateTransform();
    QVector<QPointF> localPinPoints() const;

    Core::ComponentDefinition m_definition;
    QColor m_accentColor;
    QRectF m_symbolRect;
    QRectF m_fullRect;

    QString m_designator;
    QString m_value;
    bool m_hasValueField = false;

    qreal m_rotationDegrees = 0.0;
    bool  m_mirroredHorizontal = false;
    bool  m_mirroredVertical   = false;

    int m_highlightedPinIndex = -1;

    Core::LogicGateModel *m_gateModel = nullptr;
    Core::DFlipFlopModel *m_flipFlopModel = nullptr;
};

} // namespace UI
