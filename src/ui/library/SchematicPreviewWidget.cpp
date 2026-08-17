#include "SchematicPreviewWidget.h"
#include "ComponentSymbolPainter.h"

#include <QPainter>
#include <QPen>
#include <QLinearGradient>
#include <QFont>
#include <QFontMetrics>

namespace UI {

SchematicPreviewWidget::SchematicPreviewWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumHeight(170);
}

QSize SchematicPreviewWidget::sizeHint() const
{
    return QSize(220, 170);
}

void SchematicPreviewWidget::showComponent(const Core::ComponentDefinition &definition)
{
    m_currentDefinition = definition;
    m_hasComponent = true;
    update();
}

void SchematicPreviewWidget::clearPreview()
{
    m_hasComponent = false;
    update();
}

void SchematicPreviewWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    const QRectF full = rect().adjusted(1, 1, -1, -1);
    const QColor accent = m_hasComponent
                               ? Core::ComponentCatalog::categoryColor(m_currentDefinition.category)
                               : QColor(190, 192, 196);

    QLinearGradient gradient(full.topLeft(), full.bottomLeft());
    gradient.setColorAt(0.0, QColor(255, 255, 255));
    gradient.setColorAt(1.0, accent.lighter(190));

    painter.setBrush(gradient);
    painter.setPen(QPen(accent, 1.4));
    painter.drawRoundedRect(full, 10, 10);

    if (!m_hasComponent) {
        painter.setPen(QColor(150, 150, 155));
        painter.drawText(full, Qt::AlignCenter, tr("Select a component\nto preview"));
        return;
    }

    const QRectF symbolRect = full.adjusted(16, 14, -16, -48);
    ComponentSymbolPainter::paint(&painter, m_currentDefinition.type, symbolRect, accent.darker(130));

    QFont nameFont = painter.font();
    nameFont.setBold(true);
    nameFont.setPointSize(nameFont.pointSize() + 1);
    painter.setFont(nameFont);
    painter.setPen(QColor(35, 35, 40));
    const QRectF nameRect(full.left() + 6, full.bottom() - 42, full.width() - 12, 18);
    painter.drawText(nameRect, Qt::AlignCenter, m_currentDefinition.name);

    const QString categoryText = Core::ComponentCatalog::categoryName(m_currentDefinition.category);
    QFont badgeFont = painter.font();
    badgeFont.setBold(false);
    badgeFont.setPointSize(qMax(7, badgeFont.pointSize() - 1));
    painter.setFont(badgeFont);

    const QFontMetrics metrics(badgeFont);
    const int badgeWidth = metrics.horizontalAdvance(categoryText) + 18;
    const QRectF badgeRect(full.center().x() - badgeWidth / 2.0, full.bottom() - 22, badgeWidth, 16);

    painter.setPen(Qt::NoPen);
    painter.setBrush(accent);
    painter.drawRoundedRect(badgeRect, 8, 8);

    painter.setPen(Qt::white);
    painter.drawText(badgeRect, Qt::AlignCenter, categoryText);
}

} // namespace UI
