#include "ComponentLibraryPanel.h"
#include "SchematicPreviewWidget.h"
#include "ComponentSymbolPainter.h"
#include "OverviewPanel.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QTreeWidget>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QButtonGroup>
#include <QFont>
#include <QFrame>
#include <algorithm>

namespace UI {

ComponentLibraryPanel::ComponentLibraryPanel(QGraphicsScene *canvasScene, QWidget *parent)
    : QWidget(parent)
{
    m_overviewPanel = new OverviewPanel(canvasScene, this);
    setupUi();
    populateTree();
}

void ComponentLibraryPanel::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(6);

    layout->addWidget(m_overviewPanel, 1);

    auto *separator = new QFrame(this);
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet("color: #c9c6ba;");
    layout->addWidget(separator);

    // --- ردیف عنوان DEVICES + دکمه‌های حالت P/L ---
    auto *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(4);

    m_pickModeButton = new QToolButton(this);
    m_pickModeButton->setObjectName("modeButton");
    m_pickModeButton->setText(QStringLiteral("P"));
    m_pickModeButton->setToolTip(tr("Pick Devices (grouped by category)"));
    m_pickModeButton->setCheckable(true);
    m_pickModeButton->setChecked(true);

    m_libraryModeButton = new QToolButton(this);
    m_libraryModeButton->setObjectName("modeButton");
    m_libraryModeButton->setText(QStringLiteral("L"));
    m_libraryModeButton->setToolTip(tr("Library (flat alphabetical list)"));
    m_libraryModeButton->setCheckable(true);

    auto *modeGroup = new QButtonGroup(this);
    modeGroup->setExclusive(true);
    modeGroup->addButton(m_pickModeButton);
    modeGroup->addButton(m_libraryModeButton);

    headerLayout->addWidget(m_pickModeButton);
    headerLayout->addWidget(m_libraryModeButton);

    auto *title = new QLabel(tr("DEVICES"), this);
    QFont titleFont = title->font();
    titleFont.setBold(true);
    titleFont.setPointSize(titleFont.pointSize() + 1);
    title->setFont(titleFont);
    headerLayout->addWidget(title);
    headerLayout->addStretch();

    layout->addLayout(headerLayout);

    connect(m_pickModeButton, &QToolButton::toggled, this, &ComponentLibraryPanel::onModeButtonToggled);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("Search by name or category..."));
    m_searchEdit->setClearButtonEnabled(true);
    layout->addWidget(m_searchEdit);

    m_treeWidget = new QTreeWidget(this);
    m_treeWidget->setHeaderHidden(true);
    m_treeWidget->setAnimated(true);
    m_treeWidget->setIndentation(14);
    layout->addWidget(m_treeWidget, 1);

    m_noResultsLabel = new QLabel(tr("No components found."), this);
    m_noResultsLabel->setAlignment(Qt::AlignCenter);
    m_noResultsLabel->setStyleSheet("color: #9a9684; padding: 24px;");
    m_noResultsLabel->setVisible(false);
    layout->addWidget(m_noResultsLabel, 1);

    m_previewWidget = new SchematicPreviewWidget(this);
    layout->addWidget(m_previewWidget);

    m_addButton = new QPushButton(tr("+ Add to Active List"), this);
    m_addButton->setEnabled(false);
    m_addButton->setObjectName("primaryButton");
    layout->addWidget(m_addButton);

    connect(m_searchEdit, &QLineEdit::textChanged, this, &ComponentLibraryPanel::onSearchTextChanged);
    connect(m_treeWidget, &QTreeWidget::currentItemChanged, this, &ComponentLibraryPanel::onCurrentItemChanged);
    connect(m_treeWidget, &QTreeWidget::itemDoubleClicked, this, &ComponentLibraryPanel::onItemDoubleClicked);
    connect(m_addButton, &QPushButton::clicked, this, &ComponentLibraryPanel::onAddButtonClicked);
}

void ComponentLibraryPanel::populateTree()
{
    m_treeWidget->clear();
    m_categoryItems.clear();

    if (m_pickMode) {
        // حالت P: دسته‌بندی‌شده (Tree View)، مثل Pick Devices در Proteus
        for (Core::ComponentCategory category : Core::ComponentCatalog::allCategories()) {
            auto *categoryItem = new QTreeWidgetItem(m_treeWidget);
            categoryItem->setText(0, Core::ComponentCatalog::categoryName(category));
            categoryItem->setIcon(0, ComponentSymbolPainter::categoryDotIcon(
                                          Core::ComponentCatalog::categoryColor(category)));
            QFont font = categoryItem->font(0);
            font.setBold(true);
            categoryItem->setFont(0, font);
            categoryItem->setFlags(categoryItem->flags() & ~Qt::ItemIsSelectable);
            m_categoryItems.insert(category, categoryItem);
        }

        for (const Core::ComponentDefinition &def : Core::ComponentCatalog::allComponents()) {
            auto *item = new QTreeWidgetItem(m_categoryItems.value(def.category));
            item->setText(0, def.name);
            item->setData(0, Qt::UserRole, def.id);
        }

        m_treeWidget->expandAll();
    } else {
        // حالت L: فهرست تخت و الفبایی، مثل کتابخانه‌ی خام قطعات
        QVector<Core::ComponentDefinition> all = Core::ComponentCatalog::allComponents();
        std::sort(all.begin(), all.end(),
                  [](const Core::ComponentDefinition &a, const Core::ComponentDefinition &b) {
                      return a.name < b.name;
                  });

        for (const Core::ComponentDefinition &def : all) {
            auto *item = new QTreeWidgetItem(m_treeWidget);
            item->setText(0, def.name);
            item->setData(0, Qt::UserRole, def.id);
            item->setIcon(0, ComponentSymbolPainter::categoryDotIcon(
                                  Core::ComponentCatalog::categoryColor(def.category)));
        }
    }
}

bool ComponentLibraryPanel::tryGetDefinitionFromItem(QTreeWidgetItem *item, Core::ComponentDefinition *outDefinition) const
{
    if (!item)
        return false;

    const QString id = item->data(0, Qt::UserRole).toString();
    if (id.isEmpty())
        return false; // این یک آیتم دسته‌بندی است، نه قطعه

    bool found = false;
    const Core::ComponentDefinition def = Core::ComponentCatalog::findById(id, &found);
    if (found && outDefinition)
        *outDefinition = def;
    return found;
}

void ComponentLibraryPanel::onModeButtonToggled(bool pickModeChecked)
{
    m_pickMode = pickModeChecked;
    populateTree();
    onSearchTextChanged(m_searchEdit->text());
}

void ComponentLibraryPanel::onSearchTextChanged(const QString &text)
{
    const QString needle = text.trimmed();
    int totalVisible = 0;

    for (int i = 0; i < m_treeWidget->topLevelItemCount(); ++i) {
        QTreeWidgetItem *topItem = m_treeWidget->topLevelItem(i);

        if (topItem->childCount() > 0) {
            // آیتم دسته‌بندی: جستجو هم روی نام دسته و هم فرزندانش
            const bool categoryNameMatches =
                needle.isEmpty() || topItem->text(0).contains(needle, Qt::CaseInsensitive);

            int visibleChildren = 0;
            for (int j = 0; j < topItem->childCount(); ++j) {
                QTreeWidgetItem *child = topItem->child(j);
                const bool childMatches = needle.isEmpty()
                        || categoryNameMatches
                        || child->text(0).contains(needle, Qt::CaseInsensitive);
                child->setHidden(!childMatches);
                if (childMatches)
                    ++visibleChildren;
            }
            topItem->setHidden(visibleChildren == 0);
            totalVisible += visibleChildren;
        } else {
            // آیتم تخت (حالت L): فقط روی نام خودش
            const bool matches = needle.isEmpty() || topItem->text(0).contains(needle, Qt::CaseInsensitive);
            topItem->setHidden(!matches);
            if (matches)
                ++totalVisible;
        }
    }

    m_treeWidget->setVisible(totalVisible > 0);
    m_noResultsLabel->setVisible(totalVisible == 0);
}

void ComponentLibraryPanel::onCurrentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *)
{
    Core::ComponentDefinition def;
    if (tryGetDefinitionFromItem(current, &def)) {
        m_previewWidget->showComponent(def);
        m_addButton->setEnabled(true);
    } else {
        m_previewWidget->clearPreview();
        m_addButton->setEnabled(false);
    }
}

void ComponentLibraryPanel::onItemDoubleClicked(QTreeWidgetItem *item, int)
{
    Core::ComponentDefinition def;
    if (tryGetDefinitionFromItem(item, &def))
        emit addToActiveListRequested(def);
}

void ComponentLibraryPanel::onAddButtonClicked()
{
    Core::ComponentDefinition def;
    if (tryGetDefinitionFromItem(m_treeWidget->currentItem(), &def))
        emit addToActiveListRequested(def);
}

} // namespace UI
