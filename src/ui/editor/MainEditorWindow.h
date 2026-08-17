#pragma once

#include <QMainWindow>
#include <QJsonObject>

#include "core/ComponentCatalog.h"

class QLabel;
class QAction;
class QTabBar;

namespace Core {
class Project;
}

namespace UI {

class DesignScene;
class DesignView;
class ComponentLibraryPanel;
class ActiveComponentsPanel;
class PropertiesPanel;
class PlaceholderComponentItem;
class WireItem;
class UndoManager;

// پنجره‌ی اصلی بوم طراحی و محیط شماتیک؛ چیدمان آن عامدانه شبیه به
// Proteus Schematic Capture است: منوبار کامل، نوار ابزار افقی بالا،
// نوار ابزار عمودی ابزارهای ترسیم در سمت چپ، تب «Schematic Capture»
// بالای بوم، پنل DEVICES/Active/Properties و نوار وضعیت با دکمه‌های
// اجرای شبیه‌سازی، پیام‌ها، نام شیت و مختصات لحظه‌ای.
class MainEditorWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainEditorWindow(Core::Project *project, QWidget *parent = nullptr);
    ~MainEditorWindow() override;

    // بارگذاری/جایگزینی پروژه‌ی نمایش داده‌شده در همین پنجره
    void loadProject(Core::Project *project);

signals:
    void newProjectRequested();
    void openProjectRequested();
    void projectSaved(const QString &filePath);

private slots:
    void onMouseMovedOnScene(const QPointF &scenePos);
    void onZoomPercentChanged(double percent);
    void onComponentArmed(const Core::ComponentDefinition &definition);
    void onPlacementRequested(const QPointF &scenePos);
    void onPlacementCancelled();
    void onSaveProject();
    void onSelectorToolClicked();
    void onCanvasContextMenuRequested(const QPoint &globalPos);
    void onComponentPropertiesRequested(PlaceholderComponentItem *item);
    void onSelectionChanged();
    void onWireCreated(WireItem *wire);
    void onUndo();
    void onRedo();
    void onSaveProjectAs();
    void onExportImage();
    void onItemInteractionCheckpoint();

private:
    void setupUi();
    void setupUndoRedoActions();
    void setupMenuBar();
    void setupToolBar();
    void setupDrawToolBar();
    void setupSchematicTab();
    void setupDocks();
    void setupStatusBar();
    void applyProjectPageSize();

    // سریالایز/بازسازی کامل شماتیک (قطعات + سیم‌ها) به/از JSON؛ هم برای
    // ذخیره‌سازی فایل پروژه و هم برای هر Snapshot در تاریخچه‌ی Undo/Redo
    // استفاده می‌شود
    QJsonObject serializeSchematic() const;
    void applySchematic(const QJsonObject &schematic);

    // پیش از هر تغییر ساختاری (چرخش/قرینه/حذف/ویرایش ویژگی/...) فراخوانی
    // شود تا وضعیت فعلی برای Undo بعدی ذخیره گردد
    void checkpoint();
    void updateUndoRedoActions();
    bool saveToPath(const QString &path);

    Core::Project *m_project = nullptr;

    DesignScene *m_scene = nullptr;
    DesignView  *m_view  = nullptr;
    QTabBar     *m_sheetTabBar = nullptr;

    ComponentLibraryPanel *m_libraryPanel    = nullptr;
    ActiveComponentsPanel *m_activePanel     = nullptr;
    PropertiesPanel        *m_propertiesPanel = nullptr;

    QLabel *m_coordLabel   = nullptr;
    QLabel *m_zoomLabel    = nullptr;
    QLabel *m_hintLabel    = nullptr;
    QLabel *m_messagesLabel = nullptr;
    QLabel *m_sheetNameLabel = nullptr;

    QAction *m_snapAction     = nullptr;
    QAction *m_gridAction     = nullptr;
    QAction *m_selectorAction = nullptr;

    QAction *m_rotateCwAction  = nullptr;
    QAction *m_rotateCcwAction = nullptr;
    QAction *m_mirrorHAction   = nullptr;
    QAction *m_mirrorVAction   = nullptr;
    QAction *m_deleteAction    = nullptr;
    QAction *m_propertiesAction = nullptr;

    QAction *m_undoAction = nullptr;
    QAction *m_redoAction = nullptr;
    UndoManager *m_undoManager = nullptr;

    Core::ComponentDefinition m_pendingComponent;

    // معادل تقریبی 96 نقطه در اینچ، برای تبدیل میلی‌متر بوم به پیکسل صحنه
    static constexpr double kPixelsPerMm = 3.7795275591;
};

} // namespace UI
