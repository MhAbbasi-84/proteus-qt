#include "WireItem.h"
#include "PlaceholderComponentItem.h"
#include "JunctionDotItem.h"
#include "DesignScene.h"

#include <QPainter>
#include <QPen>
#include <QColor>
#include <QPainterPathStroker>
#include <QStyleOptionGraphicsItem>
#include <limits>

namespace UI {

QPointF WireItem::Endpoint::resolve() const
{
    if (component) {
        const QVector<QPointF> pins = component->scenePinPositions();
        if (pinIndex >= 0 && pinIndex < pins.size())
            return pins.at(pinIndex);
        // پایه‌ی موردنظر دیگر وجود ندارد (مثلاً بعد از کاهش تعداد ورودی
        // یک گیت)؛ به‌جای پرش به مبدأ صحنه، نزدیک خود قطعه می‌ماند
        return component->pos();
    }
    return fixedPoint;
}

WireItem::WireItem(QGraphicsItem *parent)
    : QGraphicsItem(parent)
{
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setZValue(5); // زیر قطعات (Z=10) و بالای شبکه‌ی بوم
}

WireItem::~WireItem()
{
    // اگر کل صحنه در حال پاک‌سازی کامل است (clearAll)، رجیستری به‌زودی
    // یک‌جا خالی می‌شود؛ دست‌کاری آن هم‌زمان با حذف انبوه آیتم‌های Qt
    // ایمن نیست، پس این مرحله را نادیده می‌گیریم.
    if (auto *designScene = qobject_cast<DesignScene *>(scene())) {
        if (!designScene->isClearing())
            designScene->unregisterWire(this);
    }
}

void WireItem::setStartPin(PlaceholderComponentItem *component, int pinIndex)
{
    m_start.component = component;
    m_start.pinIndex = pinIndex;
    m_start.junctionWire = nullptr;
    updateRoute();
}

void WireItem::setEndPin(PlaceholderComponentItem *component, int pinIndex)
{
    m_end.component = component;
    m_end.pinIndex = pinIndex;
    m_end.junctionWire = nullptr;
    updateRoute();
}

void WireItem::setStartFixedPoint(const QPointF &scenePoint, WireItem *onWire)
{
    m_start.component = nullptr;
    m_start.pinIndex = -1;
    m_start.fixedPoint = scenePoint;
    m_start.junctionWire = onWire;

    if (onWire) {
        onWire->findClosestSegment(scenePoint, &m_start.junctionSegmentIndex, &m_start.junctionSegmentT);
        if (!m_startJunctionDot)
            m_startJunctionDot = new JunctionDotItem(scenePoint, this);
        else
            m_startJunctionDot->setPos(scenePoint);
    } else {
        m_start.junctionSegmentIndex = -1;
        m_start.junctionSegmentT = 0.0;
    }

    updateRoute();
}

void WireItem::setEndFixedPoint(const QPointF &scenePoint, WireItem *onWire)
{
    m_end.component = nullptr;
    m_end.pinIndex = -1;
    m_end.fixedPoint = scenePoint;
    m_end.junctionWire = onWire;

    if (onWire) {
        onWire->findClosestSegment(scenePoint, &m_end.junctionSegmentIndex, &m_end.junctionSegmentT);
        if (!m_endJunctionDot)
            m_endJunctionDot = new JunctionDotItem(scenePoint, this);
        else
            m_endJunctionDot->setPos(scenePoint);
    } else {
        m_end.junctionSegmentIndex = -1;
        m_end.junctionSegmentT = 0.0;
    }

    updateRoute();
}

void WireItem::clearJunctionReference(WireItem *target)
{
    if (m_start.junctionWire == target)
        m_start.junctionWire = nullptr;
    if (m_end.junctionWire == target)
        m_end.junctionWire = nullptr;
}

void WireItem::setPreviewMode(bool preview)
{
    m_preview = preview;
    update();
}

void WireItem::addWaypoint(const QPointF &scenePoint)
{
    m_waypoints.append(scenePoint);
    updateRoute();
}

void WireItem::removeLastWaypoint()
{
    if (!m_waypoints.isEmpty()) {
        m_waypoints.removeLast();
        updateRoute();
    }
}

void WireItem::setWaypoints(const QVector<QPointF> &waypoints)
{
    m_waypoints = waypoints;
    updateRoute();
}

void WireItem::updateRoute()
{
    prepareGeometryChange();
    rebuildGeometry();
    update();

    // اگر سیم دیگری روی این سیم Junction ساخته، حالا که مسیر عوض شده،
    // آن سیم هم باید موقعیت گره‌اش را با مسیر جدید هماهنگ کند
    if (auto *designScene = qobject_cast<DesignScene *>(scene()))
        designScene->notifyWireRouteChanged(this);
}

void WireItem::rebuildGeometry()
{
    // فهرست کامل «لنگرها»: سر ابتدا، همه‌ی Waypointهای دستی به ترتیب، سر انتها
    QVector<QPointF> anchors;
    anchors.reserve(m_waypoints.size() + 2);
    anchors.append(m_start.resolve());
    anchors += m_waypoints;
    anchors.append(m_end.resolve());

    // بین هر دو لنگر متوالی، اگر از قبل هم‌راستا (هم‌سطح یا هم‌ستون)
    // نباشند، یک گوشه‌ی میانی خودکار اضافه می‌شود تا کل مسیر همیشه
    // کاملاً قائم‌الزاویه (۹۰ درجه) بماند؛ بدون Waypoint، این دقیقاً به
    // همان مسیر ساده‌ی دوقطعه‌ای قبلی تبدیل می‌شود.
    m_routePoints.clear();
    m_routePoints.append(anchors.first());

    for (int i = 1; i < anchors.size(); ++i) {
        const QPointF from = m_routePoints.last();
        const QPointF &to = anchors.at(i);

        const bool sameX = qFuzzyCompare(from.x() + 1.0, to.x() + 1.0);
        const bool sameY = qFuzzyCompare(from.y() + 1.0, to.y() + 1.0);
        if (!sameX && !sameY)
            m_routePoints.append(QPointF(to.x(), from.y()));

        m_routePoints.append(to);
    }

    QPainterPath path(m_routePoints.first());
    for (int i = 1; i < m_routePoints.size(); ++i)
        path.lineTo(m_routePoints.at(i));

    QPainterPathStroker stroker;
    stroker.setWidth(8.0); // نواری پهن‌تر از خط واقعی، برای هیت‌تست راحت‌تر کلیک/هاور
    m_hitShape = stroker.createStroke(path);
    m_boundingRect = m_hitShape.boundingRect();
}

QRectF WireItem::boundingRect() const
{
    return m_boundingRect;
}

QPainterPath WireItem::shape() const
{
    return m_hitShape;
}

bool WireItem::containsScenePoint(const QPointF &scenePos) const
{
    return m_hitShape.contains(mapFromScene(scenePos));
}

QPointF WireItem::pointAtSegment(int segmentIndex, qreal t) const
{
    if (m_routePoints.size() < 2)
        return pos();

    const int clampedIndex = qBound(0, segmentIndex, m_routePoints.size() - 2);
    const QPointF &a = m_routePoints.at(clampedIndex);
    const QPointF &b = m_routePoints.at(clampedIndex + 1);
    return a + (b - a) * qBound(0.0, t, 1.0);
}

void WireItem::findClosestSegment(const QPointF &point, int *outSegmentIndex, qreal *outT) const
{
    int bestIndex = 0;
    qreal bestT = 0.0;
    qreal bestDistanceSq = std::numeric_limits<qreal>::max();

    for (int i = 0; i + 1 < m_routePoints.size(); ++i) {
        const QPointF &a = m_routePoints.at(i);
        const QPointF &b = m_routePoints.at(i + 1);
        const QPointF ab = b - a;
        const qreal lengthSq = ab.x() * ab.x() + ab.y() * ab.y();

        qreal t = 0.0;
        if (lengthSq > 0.0001) {
            const QPointF ap = point - a;
            t = qBound(0.0, (ap.x() * ab.x() + ap.y() * ab.y()) / lengthSq, 1.0);
        }

        const QPointF projected = a + ab * t;
        const QPointF diff = point - projected;
        const qreal distanceSq = diff.x() * diff.x() + diff.y() * diff.y();

        if (distanceSq < bestDistanceSq) {
            bestDistanceSq = distanceSq;
            bestIndex = i;
            bestT = t;
        }
    }

    if (outSegmentIndex) *outSegmentIndex = bestIndex;
    if (outT) *outT = bestT;
}

void WireItem::updateJunctionPosition(WireItem *hostWire)
{
    bool changed = false;

    if (m_start.junctionWire == hostWire && m_start.junctionSegmentIndex >= 0) {
        m_start.fixedPoint = hostWire->pointAtSegment(m_start.junctionSegmentIndex, m_start.junctionSegmentT);
        if (m_startJunctionDot)
            m_startJunctionDot->setPos(m_start.fixedPoint);
        changed = true;
    }
    if (m_end.junctionWire == hostWire && m_end.junctionSegmentIndex >= 0) {
        m_end.fixedPoint = hostWire->pointAtSegment(m_end.junctionSegmentIndex, m_end.junctionSegmentT);
        if (m_endJunctionDot)
            m_endJunctionDot->setPos(m_end.fixedPoint);
        changed = true;
    }

    if (changed)
        updateRoute();
}

void WireItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *)
{
    if (m_routePoints.size() < 2)
        return;

    const bool selected = option->state & QStyle::State_Selected;

    painter->setRenderHint(QPainter::Antialiasing);

    QPen pen(selected ? QColor(230, 126, 34) : QColor(24, 110, 24));
    pen.setWidthF(2.0);
    pen.setCosmetic(true);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::MiterJoin);

    if (m_preview) {
        pen.setStyle(Qt::DashLine);
        pen.setColor(QColor(110, 110, 110));
    }

    painter->setPen(pen);
    for (int i = 1; i < m_routePoints.size(); ++i)
        painter->drawLine(m_routePoints.at(i - 1), m_routePoints.at(i));
}

} // namespace UI
