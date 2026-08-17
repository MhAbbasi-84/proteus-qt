#pragma once

#include <QWidget>
#include <QHash>

#include "core/ComponentCatalog.h"

class QLineEdit;
class QTreeWidget;
class QTreeWidgetItem;
class QLabel;
class QPushButton;
class QToolButton;
class QGraphicsScene;

namespace UI {

class SchematicPreviewWidget;
class OverviewPanel;

// پنل کتابخانه‌ی قطعات، مطابق پنجره‌ی DEVICES در Proteus:
// کادر Overview کوچک بالای صفحه، دکمه‌های حالت P (Pick - دسته‌بندی‌شده)
// و L (Library - فهرست تخت الفبایی)، نوار جستجوی Real-time، درخت
// قطعات و کادر پیش‌نمایش شماتیک. با دابل‌کلیک یا دکمه‌ی «Add to
// Active List» قطعه به لیست قطعات فعال اضافه می‌شود.
class ComponentLibraryPanel : public QWidget
{
    Q_OBJECT
public:
    explicit ComponentLibraryPanel(QGraphicsScene *canvasScene, QWidget *parent = nullptr);

signals:
    void addToActiveListRequested(const Core::ComponentDefinition &definition);

private slots:
    void onSearchTextChanged(const QString &text);
    void onCurrentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous);
    void onItemDoubleClicked(QTreeWidgetItem *item, int column);
    void onAddButtonClicked();
    void onModeButtonToggled(bool pickModeChecked);

private:
    void setupUi();
    void populateTree();
    bool tryGetDefinitionFromItem(QTreeWidgetItem *item, Core::ComponentDefinition *outDefinition) const;

    OverviewPanel *m_overviewPanel = nullptr;

    QToolButton *m_pickModeButton    = nullptr; // P
    QToolButton *m_libraryModeButton = nullptr; // L
    bool m_pickMode = true;

    QLineEdit   *m_searchEdit    = nullptr;
    QTreeWidget *m_treeWidget    = nullptr;
    QLabel      *m_noResultsLabel = nullptr;
    SchematicPreviewWidget *m_previewWidget = nullptr;
    QPushButton *m_addButton     = nullptr;

    QHash<Core::ComponentCategory, QTreeWidgetItem *> m_categoryItems;
};

} // namespace UI
