#pragma once

#include <QGraphicsScene>
#include <QRectF>
#include <QSizeF>
#include <QPointF>
#include <QList>
#include <QMultiHash>

namespace UI {

class WireItem;
class PlaceholderComponentItem;

// صحنه‌ی گرافیکی بوم طراحی: مسئول رسم شبکه‌ی راهنما (Grid)،
// نگه‌داری وضعیت Snap-to-Grid، کادر صفحه‌ی طراحی و — از بخش سیم‌کشی
// به بعد — رجیستری سیم‌های متصل به هر قطعه (برای به‌روزرسانی خودکار
// مسیر سیم هنگام جابجایی/چرخش قطعه) و حذف امن هم‌زمان قطعه+سیم.
class DesignScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit DesignScene(QObject *parent = nullptr);

    void setGridSize(double sizeInPixels);
    double gridSize() const { return m_gridSize; }

    void setSnapEnabled(bool enabled);
    bool isSnapEnabled() const { return m_snapEnabled; }

    void setGridVisible(bool visible);
    bool isGridVisible() const { return m_gridVisible; }

    // نزدیک‌ترین نقطه‌ی تقاطع شبکه به مختصات داده‌شده را برمی‌گرداند.
    // اگر Snap غیرفعال باشد، همان نقطه‌ی ورودی بدون تغییر برگردانده می‌شود.
    QPointF snapToGrid(const QPointF &scenePos) const;

    // تنظیم اندازه‌ی بوم طراحی بر حسب میلی‌متر (با ضریب تبدیل به پیکسل)
    void setPageRectMm(const QSizeF &sizeMm, double pixelsPerMm);
    QRectF pageRect() const { return m_pageRect; }

    // --- رجیستری سیم‌ها (سیستم سیم‌کشی) ---

    // ثبت/لغو ثبت یک سیم در نگاشت «قطعه → سیم‌های متصل به آن»
    void registerWire(WireItem *wire);
    void unregisterWire(WireItem *wire);

    // با جابجایی/چرخش/قرینه‌سازی یک قطعه فراخوانی می‌شود تا مسیر همه‌ی
    // سیم‌های متصل به آن دوباره محاسبه شود (بدون قطع شدن اتصال گرافیکی)
    void notifyComponentMoved(PlaceholderComponentItem *component);

    // هنگام حذف یک قطعه، تمام سیم‌های متصل به آن را هم حذف می‌کند
    void removeWiresConnectedTo(PlaceholderComponentItem *component);

    // نزدیک‌ترین سیم به یک نقطه از صحنه (برای ایجاد Junction هنگام
    // پایان دادن سیم‌کشی جدید دقیقاً روی یک سیم موجود)
    WireItem *wireAt(const QPointF &scenePos) const;

    // همه‌ی سیم‌های ثبت‌شده، به ترتیب ایجاد (برای سریالایز کردن پروژه)
    QList<WireItem *> allWires() const { return m_allWires; }

    // --- وابستگی‌های Junction (سیم روی سیم) ---

    // dependentWire سرش را روی hostWire به‌صورت Junction وصل کرده؛ این
    // وابستگی را ثبت کن تا با تغییر مسیر hostWire، dependentWire هم مطلع شود
    void registerJunctionDependency(WireItem *hostWire, WireItem *dependentWire);

    // با تغییر مسیر hostWire (چون قطعه‌ای که به آن وصل است جابجا/چرخانده
    // شده) فراخوانی می‌شود تا همه‌ی سیم‌هایی که رویش Junction دارند به‌روز شوند
    void notifyWireRouteChanged(WireItem *hostWire);

    // حذف امنِ گروهی از آیتم‌ها: ابتدا سیم‌ها و سپس قطعات حذف می‌شوند
    // تا اگر هم قطعه و هم سیمِ متصل به آن هم‌زمان انتخاب شده باشند،
    // حذف دوباره (Double-Delete/UB) رخ ندهد.
    void deleteItems(const QList<QGraphicsItem *> &items);

    // پاک‌سازی کامل صحنه (هنگام باز کردن/ساخت پروژه‌ی جدید)؛ به‌جای
    // QGraphicsScene::clear() مستقیم از این متد استفاده شود تا رجیستری
    // سیم‌ها هم به‌درستی خالی شود و منطق تمیزکاری مخرب‌ها غیرفعال بماند
    void clearAll();
    bool isClearing() const { return m_isClearing; }

protected:
    void drawBackground(QPainter *painter, const QRectF &rect) override;

private:
    double m_gridSize     = 20.0;  // فاصله‌ی خطوط شبکه بر حسب پیکسل صحنه
    int    m_majorGridEvery = 5;   // هر چند خط، یک خط اصلی (پررنگ‌تر) رسم شود
    bool   m_snapEnabled  = true;
    bool   m_gridVisible  = true;

    QRectF m_pageRect; // کادر بوم طراحی (صفحه سفید)

    QList<WireItem *> m_allWires;
    QMultiHash<PlaceholderComponentItem *, WireItem *> m_wiresByComponent;
    QMultiHash<WireItem *, WireItem *> m_junctionDependents; // میزبان → وابسته‌ها
    int m_wireNotifyDepth = 0; // محافظ در برابر وابستگی دایره‌ای احتمالی Junction
    bool m_isClearing = false;
};

} // namespace UI
