#include "JunctionDotItem.h"

#include <QPainter>
#include <QColor>

namespace UI {

JunctionDotItem::JunctionDotItem(const QPointF &scenePos, QGraphicsItem *parent)
    : QGraphicsItem(parent)
{
    // چون همیشه فرزند یک WireItem با pos()==(0,0) و بدون تبدیل است،
    // مکان محلی همان مکان صحنه خواهد بود
    setPos(scenePos);
    setZValue(6);
}

QRectF JunctionDotItem::boundingRect() const
{
    return QRectF(-kRadius - 1, -kRadius - 1, (kRadius + 1) * 2, (kRadius + 1) * 2);
}

void JunctionDotItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(0x1e, 0x6b, 0x1e));
    painter->drawEllipse(QPointF(0, 0), kRadius, kRadius);
}

} // namespace UI
