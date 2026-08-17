#pragma once

#include <QGraphicsItem>

namespace UI {

// نشانگر گرافیکی «گره اتصال» (Junction Dot): یک دایره‌ی توپر کوچک که
// نشان می‌دهد دو سیم دقیقاً در این نقطه از نظر الکتریکی به هم متصل‌اند
// (برخلاف تقاطع ساده‌ی دو سیم که هیچ اتصالی ندارد). همیشه به‌عنوان
// فرزند (child) همان WireItem‌ای ساخته می‌شود که این اتصال را ایجاد
// کرده، تا با حذف آن سیم، گره هم خودکار (توسط Qt) از بین برود.
class JunctionDotItem : public QGraphicsItem
{
public:
    explicit JunctionDotItem(const QPointF &scenePos, QGraphicsItem *parent = nullptr);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    static constexpr qreal kRadius = 3.5;
};

} // namespace UI
