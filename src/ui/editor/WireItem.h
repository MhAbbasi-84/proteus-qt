#pragma once

#include <QGraphicsItem>
#include <QPainterPath>
#include <QVector>
#include <QPointF>

namespace UI {

class PlaceholderComponentItem;
class JunctionDotItem;

// یک سیم روی بوم؛ مسیر آن همیشه به‌صورت خودکار با زوایای قائم (۹۰
// درجه) رسم می‌شود. بین دو سر می‌تواند صفر یا چند «نقطه‌ی خم دستی»
// (Waypoint) هم وجود داشته باشد — وقتی کاربر حین کشیدن سیم روی فضای
// خالی کلیک می‌کند تا مسیر را دستی دور بزند (مثلاً برای اجتناب از
// تداخل با قطعات دیگر). بین هر دو نقطه‌ی متوالی (سر/Waypoint)، در
// صورت هم‌راستا نبودن، یک گوشه‌ی میانی خودکار اضافه می‌شود تا کل مسیر
// همیشه کاملاً قائم‌الزاویه بماند. هر سر می‌تواند یکی از این دو باشد:
//   ۱) پایه‌ی یک قطعه (Component + PinIndex) — پویا؛ با جابجایی یا
//      چرخش قطعه، خودکار به‌روزرسانی می‌شود (نگاه کنید به
//      DesignScene::notifyComponentMoved)
//   ۲) نقطه‌ی ثابتی روی مسیر یک سیم دیگر — وقتی کاربر سیم‌کشی جدید را
//      دقیقاً روی سیم موجودی تمام کند؛ در این حالت یک JunctionDotItem
//      به‌عنوان فرزند این سیم ساخته می‌شود.
class WireItem : public QGraphicsItem
{
public:
    explicit WireItem(QGraphicsItem *parent = nullptr);
    ~WireItem() override;

    void setStartPin(PlaceholderComponentItem *component, int pinIndex);
    void setEndPin(PlaceholderComponentItem *component, int pinIndex);

    // onWire غیر-nullptr یعنی این سر دقیقاً روی سیمِ onWire قرار گرفته
    // و باید یک گره اتصال (Junction Dot) در همین نقطه ساخته شود
    void setStartFixedPoint(const QPointF &scenePoint, WireItem *onWire = nullptr);
    void setEndFixedPoint(const QPointF &scenePoint, WireItem *onWire = nullptr);

    // --- نقاط خم دستی (Waypoints) ---
    // در حین کشیدن سیم، هر کلیک روی فضای خالی یک Waypoint جدید در انتهای
    // لیست اضافه می‌کند (مسیر رسم‌شده بلافاصله از آن نقطه عبور می‌کند)؛
    // Esc آخرین Waypoint را حذف می‌کند (نه کل سیم را لغو).
    void addWaypoint(const QPointF &scenePoint);
    void removeLastWaypoint();
    int waypointCount() const { return m_waypoints.size(); }
    QVector<QPointF> waypoints() const { return m_waypoints; }
    void setWaypoints(const QVector<QPointF> &waypoints); // برای بازسازی از فایل ذخیره‌شده

    // در حالت پیش‌نمایش (حین کشیدن سیم، قبل از اتصال نهایی)، سیم با
    // خط‌چین و رنگ خنثی رسم می‌شود
    void setPreviewMode(bool preview);

    // بازمحاسبه‌ی مسیر بر اساس موقعیت فعلی سرها؛ بعد از جابجایی/چرخش
    // قطعه‌ی متصل باید فراخوانی شود (این کار را DesignScene خودکار انجام می‌دهد)
    void updateRoute();

    PlaceholderComponentItem *startComponent() const { return m_start.component; }
    PlaceholderComponentItem *endComponent() const { return m_end.component; }
    int startPinIndex() const { return m_start.pinIndex; }
    int endPinIndex() const { return m_end.pinIndex; }
    QPointF startFixedPoint() const { return m_start.fixedPoint; }
    QPointF endFixedPoint() const { return m_end.fixedPoint; }

    // سیمی که این سر روی آن Junction ساخته (nullptr یعنی به پایه‌ی
    // قطعه وصل است یا نقطه‌ی آزاد است، نه Junction). برای سریالایز
    // کردن و همچنین پاک‌سازی امن ارجاع در صورت حذف آن سیم لازم است.
    WireItem *startJunctionWire() const { return m_start.junctionWire; }
    WireItem *endJunctionWire() const { return m_end.junctionWire; }

    // اگر یکی از سرهای این سیم روی target جانکشن ساخته بود، آن ارجاع
    // را پاک می‌کند (بدون حذف خودِ این سیم)؛ هنگام حذف شدن سیم target
    // توسط DesignScene فراخوانی می‌شود تا اشاره‌گر آویزان باقی نماند.
    void clearJunctionReference(WireItem *target);

    // آیا نقطه‌ی داده‌شده (در مختصات صحنه) روی مسیر این سیم قرار دارد
    bool containsScenePoint(const QPointF &scenePos) const;

    // نقطه‌ی متناظر با یک موقعیت نسبی (اندیس پاره‌خط + کسر طول) روی
    // مسیر فعلی این سیم؛ اندیس نامعتبر را به نزدیک‌ترین پاره‌خط معتبر
    // محدود می‌کند (نباید کرش کند، حتی اگر تعداد پاره‌خط‌ها کم شده باشد)
    QPointF pointAtSegment(int segmentIndex, qreal t) const;

    // نزدیک‌ترین پاره‌خط مسیر فعلی به یک نقطه، به‌همراه کسر طول روی آن
    // پاره‌خط؛ هنگام ایجاد یک Junction جدید روی این سیم استفاده می‌شود
    void findClosestSegment(const QPointF &point, int *outSegmentIndex, qreal *outT) const;

    // اگر این سیم (از طریق سر ابتدا یا انتها) روی hostWire یک Junction
    // ساخته باشد، موقعیت آن سر را طبق مسیر جدیدِ hostWire به‌روز می‌کند.
    // با تغییر مسیر سیم میزبان (بخاطر جابجایی/چرخش قطعه‌ی متصل به آن)
    // توسط DesignScene فراخوانی می‌شود.
    void updateJunctionPosition(WireItem *hostWire);

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    struct Endpoint {
        PlaceholderComponentItem *component = nullptr;
        int pinIndex = -1;
        QPointF fixedPoint;
        WireItem *junctionWire = nullptr;

        // موقعیت نسبی روی مسیر سیم میزبان (کدام پاره‌خط + چه کسری از
        // طول آن)؛ برای این‌که وقتی میزبان به‌خاطر جابجایی/چرخش قطعه‌ی
        // متصلش دوباره مسیریابی می‌شود، بتوان دقیقاً همان نقطه‌ی نسبی
        // را روی مسیر جدید پیدا کرد (نگاه کنید به updateJunctionPosition)
        int junctionSegmentIndex = -1;
        qreal junctionSegmentT = 0.0;

        QPointF resolve() const;
    };

    void rebuildGeometry();

    Endpoint m_start;
    Endpoint m_end;
    QVector<QPointF> m_waypoints;

    // اشاره‌گر به گره‌ی اتصال گرافیکی هر سر (اگر آن سر روی سیم دیگری
    // Junction ساخته باشد)؛ مالکیت آن‌ها با Qt (فرزندی از این آیتم) است،
    // این‌جا فقط برای جابجا کردنشان هنگام تغییر مسیر میزبان نگه داشته می‌شوند
    JunctionDotItem *m_startJunctionDot = nullptr;
    JunctionDotItem *m_endJunctionDot = nullptr;
    QVector<QPointF> m_routePoints;
    QPainterPath m_hitShape;
    QRectF m_boundingRect;
    bool m_preview = false;
};

} // namespace UI
