#pragma once

#include <QGraphicsView>

class QContextMenuEvent;

namespace UI {

class DesignScene;
class PlaceholderComponentItem;
class WireItem;

// نمای گرافیکی بوم طراحی. مسئول:
//  - زوم با اسکرول موس
//  - جابجایی (Pan) با دکمه‌ی وسط موس یا فراخوانی برنامه‌ای (دکمه‌های جهت‌دار)
//  - ارسال مختصات لحظه‌ای نشانگر موس روی صحنه
//  - حالت «آماده‌سازی قرارگیری قطعه» (Placement Armed): وقتی فعال باشد،
//    اولین کلیک چپ روی بوم به‌جای انتخاب معمولی، مکان قرارگیری قطعه
//    را اعلام می‌کند (سیگنال placementRequested) و سپس خودکار غیرفعال می‌شود.
//  - سیستم سیم‌کشی: هاور روی پایه‌ی هر قطعه هایلایتش می‌کند؛ کلیک روی
//    یک پایه شروع کشیدن سیم است (بدون نیاز به «ابزار» جداگانه، دقیقاً
//    مثل محیط‌های واقعی شماتیک)، و کلیک بعدی یا روی پایه‌ی دیگری تمام
//    می‌شود (اتصال کامل) یا روی یک سیم موجود (ایجاد گره اتصال/Junction)
//    یا در فضای خالی (لغو سیم‌کشی).
class DesignView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit DesignView(DesignScene *scene, QWidget *parent = nullptr);

    double zoomPercent() const;

    void setPlacementArmed(bool armed);
    bool isPlacementArmed() const { return m_placementArmed; }

    // باید بلافاصله بعد از هر عملیاتی که کل صحنه را پاک/بازسازی می‌کند
    // (Undo/Redo، بارگذاری پروژه) فراخوانی شود؛ چون در آن لحظه هر آیتمی
    // که این ویو در حال هاور/سیم‌کشی رویش بوده از بین رفته است. توجه:
    // m_previewWire (اگر وجود داشت) قبلاً توسط پاک‌سازی صحنه آزاد شده،
    // پس اینجا فقط اشاره‌گرها خالی می‌شوند، دوباره delete نمی‌شوند.
    void resetInteractionState();

public slots:
    void zoomIn();
    void zoomOut();
    void resetZoom();

    // تنظیم مستقیم و دقیق درصد زوم (مثلاً برای زوم اولیه‌ی ۷۰٪ هنگام باز
    // شدن پروژه)؛ برخلاف zoomIn/zoomOut که پلکانی و نسبت به مقدار فعلی عمل
    // می‌کنند، این متد صرف‌نظر از زوم فعلی، دقیقاً به مقدار خواسته‌شده می‌رود
    void setZoomPercent(double percent);

    void panBy(int dx, int dy);
    void fitToRect(const QRectF &sceneRect);

signals:
    void mouseMovedOnScene(const QPointF &scenePos);
    void zoomPercentChanged(double percent);
    void placementRequested(const QPointF &scenePos);
    void placementCancelled();
    void contextMenuRequested(const QPoint &globalPos);
    void componentDoubleClicked(PlaceholderComponentItem *item);
    void wireCreated(WireItem *wire);

    // درست پیش از اینکه یک درگ احتمالی روی قطعه‌ی زیر نشانگر آغاز شود
    // (چه واقعاً جابجا شود چه فقط انتخاب/کلیک ساده باشد) ساطع می‌شود؛
    // شنونده (MainEditorWindow) می‌تواند یک Snapshot برای Undo بگیرد.
    // بی‌ضرر است اگر جابجایی واقعی رخ ندهد (فقط یک ورودی خنثی اضافه می‌شود).
    void itemInteractionCheckpointRequested();

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;

private:
    void applyZoomFactor(double factor);

    // --- سیم‌کشی ---
    PlaceholderComponentItem *findPinNear(const QPointF &scenePos, int *outPinIndex) const;
    void updatePinHover(const QPointF &scenePos);
    void clearPinHover();
    void startWireFrom(PlaceholderComponentItem *component, int pinIndex);
    void updateWirePreview(const QPointF &scenePos);
    void finishWireAt(const QPointF &scenePos);
    void cancelWiring();

    DesignScene *m_designScene = nullptr;

    bool   m_isPanning = false;
    QPoint m_lastPanPos;

    bool m_placementArmed = false;

    PlaceholderComponentItem *m_hoveredPinComponent = nullptr;
    int m_hoveredPinIndex = -1;

    bool m_isWiring = false;
    PlaceholderComponentItem *m_wireStartComponent = nullptr;
    int m_wireStartPinIndex = -1;
    WireItem *m_previewWire = nullptr;

    static constexpr qreal kPinHitToleranceScene = 10.0;

    static constexpr double kMinZoom  = 0.10; // 10%
    static constexpr double kMaxZoom  = 8.00; // 800%
    static constexpr double kZoomStep = 1.15;
};

} // namespace UI
