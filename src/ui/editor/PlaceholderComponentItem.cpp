#include "PlaceholderComponentItem.h"
#include "DesignScene.h"

#include "ui/library/ComponentSymbolPainter.h"

#include <QPainter>
#include <QPen>
#include <QFont>
#include <QTransform>
#include <QStyleOptionGraphicsItem>
#include <QHash>
#include <cmath>

using Core::ComponentType;

namespace {

// پیشوند برچسب (Designator) استاندارد برای هر نوع قطعه، مطابق قراردادهای
// رایج شماتیک (R برای مقاومت، C برای خازن، Q برای ترانزیستور و ...)
QString designatorPrefixFor(ComponentType type)
{
    switch (type) {
    case ComponentType::Resistor:   return QStringLiteral("R");
    case ComponentType::Capacitor:  return QStringLiteral("C");
    case ComponentType::Inductor:   return QStringLiteral("L");
    case ComponentType::Diode:      return QStringLiteral("D");
    case ComponentType::LED:        return QStringLiteral("LED");
    case ComponentType::ZenerDiode: return QStringLiteral("DZ");
    case ComponentType::Transistor: return QStringLiteral("Q");
    case ComponentType::Battery:
    case ComponentType::DCSource:
    case ComponentType::ACSource:   return QStringLiteral("V");
    case ComponentType::PulseGenerator: return QStringLiteral("CLK");
    case ComponentType::Ground:     return QStringLiteral("GND");
    case ComponentType::Switch:     return QStringLiteral("SW");
    case ComponentType::PushButton: return QStringLiteral("PB");
    case ComponentType::SevenSegmentDisplay: return QStringLiteral("DS");
    case ComponentType::ANDGate:
    case ComponentType::ORGate:
    case ComponentType::NOTGate:
    case ComponentType::XORGate:
    case ComponentType::NANDGate:
    case ComponentType::DFlipFlop:  return QStringLiteral("U");
    case ComponentType::Transformer: return QStringLiteral("TR");
    case ComponentType::Connector:  return QStringLiteral("J");
    }
    return QStringLiteral("X");
}

// مقدار فنی پیش‌فرض قطعه (در صورت وجود) که در پنجره‌ی ویژگی‌ها قابل ویرایش است
QString defaultValueFor(ComponentType type)
{
    switch (type) {
    case ComponentType::Resistor:    return QStringLiteral("220R");
    case ComponentType::Capacitor:   return QStringLiteral("100nF");
    case ComponentType::Inductor:    return QStringLiteral("10mH");
    case ComponentType::Diode:       return QStringLiteral("1N4148");
    case ComponentType::LED:         return QStringLiteral("Red");
    case ComponentType::ZenerDiode:  return QStringLiteral("5V1");
    case ComponentType::Transistor:  return QStringLiteral("2N2222");
    case ComponentType::Battery:
    case ComponentType::DCSource:    return QStringLiteral("5V");
    case ComponentType::ACSource:    return QStringLiteral("220V 50Hz");
    case ComponentType::PulseGenerator: return QStringLiteral("1kHz");
    case ComponentType::Switch:      return QStringLiteral("Open");
    case ComponentType::Transformer: return QStringLiteral("1:1");
    default:                        return QString(); // GND، دکمه فشاری، سون‌سگمنت، گیت‌ها، کانکتور: بدون مقدار
    }
}

// شمارنده‌ی سراسری برای تولید برچسب یکتا (R1، R2، C1، ...) در طول اجرای برنامه
QHash<QString, int> &designatorCounters()
{
    static QHash<QString, int> counters;
    return counters;
}

QString nextDesignator(const QString &prefix)
{
    const int next = ++designatorCounters()[prefix];
    return prefix + QString::number(next);
}

// نگاشت نوع قطعه به نوع گیت منطقی معادل آن (فقط برای گیت‌های واقعی)
bool tryGateKindFor(ComponentType type, Core::LogicGateKind *outKind)
{
    switch (type) {
    case ComponentType::ANDGate:  *outKind = Core::LogicGateKind::AND;  return true;
    case ComponentType::ORGate:   *outKind = Core::LogicGateKind::OR;   return true;
    case ComponentType::NOTGate:  *outKind = Core::LogicGateKind::NOT;  return true;
    case ComponentType::XORGate:  *outKind = Core::LogicGateKind::XOR;  return true;
    case ComponentType::NANDGate: *outKind = Core::LogicGateKind::NAND; return true;
    default: return false;
    }
}

} // namespace

namespace UI {

PlaceholderComponentItem::PlaceholderComponentItem(const Core::ComponentDefinition &definition,
                                                     QGraphicsItem *parent)
    : QGraphicsItem(parent)
    , m_definition(definition)
    , m_accentColor(Core::ComponentCatalog::categoryColor(definition.category))
    , m_symbolRect(-40, -22, 80, 44)
    , m_fullRect(-46, -24, 92, 76)
    , m_designator(nextDesignator(designatorPrefixFor(definition.type)))
    , m_value(defaultValueFor(definition.type))
    , m_hasValueField(!defaultValueFor(definition.type).isEmpty())
{
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    setZValue(10);

    Core::LogicGateKind gateKind;
    if (tryGateKindFor(definition.type, &gateKind))
        m_gateModel = new Core::LogicGateModel(gateKind);
    else if (definition.type == ComponentType::DFlipFlop)
        m_flipFlopModel = new Core::DFlipFlopModel();
}

PlaceholderComponentItem::~PlaceholderComponentItem()
{
    // اگر کل صحنه در حال پاک‌سازی کامل است (clearAll)، نیازی به این
    // تمیزکاری متقابل نیست و انجامش هم‌زمان با حذف انبوه Qt ناامن است.
    if (auto *designScene = qobject_cast<DesignScene *>(scene())) {
        if (!designScene->isClearing())
            designScene->removeWiresConnectedTo(this);
    }

    delete m_gateModel;
    delete m_flipFlopModel;
}

QRectF PlaceholderComponentItem::boundingRect() const
{
    return m_fullRect.adjusted(-3, -3, 3, 3);
}

void PlaceholderComponentItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *)
{
    const bool selected = option->state & QStyle::State_Selected;

    painter->setRenderHint(QPainter::Antialiasing);

    // پس‌زمینه‌ی ملایم پشت نماد، برای خوانایی بهتر روی شبکه
    QPen bgPen(selected ? QColor(230, 126, 34) : m_accentColor.lighter(140));
    bgPen.setWidthF(selected ? 2.0 : 1.2);
    painter->setPen(bgPen);
    painter->setBrush(QColor(255, 255, 255, 235));
    painter->drawRoundedRect(m_symbolRect, 6, 6);

    ComponentSymbolPainter::paint(painter, m_definition.type, m_symbolRect,
                                   selected ? QColor(230, 126, 34) : m_accentColor,
                                   m_gateModel ? m_gateModel->inputCount() : 2);

    // نشانگرهای کوچک پایه‌ها؛ پایه‌ای که موس روی آن هاور کرده (برای
    // شروع/پایان سیم‌کشی) بزرگ‌تر و نارنجی‌رنگ رسم می‌شود
    const QVector<QPointF> pins = localPinPoints();
    for (int i = 0; i < pins.size(); ++i) {
        const bool highlighted = (i == m_highlightedPinIndex);
        painter->setPen(Qt::NoPen);
        painter->setBrush(highlighted ? QColor(255, 140, 0) : QColor(80, 80, 85));
        const qreal radius = highlighted ? 4.5 : 2.0;
        painter->drawEllipse(pins.at(i), radius, radius);
    }

    // خط اول: برچسب (Designator) به‌صورت پررنگ، مثل R1 / C3 / Q2
    painter->setPen(QColor(25, 25, 30));
    QFont designatorFont = painter->font();
    designatorFont.setBold(true);
    designatorFont.setPointSizeF(designatorFont.pointSizeF() * 0.9);
    painter->setFont(designatorFont);
    const QRectF designatorRect(m_fullRect.left(), m_symbolRect.bottom() + 2, m_fullRect.width(), 14);
    painter->drawText(designatorRect, Qt::AlignCenter, m_designator);

    // خط دوم: مقدار فنی (در صورت وجود)، مثل 220R یا 5V
    if (m_hasValueField && !m_value.isEmpty()) {
        painter->setPen(QColor(70, 70, 78));
        QFont valueFont = painter->font();
        valueFont.setBold(false);
        valueFont.setPointSizeF(valueFont.pointSizeF() * 0.9);
        painter->setFont(valueFont);
        const QRectF valueRect(m_fullRect.left(), designatorRect.bottom(), m_fullRect.width(), 14);
        painter->drawText(valueRect, Qt::AlignCenter, m_value);
    }
}

QVariant PlaceholderComponentItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionChange && scene()) {
        if (auto *designScene = qobject_cast<DesignScene *>(scene()))
            return designScene->snapToGrid(value.toPointF());
    }

    if (change == ItemPositionHasChanged && scene()) {
        // موقعیت واقعاً تغییر کرده (نه در حال محاسبه)؛ به سیم‌های متصل
        // اطلاع بده تا مسیرشان را دوباره محاسبه کنند (بخش سیم‌کشی)
        if (auto *designScene = qobject_cast<DesignScene *>(scene()))
            designScene->notifyComponentMoved(this);
    }

    return QGraphicsItem::itemChange(change, value);
}

void PlaceholderComponentItem::setDesignator(const QString &designator)
{
    m_designator = designator;
    update();
}

void PlaceholderComponentItem::setValue(const QString &value)
{
    m_value = value;
    update();
}

void PlaceholderComponentItem::rotateStep(bool clockwise)
{
    const qreal delta = clockwise ? 90.0 : -90.0;
    m_rotationDegrees = std::fmod(m_rotationDegrees + delta + 360.0, 360.0);
    updateTransform();
}

void PlaceholderComponentItem::toggleMirrorHorizontal()
{
    m_mirroredHorizontal = !m_mirroredHorizontal;
    updateTransform();
}

void PlaceholderComponentItem::toggleMirrorVertical()
{
    m_mirroredVertical = !m_mirroredVertical;
    updateTransform();
}

void PlaceholderComponentItem::setRotationDegrees(qreal degrees)
{
    m_rotationDegrees = std::fmod(degrees, 360.0);
    if (m_rotationDegrees < 0.0)
        m_rotationDegrees += 360.0;
    updateTransform();
}

void PlaceholderComponentItem::setMirrored(bool horizontal, bool vertical)
{
    m_mirroredHorizontal = horizontal;
    m_mirroredVertical = vertical;
    updateTransform();
}

void PlaceholderComponentItem::updateTransform()
{
    // چرخش و قرینه‌سازی هر دو در یک QTransform واحد ترکیب می‌شوند تا
    // Qt خودش مسئولیت محاسبه‌ی صحیح boundingRect/shape/مختصات پایه‌ها
    // (از طریق mapToScene) را بر عهده بگیرد؛ نیازی به مثلثات دستی نیست.
    QTransform transform;
    transform.rotate(m_rotationDegrees);
    transform.scale(m_mirroredHorizontal ? -1.0 : 1.0, m_mirroredVertical ? -1.0 : 1.0);
    setTransform(transform);

    // چرخش/قرینه از مسیر ItemPositionChange عبور نمی‌کند، پس جداگانه
    // به سیم‌های متصل اطلاع می‌دهیم تا مسیرشان به‌روزرسانی شود
    if (auto *designScene = qobject_cast<DesignScene *>(scene()))
        designScene->notifyComponentMoved(this);
}

void PlaceholderComponentItem::notifyPinsChanged()
{
    update();
    if (auto *designScene = qobject_cast<DesignScene *>(scene()))
        designScene->notifyComponentMoved(this);
}

void PlaceholderComponentItem::setHighlightedPin(int pinIndex)
{
    if (m_highlightedPinIndex == pinIndex)
        return;
    m_highlightedPinIndex = pinIndex;
    update();
}

QVector<QPointF> PlaceholderComponentItem::localPinPoints() const
{
    if (m_gateModel) {
        // گیت منطقی: پایه‌ی اندیس ۰ همیشه خروجی (لبه‌ی راست) است و
        // پایه‌های ۱..N ورودی‌ها (لبه‌ی چپ، از بالا به پایین)‌اند. خروجی
        // را عمداً اندیس ۰ (ثابت) گذاشته‌ایم تا با تغییر تعداد ورودی از
        // پنجره‌ی ویژگی‌ها، فقط پایه‌های انتهایی اضافه/حذف شوند و
        // سیم‌های موجود متصل به پایه‌های قبلی از هم نپاشند.
        const int inputCount = qMax(1, m_gateModel->inputCount());

        QVector<QPointF> pins;
        pins.reserve(inputCount + 1);
        pins.append(QPointF(m_symbolRect.right(), 0)); // اندیس ۰: خروجی

        if (inputCount == 1) {
            pins.append(QPointF(m_symbolRect.left(), 0));
        } else {
            const qreal startY  = -(m_symbolRect.height() * 0.3);
            const qreal spacing = (m_symbolRect.height() * 0.6) / (inputCount - 1);
            for (int i = 0; i < inputCount; ++i)
                pins.append(QPointF(m_symbolRect.left(), startY + spacing * i));
        }
        return pins;
    }

    if (m_flipFlopModel) {
        // فلیپ‌فلاپ D: اندیس ۰ خروجی Q (راست)، اندیس ۱ ورودی D (چپ-بالا)،
        // اندیس ۲ ورودی CLK (چپ-پایین)
        return {
            QPointF(m_symbolRect.right(), 0),
            QPointF(m_symbolRect.left(), -m_symbolRect.height() * 0.2),
            QPointF(m_symbolRect.left(),  m_symbolRect.height() * 0.2),
        };
    }

    // پیش‌فرض: قطعات دوپایه‌ی معمولی (مقاومت، خازن، دیود، منابع و ...)
    // یک پایه در لبه‌ی چپ و یکی در لبه‌ی راست نماد، روی محور افقی مرکز.
    return { QPointF(m_symbolRect.left(), 0), QPointF(m_symbolRect.right(), 0) };
}

QVector<QPointF> PlaceholderComponentItem::scenePinPositions() const
{
    QVector<QPointF> scenePins;
    scenePins.reserve(2);
    for (const QPointF &localPoint : localPinPoints())
        scenePins.append(mapToScene(localPoint));
    return scenePins;
}

void PlaceholderComponentItem::resetDesignatorCounters()
{
    designatorCounters().clear();
}

void PlaceholderComponentItem::ensureDesignatorCounterAtLeast(const QString &fullDesignator)
{
    int splitPos = fullDesignator.size();
    while (splitPos > 0 && fullDesignator.at(splitPos - 1).isDigit())
        --splitPos;

    const QString prefix = fullDesignator.left(splitPos);
    const QString numberPart = fullDesignator.mid(splitPos);
    if (numberPart.isEmpty())
        return;

    bool ok = false;
    const int number = numberPart.toInt(&ok);
    if (!ok)
        return;

    int &counter = designatorCounters()[prefix];
    if (number > counter)
        counter = number;
}

} // namespace UI
