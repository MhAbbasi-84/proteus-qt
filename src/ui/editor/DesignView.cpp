#include "DesignView.h"
#include "DesignScene.h"
#include "PlaceholderComponentItem.h"
#include "WireItem.h"

#include <QPainter>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QContextMenuEvent>
#include <QScrollBar>
#include <QColor>
#include <QLineF>

namespace UI {

DesignView::DesignView(DesignScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent)
    , m_designScene(scene)
{
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);

    setDragMode(QGraphicsView::RubberBandDrag);
    // توجه: پیش‌فرض عمداً AnchorViewCenter است، نه AnchorUnderMouse. اگر
    // AnchorUnderMouse همیشه فعال می‌ماند، کلیک روی دکمه‌های زوم (که موس
    // روی نوار ابزار است، نه روی خودِ بوم) می‌توانست محتوا را بر اساس یک
    // موقعیت موس نامعتبر/بیرون از ویوپورت جابه‌جا کند و به‌نظر برسد که
    // دکمه‌ها «کار نمی‌کنند» (چون محتوا عملاً از دید خارج می‌شد). فقط حین
    // چرخش اسکرول موس (wheelEvent) که موس واقعاً روی بوم است، موقتاً به
    // AnchorUnderMouse سوییچ می‌کنیم تا زوم دقیقاً زیر نشانگر بماند.
    setTransformationAnchor(QGraphicsView::AnchorViewCenter);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);
    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);

    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    // توجه: عمداً backgroundBrush روی خود View تنظیم نمی‌شود، چون در آن
    // صورت QGraphicsView دیگر DesignScene::drawBackground() را صدا نمی‌زند
    // و کل رنگ خاکی/گرید نقطه‌ای/کادر آبی بوم رسم نخواهد شد.
}

double DesignView::zoomPercent() const
{
    return transform().m11() * 100.0;
}

void DesignView::setPlacementArmed(bool armed)
{
    m_placementArmed = armed;
    setCursor(armed ? Qt::CrossCursor : Qt::ArrowCursor);
    setDragMode(armed ? QGraphicsView::NoDrag : QGraphicsView::RubberBandDrag);

    if (armed)
        cancelWiring();
}

void DesignView::resetInteractionState()
{
    m_hoveredPinComponent = nullptr;
    m_hoveredPinIndex = -1;
    m_isWiring = false;
    m_wireStartComponent = nullptr;
    m_wireStartPinIndex = -1;
    m_previewWire = nullptr; // قبلاً توسط پاک‌سازی صحنه آزاد شده؛ فقط اشاره‌گر خالی می‌شود
    setDragMode(m_placementArmed ? QGraphicsView::NoDrag : QGraphicsView::RubberBandDrag);
    setCursor(m_placementArmed ? Qt::CrossCursor : Qt::ArrowCursor);
}

void DesignView::applyZoomFactor(double factor)
{
    const double current = transform().m11();
    const double next = current * factor;

    if (next < kMinZoom || next > kMaxZoom)
        return;

    scale(factor, factor);
    emit zoomPercentChanged(zoomPercent());
}

void DesignView::zoomIn()  { applyZoomFactor(kZoomStep); }
void DesignView::zoomOut() { applyZoomFactor(1.0 / kZoomStep); }

void DesignView::resetZoom()
{
    resetTransform();
    emit zoomPercentChanged(zoomPercent());
}

void DesignView::setZoomPercent(double percent)
{
    const double factor = qBound(kMinZoom, percent / 100.0, kMaxZoom);
    resetTransform();
    scale(factor, factor);
    emit zoomPercentChanged(zoomPercent());
}

void DesignView::panBy(int dx, int dy)
{
    horizontalScrollBar()->setValue(horizontalScrollBar()->value() + dx);
    verticalScrollBar()->setValue(verticalScrollBar()->value() + dy);
}

void DesignView::fitToRect(const QRectF &sceneRect)
{
    fitInView(sceneRect, Qt::KeepAspectRatio);
    emit zoomPercentChanged(zoomPercent());
}

void DesignView::wheelEvent(QWheelEvent *event)
{
    // اینجا موس واقعاً روی بوم است، پس موقتاً زوم را زیر نشانگر لنگر می‌کنیم
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    const double factor = (event->angleDelta().y() > 0) ? kZoomStep : (1.0 / kZoomStep);
    applyZoomFactor(factor);
    setTransformationAnchor(QGraphicsView::AnchorViewCenter);
    event->accept();
}

// ============================================================
//  سیم‌کشی: تشخیص پایه‌ی نزدیک، هاور و مدیریت حالت کشیدن سیم
// ============================================================

PlaceholderComponentItem *DesignView::findPinNear(const QPointF &scenePos, int *outPinIndex) const
{
    if (!m_designScene)
        return nullptr;

    PlaceholderComponentItem *best = nullptr;
    qreal bestDistance = kPinHitToleranceScene;
    int bestIndex = -1;

    const QList<QGraphicsItem *> allItems = m_designScene->items();
    for (QGraphicsItem *item : allItems) {
        auto *component = dynamic_cast<PlaceholderComponentItem *>(item);
        if (!component)
            continue;

        const QVector<QPointF> pins = component->scenePinPositions();
        for (int i = 0; i < pins.size(); ++i) {
            // وقتی در حال کشیدن سیم هستیم، همان پایه‌ی مبدا را نادیده بگیر
            // (اما پایه‌های دیگرِ همان قطعه مجازند)
            if (m_isWiring && component == m_wireStartComponent && i == m_wireStartPinIndex)
                continue;

            const qreal distance = QLineF(scenePos, pins.at(i)).length();
            if (distance < bestDistance) {
                bestDistance = distance;
                best = component;
                bestIndex = i;
            }
        }
    }

    if (outPinIndex)
        *outPinIndex = bestIndex;
    return best;
}

void DesignView::updatePinHover(const QPointF &scenePos)
{
    int pinIndex = -1;
    PlaceholderComponentItem *component = findPinNear(scenePos, &pinIndex);

    if (component == m_hoveredPinComponent && pinIndex == m_hoveredPinIndex)
        return;

    if (m_hoveredPinComponent)
        m_hoveredPinComponent->setHighlightedPin(-1);

    m_hoveredPinComponent = component;
    m_hoveredPinIndex = pinIndex;

    if (m_hoveredPinComponent)
        m_hoveredPinComponent->setHighlightedPin(pinIndex);

    setCursor(m_hoveredPinComponent ? Qt::CrossCursor : Qt::ArrowCursor);
}

void DesignView::clearPinHover()
{
    if (m_hoveredPinComponent) {
        m_hoveredPinComponent->setHighlightedPin(-1);
        m_hoveredPinComponent = nullptr;
        m_hoveredPinIndex = -1;
    }
}

void DesignView::startWireFrom(PlaceholderComponentItem *component, int pinIndex)
{
    if (!m_designScene)
        return;

    // پیش از افزودن سیم جدید به گراف، وضعیت فعلی برای Undo ذخیره شود
    emit itemInteractionCheckpointRequested();

    m_isWiring = true;
    m_wireStartComponent = component;
    m_wireStartPinIndex = pinIndex;

    m_previewWire = new WireItem();
    m_previewWire->setStartPin(component, pinIndex);
    m_previewWire->setEndFixedPoint(component->scenePinPositions().value(pinIndex));
    m_previewWire->setPreviewMode(true);
    m_designScene->addItem(m_previewWire);

    setDragMode(QGraphicsView::NoDrag);
}

void DesignView::updateWirePreview(const QPointF &scenePos)
{
    if (!m_previewWire)
        return;

    int pinIndex = -1;
    if (PlaceholderComponentItem *hovered = findPinNear(scenePos, &pinIndex)) {
        updatePinHover(scenePos);
        m_previewWire->setEndFixedPoint(hovered->scenePinPositions().value(pinIndex));
    } else {
        clearPinHover();
        const QPointF snapped = m_designScene ? m_designScene->snapToGrid(scenePos) : scenePos;
        m_previewWire->setEndFixedPoint(snapped);
    }
}

void DesignView::finishWireAt(const QPointF &scenePos)
{
    if (!m_previewWire || !m_designScene)
        return;

    int pinIndex = -1;
    if (PlaceholderComponentItem *targetComponent = findPinNear(scenePos, &pinIndex)) {
        WireItem *finishedWire = m_previewWire;
        m_previewWire = nullptr;
        m_isWiring = false;
        m_wireStartComponent = nullptr;
        m_wireStartPinIndex = -1;
        setDragMode(QGraphicsView::RubberBandDrag);
        clearPinHover();

        finishedWire->setEndPin(targetComponent, pinIndex);
        finishedWire->setPreviewMode(false);
        m_designScene->registerWire(finishedWire);
        emit wireCreated(finishedWire);
        return;
    }

    if (WireItem *targetWire = m_designScene->wireAt(scenePos)) {
        WireItem *finishedWire = m_previewWire;
        m_previewWire = nullptr;
        m_isWiring = false;
        m_wireStartComponent = nullptr;
        m_wireStartPinIndex = -1;
        setDragMode(QGraphicsView::RubberBandDrag);
        clearPinHover();

        finishedWire->setEndFixedPoint(scenePos, targetWire);
        finishedWire->setPreviewMode(false);
        m_designScene->registerWire(finishedWire);
        m_designScene->registerJunctionDependency(targetWire, finishedWire);
        emit wireCreated(finishedWire);
        return;
    }

    // کلیک روی فضای خالی: به‌جای لغو، اینجا یک نقطه‌ی خم ۹۰ درجه
    // (Waypoint) ثبت می‌شود و سیم‌کشی همچنان ادامه دارد؛ کاربر می‌تواند
    // چند بار پشت‌سرهم کلیک کند تا مسیر را دستی دور بزند، و در نهایت
    // با کلیک روی یک پایه یا سیم دیگر اتصال را تمام کند (یا Esc بزند)
    const QPointF snapped = m_designScene->snapToGrid(scenePos);
    m_previewWire->addWaypoint(snapped);
}

void DesignView::cancelWiring()
{
    if (m_previewWire) {
        if (m_designScene)
            m_designScene->removeItem(m_previewWire);
        delete m_previewWire;
        m_previewWire = nullptr;
    }

    m_isWiring = false;
    m_wireStartComponent = nullptr;
    m_wireStartPinIndex = -1;
    setDragMode(QGraphicsView::RubberBandDrag);
    clearPinHover();
}

// ============================================================
//  رویدادهای موس/صفحه‌کلید
// ============================================================

void DesignView::mousePressEvent(QMouseEvent *event)
{
    if (m_placementArmed && event->button() == Qt::LeftButton) {
        const QPointF scenePos = mapToScene(event->pos());
        emit placementRequested(m_designScene ? m_designScene->snapToGrid(scenePos) : scenePos);
        // عمداً غیرفعال نمی‌شود تا کاربر بتواند چند نمونه از همان قطعه را
        // پشت‌سرهم قرار دهد؛ لغو با Esc یا انتخاب ابزار Selector انجام می‌شود
        event->accept();
        return;
    }

    if (event->button() == Qt::LeftButton && !m_placementArmed) {
        const QPointF scenePos = mapToScene(event->pos());

        if (m_isWiring) {
            finishWireAt(scenePos);
            event->accept();
            return;
        }

        int pinIndex = -1;
        if (PlaceholderComponentItem *pinComponent = findPinNear(scenePos, &pinIndex)) {
            startWireFrom(pinComponent, pinIndex);
            event->accept();
            return;
        }
    }

    if (event->button() == Qt::MiddleButton) {
        m_isPanning = true;
        m_lastPanPos = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }

    // اگر روی یک قطعه کلیک شده (و نه پن/آرمینگ/سیم‌کشی که همه‌شان بالاتر
    // مدیریت و return شدند)، ممکن است Qt یک درگ جابجایی آغاز کند؛ پیش از
    // آن یک درخواست چک‌پوینت Undo می‌فرستیم (حتی اگر نهایتاً فقط کلیک
    // ساده بماند و جابجایی رخ ندهد، ضرری ندارد جز یک ورودی خنثی در تاریخچه)
    if (event->button() == Qt::LeftButton && dynamic_cast<PlaceholderComponentItem *>(itemAt(event->pos())))
        emit itemInteractionCheckpointRequested();

    QGraphicsView::mousePressEvent(event);
}

void DesignView::mouseMoveEvent(QMouseEvent *event)
{
    const QPointF scenePos = mapToScene(event->pos());

    if (m_isPanning) {
        const QPoint delta = event->pos() - m_lastPanPos;
        m_lastPanPos = event->pos();
        panBy(-delta.x(), -delta.y());
        event->accept();
    } else if (m_placementArmed) {
        QGraphicsView::mouseMoveEvent(event);
    } else if (m_isWiring) {
        updateWirePreview(scenePos);
        QGraphicsView::mouseMoveEvent(event);
    } else {
        updatePinHover(scenePos);
        QGraphicsView::mouseMoveEvent(event);
    }

    emit mouseMovedOnScene(scenePos);
}

void DesignView::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton && m_isPanning) {
        m_isPanning = false;
        setCursor(m_placementArmed ? Qt::CrossCursor : Qt::ArrowCursor);
        event->accept();
        return;
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void DesignView::keyPressEvent(QKeyEvent *event)
{
    if (m_placementArmed && event->key() == Qt::Key_Escape) {
        setPlacementArmed(false);
        emit placementCancelled();
        event->accept();
        return;
    }

    if (m_isWiring && event->key() == Qt::Key_Escape) {
        if (m_previewWire && m_previewWire->waypointCount() > 0)
            m_previewWire->removeLastWaypoint();
        else
            cancelWiring();
        event->accept();
        return;
    }

    if (event->key() == Qt::Key_Delete && m_designScene) {
        const QList<QGraphicsItem *> selected = m_designScene->selectedItems();
        if (!selected.isEmpty()) {
            emit itemInteractionCheckpointRequested();
            m_designScene->deleteItems(selected); // ترتیب امن: سیم‌ها قبل از قطعات
            event->accept();
            return;
        }
    }

    QGraphicsView::keyPressEvent(event);
}

void DesignView::mouseDoubleClickEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        if (auto *component = dynamic_cast<PlaceholderComponentItem *>(itemAt(event->pos()))) {
            emit componentDoubleClicked(component);
            event->accept();
            return;
        }
    }
    QGraphicsView::mouseDoubleClickEvent(event);
}

void DesignView::contextMenuEvent(QContextMenuEvent *event)
{
    if (m_isWiring) {
        // راست‌کلیک حین سیم‌کشی یعنی انصراف، نه نمایش منوی زمینه
        cancelWiring();
        event->accept();
        return;
    }

    QGraphicsItem *clickedItem = itemAt(event->pos());
    if (!clickedItem) {
        QGraphicsView::contextMenuEvent(event);
        return;
    }

    // اگر آیتم زیر نشانگر از قبل انتخاب نشده، فقط همان انتخاب می‌شود
    // (مطابق رفتار متداول ویرایشگرهای گرافیکی)
    if (!clickedItem->isSelected()) {
        if (m_designScene)
            m_designScene->clearSelection();
        clickedItem->setSelected(true);
    }

    emit contextMenuRequested(event->globalPos());
}

} // namespace UI
