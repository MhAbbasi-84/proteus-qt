#include "DesignScene.h"
#include "WireItem.h"
#include "PlaceholderComponentItem.h"

#include <QPainter>
#include <QPen>
#include <QColor>
#include <QPolygonF>
#include <cmath>
#include <algorithm>
#include <utility>

namespace UI {

DesignScene::DesignScene(QObject *parent)
    : QGraphicsScene(parent)
{
}

void DesignScene::setGridSize(double sizeInPixels)
{
    if (sizeInPixels <= 0.0)
        return;

    m_gridSize = sizeInPixels;
    update();
}

void DesignScene::setSnapEnabled(bool enabled)
{
    m_snapEnabled = enabled;
}

void DesignScene::setGridVisible(bool visible)
{
    m_gridVisible = visible;
    update();
}

QPointF DesignScene::snapToGrid(const QPointF &scenePos) const
{
    if (!m_snapEnabled || m_gridSize <= 0.0)
        return scenePos;

    const qreal x = std::round(scenePos.x() / m_gridSize) * m_gridSize;
    const qreal y = std::round(scenePos.y() / m_gridSize) * m_gridSize;
    return QPointF(x, y);
}

void DesignScene::setPageRectMm(const QSizeF &sizeMm, double pixelsPerMm)
{
    const QSizeF sizePx(sizeMm.width() * pixelsPerMm, sizeMm.height() * pixelsPerMm);

    m_pageRect = QRectF(0, 0, sizePx.width(), sizePx.height());

    // کمی حاشیه‌ی اضافه اطراف بوم تا جابجایی (Pan) محدودیت آزاردهنده نداشته باشد
    const qreal margin = std::max(sizePx.width(), sizePx.height()) * 0.6;
    setSceneRect(m_pageRect.adjusted(-margin, -margin, margin, margin));

    update();
}

void DesignScene::drawBackground(QPainter *painter, const QRectF &rect)
{
    // پس‌زمینه‌ی فضای بیرون بوم؛ خاکستری روشن هماهنگ با تم برنامه
    painter->fillRect(rect, QColor(0xec, 0xe9, 0xd8));

    if (!m_pageRect.isValid())
        return;

    // خود بوم: رنگ خاکی/کرم مشخصه‌ی محیط طراحی شماتیک
    const QColor pageColor(0xd8, 0xd0, 0xae);
    painter->fillRect(m_pageRect, pageColor);

    // رسم شبکه‌ی راهنما به‌صورت نقطه‌ای، فقط داخل محدوده‌ی بوم.
    // از قلم کازمتیک (Cosmetic Pen) استفاده می‌شود تا اندازه‌ی نقاط
    // همیشه ثابت به پیکسل واقعی صفحه‌نمایش بماند و مستقل از سطح زوم
    // باشد؛ در غیر این صورت (وقتی ابعاد بوم بزرگ است و نمای اولیه با
    // Fit-to-View نسبتاً دور می‌شود) نقاط به کمتر از یک پیکسل می‌رسند
    // و عملاً نامرئی می‌شوند.
    const qreal deviceGridSpacing = m_gridSize * painter->worldTransform().m11();
    if (m_gridVisible && m_gridSize > 0.5 && deviceGridSpacing > 3.0) {
        const QRectF gridRect = rect.intersected(m_pageRect);

        const qreal left = std::floor(gridRect.left() / m_gridSize) * m_gridSize;
        const qreal top  = std::floor(gridRect.top()  / m_gridSize) * m_gridSize;

        QPen dotPen(QColor(0x8f, 0x82, 0x50));
        dotPen.setWidthF(1.8);       // عرض ثابت بر حسب پیکسل دستگاه
        dotPen.setCosmetic(true);    // با زوم مقیاس نمی‌شود، همیشه قابل مشاهده است
        dotPen.setCapStyle(Qt::RoundCap);
        painter->setPen(dotPen);
        painter->setBrush(Qt::NoBrush);

        for (qreal y = top; y <= gridRect.bottom(); y += m_gridSize) {
            for (qreal x = left; x <= gridRect.right(); x += m_gridSize) {
                painter->drawPoint(QPointF(x, y));
            }
        }
    }

    // کادر آبی دور بوم (مرز برگه‌ی شماتیک)
    QPen borderPen(QColor(0x22, 0x33, 0xaa));
    borderPen.setWidthF(1.4);
    borderPen.setCosmetic(true);
    painter->setPen(borderPen);
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(m_pageRect);

    // نشانگر مبدأ مختصات: لوزی آبی کوچک، مطابق نمای Proteus
    if (rect.intersects(QRectF(-10, -10, 20, 20))) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor(0x22, 0x33, 0xaa));
        QPolygonF diamond;
        constexpr qreal r = 4.0;
        diamond << QPointF(0, -r) << QPointF(r, 0) << QPointF(0, r) << QPointF(-r, 0);
        painter->drawPolygon(diamond);
    }
}

void DesignScene::registerWire(WireItem *wire)
{
    if (!wire)
        return;

    m_allWires.append(wire);
    if (PlaceholderComponentItem *startComponent = wire->startComponent())
        m_wiresByComponent.insert(startComponent, wire);
    if (PlaceholderComponentItem *endComponent = wire->endComponent())
        m_wiresByComponent.insert(endComponent, wire);
}

void DesignScene::unregisterWire(WireItem *wire)
{
    m_allWires.removeAll(wire);

    // چون یک سیم می‌تواند زیر دو کلید مختلف (قطعه‌ی ابتدا و انتها)
    // ثبت شده باشد، باید هر دو ورودی از نگاشت حذف شوند
    for (auto it = m_wiresByComponent.begin(); it != m_wiresByComponent.end(); ) {
        if (it.value() == wire)
            it = m_wiresByComponent.erase(it);
        else
            ++it;
    }

    // اگر سیم دیگری روی این سیم Junction ساخته بود، آن ارجاع را پاک کن
    // تا اشاره‌گر آویزان (Dangling) باقی نماند
    for (WireItem *other : std::as_const(m_allWires))
        other->clearJunctionReference(wire);

    // پاک‌سازی رجیستری وابستگی Junction: هم اگر این سیم میزبان (host) بود
    m_junctionDependents.remove(wire);
    // هم اگر این سیم خودش وابسته (dependent) به سیمی دیگر بود
    for (auto it = m_junctionDependents.begin(); it != m_junctionDependents.end(); ) {
        if (it.value() == wire)
            it = m_junctionDependents.erase(it);
        else
            ++it;
    }
}

void DesignScene::registerJunctionDependency(WireItem *hostWire, WireItem *dependentWire)
{
    if (!hostWire || !dependentWire || hostWire == dependentWire)
        return;
    m_junctionDependents.insert(hostWire, dependentWire);
}

void DesignScene::notifyWireRouteChanged(WireItem *hostWire)
{
    // محافظ ساده در برابر وابستگی دایره‌ای Junction (به‌ندرت رخ می‌دهد،
    // مثلاً اگر کاربر دو سیم را متقابلاً روی هم Junction بزند)؛ بدون این
    // محافظ، چنین حالتی می‌توانست به بازگشت بی‌نهایت منجر شود.
    if (m_wireNotifyDepth > 32)
        return;

    ++m_wireNotifyDepth;
    const QList<WireItem *> dependents = m_junctionDependents.values(hostWire);
    for (WireItem *dependent : dependents)
        dependent->updateJunctionPosition(hostWire);
    --m_wireNotifyDepth;
}

void DesignScene::notifyComponentMoved(PlaceholderComponentItem *component)
{
    const QList<WireItem *> wires = m_wiresByComponent.values(component);
    for (WireItem *wire : wires)
        wire->updateRoute();
}

void DesignScene::removeWiresConnectedTo(PlaceholderComponentItem *component)
{
    // یک کپی می‌گیریم چون خودِ unregisterWire (که از مخرب WireItem صدا
    // زده می‌شود) حین پیمایش، نگاشت اصلی را تغییر می‌دهد
    const QList<WireItem *> wires = m_wiresByComponent.values(component);
    for (WireItem *wire : wires) {
        removeItem(wire);
        delete wire;
    }
    m_wiresByComponent.remove(component);
}

WireItem *DesignScene::wireAt(const QPointF &scenePos) const
{
    for (WireItem *wire : m_allWires) {
        if (wire->containsScenePoint(scenePos))
            return wire;
    }
    return nullptr;
}

void DesignScene::deleteItems(const QList<QGraphicsItem *> &items)
{
    // ابتدا لیست‌ها را کامل تفکیک می‌کنیم (وقتی همه‌ی اشاره‌گرها هنوز
    // معتبرند) و بعد به ترتیب حذف می‌کنیم: سیم‌ها اول، بعد قطعات. این
    // ترتیب از حذف دوباره (وقتی هم قطعه و هم سیمِ متصل به آن هم‌زمان
    // انتخاب شده باشند) جلوگیری می‌کند، چون مخرب هر قطعه خودش سیم‌های
    // باقی‌مانده‌ی متصل به آن را (اگر جداگانه انتخاب نشده باشند) حذف
    // می‌کند و در نگاشت داخلی هرگز به سیمِ از قبل حذف‌شده اشاره نمی‌کند.
    QList<WireItem *> wires;
    QList<QGraphicsItem *> others;

    for (QGraphicsItem *item : items) {
        if (auto *wire = dynamic_cast<WireItem *>(item))
            wires.append(wire);
        else
            others.append(item); // شامل قطعات و هر آیتم دیگری
    }

    for (WireItem *wire : wires)
        delete wire;
    for (QGraphicsItem *item : others)
        delete item;
}

void DesignScene::clearAll()
{
    m_isClearing = true;
    QGraphicsScene::clear();
    m_allWires.clear();
    m_wiresByComponent.clear();
    m_isClearing = false;
}

} // namespace UI
