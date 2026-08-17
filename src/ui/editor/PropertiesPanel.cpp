#include "PropertiesPanel.h"
#include "DesignScene.h"
#include "PlaceholderComponentItem.h"

#include "core/ComponentCatalog.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QStackedWidget>
#include <QSignalBlocker>

namespace UI {

PropertiesPanel::PropertiesPanel(DesignScene *scene, QWidget *parent)
    : QWidget(parent)
    , m_scene(scene)
{
    setupUi();

    connect(m_scene, &QGraphicsScene::selectionChanged,
            this, &PropertiesPanel::onSelectionChanged);
}

void PropertiesPanel::setupUi()
{
    auto *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(6, 6, 6, 6);

    auto *title = new QLabel(tr("Properties"), this);
    title->setStyleSheet("font-weight: bold;");
    outerLayout->addWidget(title);

    m_stack = new QStackedWidget(this);
    outerLayout->addWidget(m_stack);
    outerLayout->addStretch();

    // صفحه‌ی حالت خالی (چیزی انتخاب نشده)
    auto *emptyLabel = new QLabel(tr("No component selected"), this);
    emptyLabel->setAlignment(Qt::AlignCenter);
    emptyLabel->setStyleSheet("color: gray;");
    m_stack->addWidget(emptyLabel);

    // صفحه‌ی نمایش/ویرایش ویژگی‌های آیتم انتخاب‌شده
    auto *formPage = new QWidget(this);
    auto *formLayout = new QFormLayout(formPage);

    m_nameLabel = new QLabel(this);
    m_nameLabel->setStyleSheet("font-weight: bold;");
    formLayout->addRow(tr("Name:"), m_nameLabel);

    m_categoryLabel = new QLabel(this);
    formLayout->addRow(tr("Category:"), m_categoryLabel);

    m_designatorLabel = new QLabel(this);
    m_designatorLabel->setStyleSheet("font-weight: bold; color: #2f6fd6;");
    formLayout->addRow(tr("Designator:"), m_designatorLabel);

    m_valueLabel = new QLabel(this);
    formLayout->addRow(tr("Value:"), m_valueLabel);

    m_xSpin = new QDoubleSpinBox(this);
    m_xSpin->setRange(-100000, 100000);
    m_xSpin->setSuffix(tr(" px"));
    formLayout->addRow(tr("Position X:"), m_xSpin);

    m_ySpin = new QDoubleSpinBox(this);
    m_ySpin->setRange(-100000, 100000);
    m_ySpin->setSuffix(tr(" px"));
    formLayout->addRow(tr("Position Y:"), m_ySpin);

    connect(m_xSpin, &QDoubleSpinBox::editingFinished, this, &PropertiesPanel::onPositionEdited);
    connect(m_ySpin, &QDoubleSpinBox::editingFinished, this, &PropertiesPanel::onPositionEdited);

    m_stack->addWidget(formPage);

    showEmptyState();
}

void PropertiesPanel::onSelectionChanged()
{
    const QList<QGraphicsItem *> selected = m_scene->selectedItems();

    if (selected.isEmpty()) {
        m_currentItem = nullptr;
        showEmptyState();
        return;
    }

    showItem(selected.first());
}

void PropertiesPanel::showItem(QGraphicsItem *item)
{
    m_currentItem = item;

    QString name = tr("Component");
    QString category = tr("-");
    QString designator = tr("-");
    QString value = tr("-");
    if (auto *placeholder = dynamic_cast<PlaceholderComponentItem *>(item)) {
        name = placeholder->label();
        category = Core::ComponentCatalog::categoryName(placeholder->definition().category);
        designator = placeholder->designator();
        if (placeholder->hasValueField() && !placeholder->value().isEmpty())
            value = placeholder->value();
    }

    m_nameLabel->setText(name);
    m_categoryLabel->setText(category);
    m_designatorLabel->setText(designator);
    m_valueLabel->setText(value);

    const QSignalBlocker blockX(m_xSpin);
    const QSignalBlocker blockY(m_ySpin);
    m_xSpin->setValue(item->pos().x());
    m_ySpin->setValue(item->pos().y());

    m_stack->setCurrentIndex(1);
}

void PropertiesPanel::refresh()
{
    if (m_currentItem)
        showItem(m_currentItem);
    else
        showEmptyState();
}

void PropertiesPanel::clearSelection()
{
    m_currentItem = nullptr;
    showEmptyState();
}

void PropertiesPanel::showEmptyState()
{
    m_stack->setCurrentIndex(0);
}

void PropertiesPanel::onPositionEdited()
{
    if (!m_currentItem)
        return;

    m_currentItem->setPos(m_xSpin->value(), m_ySpin->value());
}

} // namespace UI
