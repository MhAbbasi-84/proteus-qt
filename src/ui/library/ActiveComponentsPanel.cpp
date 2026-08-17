#include "ActiveComponentsPanel.h"
#include "ComponentSymbolPainter.h"

#include <QVBoxLayout>
#include <QListWidget>
#include <QLabel>
#include <QMenu>
#include <QAction>
#include <QFont>

namespace UI {

ActiveComponentsPanel::ActiveComponentsPanel(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    refreshEmptyState();
}

void ActiveComponentsPanel::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(6);

    auto *title = new QLabel(tr("Active Components"), this);
    QFont titleFont = title->font();
    titleFont.setBold(true);
    titleFont.setPointSize(titleFont.pointSize() + 1);
    title->setFont(titleFont);
    layout->addWidget(title);

    m_listWidget = new QListWidget(this);
    m_listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    layout->addWidget(m_listWidget);

    m_emptyLabel = new QLabel(
        tr("Double-click a component in the library\nto add it here for quick access."), this);
    m_emptyLabel->setAlignment(Qt::AlignCenter);
    m_emptyLabel->setWordWrap(true);
    m_emptyLabel->setStyleSheet("color: #9aa0a6; padding: 16px;");
    layout->addWidget(m_emptyLabel);

    connect(m_listWidget, &QListWidget::itemClicked, this, &ActiveComponentsPanel::onItemClicked);
    connect(m_listWidget, &QListWidget::customContextMenuRequested,
            this, &ActiveComponentsPanel::showContextMenu);
}

void ActiveComponentsPanel::addComponent(const Core::ComponentDefinition &definition)
{
    for (int i = 0; i < m_listWidget->count(); ++i) {
        if (m_listWidget->item(i)->data(Qt::UserRole).toString() == definition.id) {
            m_listWidget->setCurrentRow(i);
            return; // قبلاً در لیست وجود دارد
        }
    }

    auto *item = new QListWidgetItem(
        ComponentSymbolPainter::categoryDotIcon(Core::ComponentCatalog::categoryColor(definition.category)),
        definition.name);
    item->setData(Qt::UserRole, definition.id);
    item->setToolTip(Core::ComponentCatalog::categoryName(definition.category));
    m_listWidget->addItem(item);

    refreshEmptyState();
}

QStringList ActiveComponentsPanel::componentIds() const
{
    QStringList ids;
    ids.reserve(m_listWidget->count());
    for (int i = 0; i < m_listWidget->count(); ++i)
        ids.append(m_listWidget->item(i)->data(Qt::UserRole).toString());
    return ids;
}

void ActiveComponentsPanel::setComponentIds(const QStringList &ids)
{
    m_listWidget->clear();
    for (const QString &id : ids) {
        bool found = false;
        const Core::ComponentDefinition def = Core::ComponentCatalog::findById(id, &found);
        if (found)
            addComponent(def);
    }
    refreshEmptyState();
}

void ActiveComponentsPanel::onItemClicked(QListWidgetItem *item)
{
    if (!item)
        return;

    const QString id = item->data(Qt::UserRole).toString();
    bool found = false;
    const Core::ComponentDefinition def = Core::ComponentCatalog::findById(id, &found);
    if (found)
        emit componentArmed(def);
}

void ActiveComponentsPanel::showContextMenu(const QPoint &pos)
{
    QListWidgetItem *item = m_listWidget->itemAt(pos);
    if (!item)
        return;

    QMenu menu(this);
    QAction *removeAction = menu.addAction(tr("Remove"));

    if (menu.exec(m_listWidget->viewport()->mapToGlobal(pos)) == removeAction) {
        delete m_listWidget->takeItem(m_listWidget->row(item));
        refreshEmptyState();
    }
}

void ActiveComponentsPanel::refreshEmptyState()
{
    const bool isEmpty = m_listWidget->count() == 0;
    m_emptyLabel->setVisible(isEmpty);
    m_listWidget->setVisible(!isEmpty);
}

} // namespace UI
