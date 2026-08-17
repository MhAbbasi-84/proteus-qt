#include "ComponentSymbolPainter.h"

#include <QPainter>
#include <QPen>
#include <QPainterPath>
#include <QPolygonF>
#include <QPixmap>

using Core::ComponentType;

namespace UI {

void ComponentSymbolPainter::paint(QPainter *painter, ComponentType type,
                                    const QRectF &rect, const QColor &color, int inputCount)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    QPen pen(color, 2.0);
    pen.setCosmetic(true);
    pen.setCapStyle(Qt::RoundCap);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);

    const qreal cx = rect.center().x();
    const qreal cy = rect.center().y();
    const qreal w  = rect.width();
    const qreal h  = rect.height();

    switch (type) {
    case ComponentType::Resistor: {
        const qreal bodyW = w * 0.5, bodyH = h * 0.32;
        QRectF body(cx - bodyW / 2, cy - bodyH / 2, bodyW, bodyH);
        painter->drawLine(QPointF(rect.left(), cy), QPointF(body.left(), cy));
        painter->drawLine(QPointF(body.right(), cy), QPointF(rect.right(), cy));
        painter->drawRect(body);
        break;
    }
    case ComponentType::Capacitor: {
        const qreal gap = w * 0.10;
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - gap, cy));
        painter->drawLine(QPointF(cx + gap, cy), QPointF(rect.right(), cy));
        painter->drawLine(QPointF(cx - gap, cy - h * 0.3), QPointF(cx - gap, cy + h * 0.3));
        painter->drawLine(QPointF(cx + gap, cy - h * 0.3), QPointF(cx + gap, cy + h * 0.3));
        break;
    }
    case ComponentType::Inductor: {
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - w * 0.32, cy));
        painter->drawLine(QPointF(cx + w * 0.32, cy), QPointF(rect.right(), cy));
        const qreal loopW = w * 0.16;
        for (int i = 0; i < 4; ++i) {
            QRectF loopRect(cx - w * 0.32 + loopW * i, cy - h * 0.16, loopW, h * 0.32);
            painter->drawArc(loopRect, 0, 180 * 16);
        }
        break;
    }
    case ComponentType::Diode:
    case ComponentType::LED:
    case ComponentType::ZenerDiode: {
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - w * 0.15, cy));
        painter->drawLine(QPointF(cx + w * 0.15, cy), QPointF(rect.right(), cy));
        QPolygonF tri;
        tri << QPointF(cx - w * 0.15, cy - h * 0.25)
            << QPointF(cx - w * 0.15, cy + h * 0.25)
            << QPointF(cx + w * 0.15, cy);
        painter->drawPolygon(tri);
        painter->drawLine(QPointF(cx + w * 0.15, cy - h * 0.28), QPointF(cx + w * 0.15, cy + h * 0.28));
        if (type == ComponentType::ZenerDiode) {
            painter->drawLine(QPointF(cx + w * 0.15, cy - h * 0.28), QPointF(cx + w * 0.20, cy - h * 0.35));
            painter->drawLine(QPointF(cx + w * 0.15, cy + h * 0.28), QPointF(cx + w * 0.10, cy + h * 0.35));
        }
        if (type == ComponentType::LED) {
            painter->drawLine(QPointF(cx + w * 0.20, cy - h * 0.38), QPointF(cx + w * 0.32, cy - h * 0.55));
            painter->drawLine(QPointF(cx + w * 0.30, cy - h * 0.38), QPointF(cx + w * 0.42, cy - h * 0.55));
        }
        break;
    }
    case ComponentType::Transistor: {
        painter->drawEllipse(rect.center(), w * 0.32, w * 0.32);
        painter->drawLine(QPointF(cx - w * 0.08, cy - h * 0.18), QPointF(rect.left(), cy - h * 0.35));
        painter->drawLine(QPointF(cx - w * 0.08, cy + h * 0.18), QPointF(rect.left(), cy + h * 0.35));
        painter->drawLine(QPointF(cx - w * 0.08, cy - h * 0.18), QPointF(cx - w * 0.08, cy + h * 0.18));
        painter->drawLine(QPointF(cx + w * 0.05, cy), QPointF(rect.right(), cy));
        break;
    }
    case ComponentType::Battery:
    case ComponentType::DCSource: {
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - w * 0.08, cy));
        painter->drawLine(QPointF(cx + w * 0.08, cy), QPointF(rect.right(), cy));
        painter->drawLine(QPointF(cx - w * 0.08, cy - h * 0.30), QPointF(cx - w * 0.08, cy + h * 0.30));
        painter->drawLine(QPointF(cx + w * 0.08, cy - h * 0.15), QPointF(cx + w * 0.08, cy + h * 0.15));
        break;
    }
    case ComponentType::ACSource: {
        painter->drawEllipse(rect.center(), w * 0.3, w * 0.3);
        QPainterPath sine;
        sine.moveTo(cx - w * 0.15, cy);
        sine.cubicTo(cx - w * 0.08, cy - h * 0.22, cx - w * 0.02, cy + h * 0.22, cx + w * 0.05, cy);
        painter->drawPath(sine);
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - w * 0.3, cy));
        painter->drawLine(QPointF(cx + w * 0.3, cy), QPointF(rect.right(), cy));
        break;
    }
    case ComponentType::PulseGenerator: {
        painter->drawEllipse(rect.center(), w * 0.3, w * 0.3);
        QPainterPath square;
        square.moveTo(cx - w * 0.16, cy + h * 0.14);
        square.lineTo(cx - w * 0.16, cy - h * 0.14);
        square.lineTo(cx - w * 0.04, cy - h * 0.14);
        square.lineTo(cx - w * 0.04, cy + h * 0.14);
        square.lineTo(cx + w * 0.08, cy + h * 0.14);
        square.lineTo(cx + w * 0.08, cy - h * 0.14);
        painter->drawPath(square);
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - w * 0.3, cy));
        painter->drawLine(QPointF(cx + w * 0.3, cy), QPointF(rect.right(), cy));
        break;
    }
    case ComponentType::Ground: {
        painter->drawLine(QPointF(cx, rect.top()), QPointF(cx, cy));
        for (int i = 0; i < 3; ++i) {
            const qreal lineW = w * (0.5 - i * 0.15);
            const qreal y = cy + h * 0.14 * i;
            painter->drawLine(QPointF(cx - lineW / 2, y), QPointF(cx + lineW / 2, y));
        }
        break;
    }
    case ComponentType::Switch: {
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - w * 0.18, cy));
        painter->drawLine(QPointF(cx - w * 0.18, cy), QPointF(cx + w * 0.15, cy - h * 0.22));
        painter->drawLine(QPointF(cx + w * 0.18, cy), QPointF(rect.right(), cy));
        painter->setBrush(color);
        painter->drawEllipse(QPointF(cx - w * 0.18, cy), 2.2, 2.2);
        painter->drawEllipse(QPointF(cx + w * 0.18, cy), 2.2, 2.2);
        break;
    }
    case ComponentType::PushButton: {
        // پایه‌ها دقیقاً روی محور مرکزی (cy) می‌مانند تا با نشانگرهای پایه هم‌راستا باشند؛
        // یک ساقه‌ی عمودی به کلاهک فشاری بالای شکاف، نمادِ اتصال لحظه‌ای است
        painter->drawLine(QPointF(rect.left(), cy), QPointF(cx - w * 0.16, cy));
        painter->drawLine(QPointF(cx + w * 0.16, cy), QPointF(rect.right(), cy));
        painter->drawLine(QPointF(cx - w * 0.16, cy), QPointF(cx - w * 0.16, cy - h * 0.06));
        painter->drawLine(QPointF(cx + w * 0.16, cy), QPointF(cx + w * 0.16, cy - h * 0.06));
        painter->drawLine(QPointF(cx - w * 0.22, cy - h * 0.06), QPointF(cx + w * 0.22, cy - h * 0.06));
        painter->drawLine(QPointF(cx, cy - h * 0.06), QPointF(cx, cy - h * 0.30));
        painter->drawLine(QPointF(cx - w * 0.14, cy - h * 0.30), QPointF(cx + w * 0.14, cy - h * 0.30));
        painter->setBrush(color);
        painter->drawEllipse(QPointF(cx - w * 0.16, cy), 2.0, 2.0);
        painter->drawEllipse(QPointF(cx + w * 0.16, cy), 2.0, 2.0);
        break;
    }
    case ComponentType::SevenSegmentDisplay: {
        // توجه: مدل فعلی قطعات فقط دوپایه (چپ/راست) را پشتیبانی می‌کند؛
        // پایه‌های واقعاً مجزا برای هر سگمنت نیازمند گسترش معماری چندپایه
        // در بخش‌های بعدی است. این دو پایه صرفاً نمادین‌اند.
        const qreal segW = w * 0.30, segH = h * 0.28;
        QRectF body(cx - segW, cy - segH, segW * 2, segH * 2);
        painter->drawLine(QPointF(rect.left(), cy), QPointF(body.left(), cy));
        painter->drawLine(QPointF(body.right(), cy), QPointF(rect.right(), cy));
        painter->drawLine(QPointF(body.left(),  body.top()),    QPointF(body.right(), body.top()));    // بالا
        painter->drawLine(QPointF(body.left(),  body.center().y()), QPointF(body.right(), body.center().y())); // وسط
        painter->drawLine(QPointF(body.left(),  body.bottom()), QPointF(body.right(), body.bottom())); // پایین
        painter->drawLine(QPointF(body.left(),  body.top()),    QPointF(body.left(),  body.center().y())); // بالا-چپ
        painter->drawLine(QPointF(body.left(),  body.center().y()), QPointF(body.left(), body.bottom()));  // پایین-چپ
        painter->drawLine(QPointF(body.right(), body.top()),    QPointF(body.right(), body.center().y())); // بالا-راست
        painter->drawLine(QPointF(body.right(), body.center().y()), QPointF(body.right(), body.bottom())); // پایین-راست
        painter->setBrush(color);
        painter->drawEllipse(QPointF(body.right() + 3, body.bottom()), 1.6, 1.6); // نقطه‌ی اعشار
        break;
    }
    case ComponentType::ANDGate:
    case ComponentType::ORGate:
    case ComponentType::NOTGate:
    case ComponentType::NANDGate:
    case ComponentType::XORGate:
    case ComponentType::DFlipFlop: {
        QRectF body(cx - w * 0.25, cy - h * 0.3, w * 0.5, h * 0.6);
        const bool roundedLikeAnd = (type == ComponentType::ANDGate || type == ComponentType::NANDGate);
        painter->drawRoundedRect(body, roundedLikeAnd ? 12 : 3, 6);

        // XOR: یک خط منحنی اضافه جلوی ورودی‌ها (تمایز از OR)
        if (type == ComponentType::XORGate) {
            QPainterPath extraCurve;
            extraCurve.moveTo(body.left() - 4, body.top());
            extraCurve.quadTo(body.left() + 2, cy, body.left() - 4, body.bottom());
            painter->drawPath(extraCurve);
        }

        // خطوط ورودی: NOT همیشه یک ورودی وسط دارد، DFlipFlop دو ورودی
        // ثابت (D بالا، CLK پایین)، بقیه‌ی گیت‌ها بر اساس inputCount واقعی
        // (باید دقیقاً با PlaceholderComponentItem::localPinPoints هماهنگ بماند)
        if (type == ComponentType::NOTGate) {
            painter->drawLine(QPointF(rect.left(), cy), QPointF(body.left(), cy));
        } else if (type == ComponentType::DFlipFlop) {
            painter->drawLine(QPointF(rect.left(), cy - h * 0.2), QPointF(body.left(), cy - h * 0.2));
            painter->drawLine(QPointF(rect.left(), cy + h * 0.2), QPointF(body.left(), cy + h * 0.2));
        } else {
            const int n = qMax(1, inputCount);
            if (n == 1) {
                painter->drawLine(QPointF(rect.left(), cy), QPointF(body.left(), cy));
            } else {
                const qreal startY  = cy - h * 0.3;
                const qreal spacing = (h * 0.6) / (n - 1);
                for (int i = 0; i < n; ++i) {
                    const qreal y = startY + spacing * i;
                    painter->drawLine(QPointF(rect.left(), y), QPointF(body.left(), y));
                }
            }
        }

        // NAND/NOT: حباب کوچک روی خروجی، نشانه‌ی نگاتیو منطقی
        const bool hasOutputBubble = (type == ComponentType::NOTGate || type == ComponentType::NANDGate);
        const qreal outputStart = hasOutputBubble ? body.right() + 6 : body.right();
        if (hasOutputBubble)
            painter->drawEllipse(QPointF(body.right() + 3, cy), 3, 3);
        painter->drawLine(QPointF(outputStart, cy), QPointF(rect.right(), cy));
        break;
    }
    case ComponentType::Transformer: {
        painter->drawLine(QPointF(cx - w * 0.05, cy - h * 0.32), QPointF(cx - w * 0.05, cy + h * 0.32));
        painter->drawLine(QPointF(cx + w * 0.05, cy - h * 0.32), QPointF(cx + w * 0.05, cy + h * 0.32));
        for (int side = -1; side <= 1; side += 2) {
            for (int i = 0; i < 3; ++i) {
                QRectF loopRect(cx + side * w * 0.05 - (side > 0 ? 0 : w * 0.14),
                                 cy - h * 0.32 + h * 0.22 * i, w * 0.14, h * 0.24);
                painter->drawArc(loopRect, side > 0 ? 270 * 16 : 90 * 16, 180 * 16);
            }
            painter->drawLine(QPointF(cx + side * w * 0.05, cy - h * 0.32),
                               QPointF(rect.center().x() + side * w * 0.4, cy - h * 0.32));
            painter->drawLine(QPointF(cx + side * w * 0.05, cy + h * 0.32),
                               QPointF(rect.center().x() + side * w * 0.4, cy + h * 0.32));
        }
        break;
    }
    case ComponentType::Connector:
    default: {
        QRectF body(cx - w * 0.28, cy - h * 0.22, w * 0.56, h * 0.44);
        painter->drawRoundedRect(body, 3, 3);
        for (int i = -1; i <= 1; ++i)
            painter->drawLine(QPointF(cx + i * w * 0.16, body.top()), QPointF(cx + i * w * 0.16, body.top() - h * 0.15));
        break;
    }
    }

    painter->restore();
}

QIcon ComponentSymbolPainter::categoryDotIcon(const QColor &color, int diameter)
{
    QPixmap pixmap(diameter, diameter);
    pixmap.fill(Qt::transparent);

    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.setBrush(color);
    p.setPen(Qt::NoPen);
    p.drawEllipse(1, 1, diameter - 2, diameter - 2);

    return QIcon(pixmap);
}

} // namespace UI
