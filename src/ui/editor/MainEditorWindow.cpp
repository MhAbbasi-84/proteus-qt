#include "MainEditorWindow.h"
#include "DesignScene.h"
#include "DesignView.h"
#include "PlaceholderComponentItem.h"
#include "WireItem.h"
#include "PropertiesPanel.h"
#include "ComponentPropertiesDialog.h"

#include "ui/library/ComponentLibraryPanel.h"
#include "ui/library/ActiveComponentsPanel.h"

#include "core/Project.h"
#include "core/LogicGateModel.h"

#include <QVBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QToolBar>
#include <QToolButton>
#include <QComboBox>
#include <QActionGroup>
#include <QTabBar>
#include <QDockWidget>
#include <QStatusBar>
#include <QLabel>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QStyle>
#include <QKeySequence>
#include <QSize>
#include <QVector>
#include <QJsonArray>
#include <QHash>
#include <QStringList>
#include <QImage>
#include <QPainter>
#include <algorithm>

#include "UndoManager.h"

namespace {

// عنوان فیلد «مقدار» در پنجره‌ی ویژگی‌ها، بسته به نوع قطعه (طبق نیازمندی:
// فیلدهای این پنجره باید بسته به نوع قطعه تغییر کنند). رشته‌ی خالی یعنی
// این قطعه اصلاً فیلد مقدار فنی معناداری ندارد (مثل زمین یا کانکتور).
QString valueFieldLabelFor(Core::ComponentType type)
{
    using Core::ComponentType;
    switch (type) {
    case ComponentType::Resistor:    return QObject::tr("Resistance");
    case ComponentType::Capacitor:   return QObject::tr("Capacitance");
    case ComponentType::Inductor:    return QObject::tr("Inductance");
    case ComponentType::Diode:
    case ComponentType::ZenerDiode:
    case ComponentType::Transistor:  return QObject::tr("Model");
    case ComponentType::LED:         return QObject::tr("Color");
    case ComponentType::Battery:
    case ComponentType::DCSource:    return QObject::tr("Voltage");
    case ComponentType::ACSource:    return QObject::tr("Voltage / Frequency");
    case ComponentType::PulseGenerator: return QObject::tr("Frequency");
    case ComponentType::Switch:      return QObject::tr("State (Open/Closed)");
    case ComponentType::Transformer: return QObject::tr("Turns Ratio");
    default:                         return QString();
    }
}

} // namespace

namespace UI {

MainEditorWindow::MainEditorWindow(Core::Project *project, QWidget *parent)
    : QMainWindow(parent)
    , m_project(project)
{
    resize(1280, 800);
    m_undoManager = new UndoManager();

    setupUi();
    applyProjectPageSize();

    PlaceholderComponentItem::resetDesignatorCounters();
    applySchematic(m_project ? m_project->schematicData() : QJsonObject());
    m_undoManager->clear();
    updateUndoRedoActions();
}

MainEditorWindow::~MainEditorWindow()
{
    delete m_undoManager;
}

void MainEditorWindow::setupUi()
{
    m_scene = new DesignScene(this);
    m_view  = new DesignView(m_scene, this);

    setupSchematicTab();

    auto *central = new QWidget(this);
    auto *centralLayout = new QVBoxLayout(central);
    centralLayout->setContentsMargins(0, 0, 0, 0);
    centralLayout->setSpacing(0);
    centralLayout->addWidget(m_sheetTabBar);
    centralLayout->addWidget(m_view, 1);
    setCentralWidget(central);

    connect(m_view, &DesignView::mouseMovedOnScene, this, &MainEditorWindow::onMouseMovedOnScene);
    connect(m_view, &DesignView::zoomPercentChanged, this, &MainEditorWindow::onZoomPercentChanged);
    connect(m_view, &DesignView::placementRequested, this, &MainEditorWindow::onPlacementRequested);
    connect(m_view, &DesignView::placementCancelled, this, &MainEditorWindow::onPlacementCancelled);
    connect(m_view, &DesignView::contextMenuRequested, this, &MainEditorWindow::onCanvasContextMenuRequested);
    connect(m_view, &DesignView::componentDoubleClicked, this, &MainEditorWindow::onComponentPropertiesRequested);
    connect(m_view, &DesignView::wireCreated, this, &MainEditorWindow::onWireCreated);
    connect(m_view, &DesignView::itemInteractionCheckpointRequested, this, &MainEditorWindow::onItemInteractionCheckpoint);
    connect(m_scene, &QGraphicsScene::selectionChanged, this, &MainEditorWindow::onSelectionChanged);

    setupUndoRedoActions();
    setupMenuBar();
    setupToolBar();
    setupDrawToolBar();
    setupDocks();
    setupStatusBar();
}

void MainEditorWindow::setupSchematicTab()
{
    m_sheetTabBar = new QTabBar(this);
    m_sheetTabBar->addTab(tr("Schematic Capture"));
    m_sheetTabBar->setTabsClosable(true);
    m_sheetTabBar->setExpanding(false);
    m_sheetTabBar->setDrawBase(true);

    // شیت اصلی قابل بستن نیست؛ درخواست بستن نادیده گرفته می‌شود
    connect(m_sheetTabBar, &QTabBar::tabCloseRequested, this, [](int) {});
}

void MainEditorWindow::setupUndoRedoActions()
{
    // این دو اکشن به‌صورت مشترک هم در نوار ابزار و هم در منوی Edit استفاده
    // می‌شوند (نگاه کنید به setupToolBar/setupMenuBar) تا وضعیت فعال/غیرفعال
    // آن‌ها همیشه بین هر دو جا خودکار هماهنگ بماند.
    m_undoAction = new QAction(QStringLiteral("\u21B6 Undo"), this);
    m_undoAction->setShortcut(QKeySequence::Undo);
    m_undoAction->setEnabled(false);
    connect(m_undoAction, &QAction::triggered, this, &MainEditorWindow::onUndo);

    m_redoAction = new QAction(QStringLiteral("\u21B7 Redo"), this);
    m_redoAction->setShortcut(QKeySequence::Redo);
    m_redoAction->setEnabled(false);
    connect(m_redoAction, &QAction::triggered, this, &MainEditorWindow::onRedo);
}

void MainEditorWindow::setupMenuBar()
{
    auto *bar = new QMenuBar(this);
    setMenuBar(bar);

    // --- File ---
    QMenu *fileMenu = bar->addMenu(tr("File"));
    QAction *newAction = fileMenu->addAction(tr("New Project"));
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainEditorWindow::newProjectRequested);

    QAction *openAction = fileMenu->addAction(tr("Open Project"));
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainEditorWindow::openProjectRequested);

    QAction *saveAction = fileMenu->addAction(tr("Save"));
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainEditorWindow::onSaveProject);

    QAction *saveAsAction = fileMenu->addAction(tr("Save As..."));
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    connect(saveAsAction, &QAction::triggered, this, &MainEditorWindow::onSaveProjectAs);

    fileMenu->addSeparator();
    QAction *exportAction = fileMenu->addAction(tr("Export Image..."));
    connect(exportAction, &QAction::triggered, this, &MainEditorWindow::onExportImage);

    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction(tr("Exit"));
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    // --- Edit (اسکلت بصری؛ منطق در بخش‌های بعدی) ---
    QMenu *editMenu = bar->addMenu(tr("Edit"));
    editMenu->addAction(m_undoAction);
    editMenu->addAction(m_redoAction);
    editMenu->addSeparator();
    editMenu->addAction(tr("Cut"))->setEnabled(false);
    editMenu->addAction(tr("Copy"))->setEnabled(false);
    editMenu->addAction(tr("Paste"))->setEnabled(false);
    editMenu->addAction(tr("Delete"))->setEnabled(false);

    // --- View ---
    QMenu *viewMenu = bar->addMenu(tr("View"));
    QAction *gridMenuAction = viewMenu->addAction(tr("Grid"));
    gridMenuAction->setCheckable(true);
    gridMenuAction->setChecked(true);
    connect(gridMenuAction, &QAction::toggled, m_scene, &DesignScene::setGridVisible);
    viewMenu->addAction(tr("Zoom In"), m_view, &DesignView::zoomIn, QKeySequence::ZoomIn);
    viewMenu->addAction(tr("Zoom Out"), m_view, &DesignView::zoomOut, QKeySequence::ZoomOut);

    // --- منوهای باقی‌مانده: اسکلت بصری برای هماهنگی کامل با Proteus ---
    for (const QString &menuName : { tr("Tool"), tr("Design"), tr("Graph"), tr("Debug"),
                                      tr("Library"), tr("Template"), tr("System") }) {
        QMenu *placeholderMenu = bar->addMenu(menuName);
        QAction *placeholder = placeholderMenu->addAction(tr("(Coming in a future update)"));
        placeholder->setEnabled(false);
    }

    // --- Help ---
    QMenu *helpMenu = bar->addMenu(tr("Help"));
    QAction *aboutAction = helpMenu->addAction(tr("About ProteusClone"));
    connect(aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::information(this, tr("About ProteusClone"),
            tr("ProteusClone\nAn educational circuit design & simulation environment."));
    });
}

void MainEditorWindow::setupToolBar()
{
    auto *toolBar = addToolBar(tr("Standard"));
    toolBar->setMovable(false);
    toolBar->setIconSize(QSize(18, 18));

    QAction *newAction = toolBar->addAction(QStringLiteral("\U0001F195"));
    newAction->setToolTip(tr("New Project"));
    connect(newAction, &QAction::triggered, this, &MainEditorWindow::newProjectRequested);

    QAction *openAction = toolBar->addAction(QStringLiteral("\U0001F4C2"));
    openAction->setToolTip(tr("Open Project"));
    connect(openAction, &QAction::triggered, this, &MainEditorWindow::openProjectRequested);

    QAction *saveAction = toolBar->addAction(QStringLiteral("\U0001F4BE"));
    saveAction->setToolTip(tr("Save"));
    connect(saveAction, &QAction::triggered, this, &MainEditorWindow::onSaveProject);

    QAction *exportAction = toolBar->addAction(QStringLiteral("\U0001F5BC"));
    exportAction->setToolTip(tr("Export Image..."));
    connect(exportAction, &QAction::triggered, this, &MainEditorWindow::onExportImage);

    toolBar->addSeparator();

    auto *designModeCombo = new QComboBox(toolBar);
    designModeCombo->addItem(tr("Base Design"));
    designModeCombo->setToolTip(tr("Design Mode"));
    toolBar->addWidget(designModeCombo);

    toolBar->addSeparator();

    QAction *zoomInAction = toolBar->addAction(QStringLiteral("\U0001F50D+"));
    zoomInAction->setToolTip(tr("Zoom In"));
    connect(zoomInAction, &QAction::triggered, m_view, &DesignView::zoomIn);

    QAction *zoomOutAction = toolBar->addAction(QStringLiteral("\U0001F50D-"));
    zoomOutAction->setToolTip(tr("Zoom Out"));
    connect(zoomOutAction, &QAction::triggered, m_view, &DesignView::zoomOut);

    QAction *zoomResetAction = toolBar->addAction(tr("100%"));
    zoomResetAction->setToolTip(tr("Reset Zoom"));
    zoomResetAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_0));
    connect(zoomResetAction, &QAction::triggered, m_view, &DesignView::resetZoom);

    toolBar->addSeparator();

    toolBar->addAction(m_undoAction);
    toolBar->addAction(m_redoAction);

    toolBar->addSeparator();

    QAction *cutAction = toolBar->addAction(QStringLiteral("\u2702"));
    cutAction->setToolTip(tr("Cut"));
    cutAction->setEnabled(false);

    QAction *copyAction = toolBar->addAction(QStringLiteral("\U0001F4CB"));
    copyAction->setToolTip(tr("Copy"));
    copyAction->setEnabled(false);

    QAction *pasteAction = toolBar->addAction(QStringLiteral("\U0001F4CC"));
    pasteAction->setToolTip(tr("Paste"));
    pasteAction->setEnabled(false);

    toolBar->addSeparator();

    m_gridAction = toolBar->addAction(QStringLiteral("\u25A6"));
    m_gridAction->setCheckable(true);
    m_gridAction->setChecked(true);
    m_gridAction->setToolTip(tr("Show Grid"));
    connect(m_gridAction, &QAction::toggled, m_scene, &DesignScene::setGridVisible);

    m_snapAction = toolBar->addAction(QStringLiteral("\U0001F9F2"));
    m_snapAction->setCheckable(true);
    m_snapAction->setChecked(true);
    m_snapAction->setToolTip(tr("Snap to Grid"));
    connect(m_snapAction, &QAction::toggled, m_scene, &DesignScene::setSnapEnabled);

    toolBar->addSeparator();

    // --- دکمه‌های جهت‌دار جابجایی بوم (Panning) ---
    const int panStep = 60;
    QAction *panUp = toolBar->addAction(QStringLiteral("\u25B2"));
    panUp->setToolTip(tr("Pan Up"));
    connect(panUp, &QAction::triggered, this, [this, panStep]() { m_view->panBy(0, -panStep); });

    QAction *panDown = toolBar->addAction(QStringLiteral("\u25BC"));
    panDown->setToolTip(tr("Pan Down"));
    connect(panDown, &QAction::triggered, this, [this, panStep]() { m_view->panBy(0, panStep); });

    QAction *panLeft = toolBar->addAction(QStringLiteral("\u25C0"));
    panLeft->setToolTip(tr("Pan Left"));
    connect(panLeft, &QAction::triggered, this, [this, panStep]() { m_view->panBy(-panStep, 0); });

    QAction *panRight = toolBar->addAction(QStringLiteral("\u25B6"));
    panRight->setToolTip(tr("Pan Right"));
    connect(panRight, &QAction::triggered, this, [this, panStep]() { m_view->panBy(panStep, 0); });

    toolBar->addSeparator();

    // --- عملیات روی قطعه‌ی انتخاب‌شده: چرخش، قرینه‌سازی، حذف، ویژگی‌ها ---
    // این دکمه‌ها تا وقتی چیزی انتخاب نشده غیرفعال‌اند (نگاه کنید به onSelectionChanged)
    m_rotateCwAction = toolBar->addAction(QStringLiteral("\u21BB"));
    m_rotateCwAction->setToolTip(tr("Rotate 90° Clockwise"));
    m_rotateCwAction->setEnabled(false);
    connect(m_rotateCwAction, &QAction::triggered, this, [this]() {
        checkpoint();
        for (QGraphicsItem *item : m_scene->selectedItems())
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->rotateStep(true);
    });

    m_rotateCcwAction = toolBar->addAction(QStringLiteral("\u21BA"));
    m_rotateCcwAction->setToolTip(tr("Rotate 90° Counter-clockwise"));
    m_rotateCcwAction->setEnabled(false);
    connect(m_rotateCcwAction, &QAction::triggered, this, [this]() {
        checkpoint();
        for (QGraphicsItem *item : m_scene->selectedItems())
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->rotateStep(false);
    });

    m_mirrorHAction = toolBar->addAction(QStringLiteral("\u2B0C"));
    m_mirrorHAction->setToolTip(tr("Mirror Horizontal"));
    m_mirrorHAction->setEnabled(false);
    connect(m_mirrorHAction, &QAction::triggered, this, [this]() {
        checkpoint();
        for (QGraphicsItem *item : m_scene->selectedItems())
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->toggleMirrorHorizontal();
    });

    m_mirrorVAction = toolBar->addAction(QStringLiteral("\u2B0D"));
    m_mirrorVAction->setToolTip(tr("Mirror Vertical"));
    m_mirrorVAction->setEnabled(false);
    connect(m_mirrorVAction, &QAction::triggered, this, [this]() {
        checkpoint();
        for (QGraphicsItem *item : m_scene->selectedItems())
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->toggleMirrorVertical();
    });

    m_propertiesAction = toolBar->addAction(QStringLiteral("\u2699"));
    m_propertiesAction->setToolTip(tr("Properties..."));
    m_propertiesAction->setEnabled(false);
    connect(m_propertiesAction, &QAction::triggered, this, [this]() {
        const QList<QGraphicsItem *> selected = m_scene->selectedItems();
        if (selected.size() == 1) {
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(selected.first()))
                onComponentPropertiesRequested(component);
        }
    });

    m_deleteAction = toolBar->addAction(QStringLiteral("\U0001F5D1"));
    m_deleteAction->setToolTip(tr("Delete"));
    m_deleteAction->setEnabled(false);
    // توجه: عمداً شورتکات صفحه‌کلید روی این اکشن گذاشته نشده، چون کلید
    // Delete از قبل مستقیماً در DesignView::keyPressEvent مدیریت می‌شود
    // و ست کردن آن اینجا هم باعث هشدار Ambiguous shortcut می‌شد.
    connect(m_deleteAction, &QAction::triggered, this, [this]() {
        checkpoint();
        m_scene->deleteItems(m_scene->selectedItems());
    });
}

void MainEditorWindow::setupDrawToolBar()
{
    auto *drawToolBar = new QToolBar(tr("Drawing Tools"), this);
    drawToolBar->setMovable(false);
    drawToolBar->setOrientation(Qt::Vertical);
    drawToolBar->setIconSize(QSize(18, 18));
    addToolBar(Qt::LeftToolBarArea, drawToolBar);

    auto *toolGroup = new QActionGroup(this);
    toolGroup->setExclusive(true);

    m_selectorAction = drawToolBar->addAction(QStringLiteral("\u2196"));
    m_selectorAction->setCheckable(true);
    m_selectorAction->setChecked(true);
    m_selectorAction->setToolTip(tr("Selector Mode"));
    toolGroup->addAction(m_selectorAction);
    connect(m_selectorAction, &QAction::triggered, this, &MainEditorWindow::onSelectorToolClicked);

    drawToolBar->addSeparator();

    struct ToolIcon { QString glyph; QString tip; };
    const QVector<ToolIcon> tools = {
        { QStringLiteral("\U0001F50C"), tr("Component Mode") },
        { QStringLiteral("\u2022"),      tr("Junction Dot") },
        { QStringLiteral("\U0001F3F7"), tr("Wire Label") },
        { QStringLiteral("\U0001F4DD"), tr("Text Script") },
        { QStringLiteral("\u2796"),      tr("Line") },
        { QStringLiteral("\u25AD"),      tr("Box") },
        { QStringLiteral("\u25CB"),      tr("Circle") },
        { QStringLiteral("\u2312"),      tr("Arc") },
        { QStringLiteral("\u2B20"),      tr("Polygon") },
        { QStringLiteral("\U0001F5BC"), tr("Symbol") },
        { QStringLiteral("\u25B3"),      tr("Terminal") },
        { QStringLiteral("\U0001F4CC"), tr("Device Pin") },
        { QStringLiteral("\U0001F4C8"), tr("Graph") },
        { QStringLiteral("\U0001F4CF"), tr("Tape Measure") },
    };

    // فعلاً این ابزارها صرفاً بصری‌اند؛ منطق ترسیم/سیم‌کشی هر کدام در
    // بخش‌های بعدی (مدیریت سیم و اتصالات) پیاده‌سازی خواهد شد.
    for (const ToolIcon &tool : tools) {
        QAction *action = drawToolBar->addAction(tool.glyph);
        action->setCheckable(true);
        action->setToolTip(tool.tip);
        toolGroup->addAction(action);
    }
}

void MainEditorWindow::setupDocks()
{
    m_libraryPanel = new ComponentLibraryPanel(m_scene, this);
    auto *libraryDock = new QDockWidget(tr("Component Library"), this);
    libraryDock->setObjectName("libraryDock");
    libraryDock->setWidget(m_libraryPanel);
    libraryDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::LeftDockWidgetArea, libraryDock);

    connect(m_libraryPanel, &ComponentLibraryPanel::addToActiveListRequested,
            this, [this](const Core::ComponentDefinition &def) { m_activePanel->addComponent(def); });

    m_activePanel = new ActiveComponentsPanel(this);
    auto *activeDock = new QDockWidget(tr("Active Components"), this);
    activeDock->setObjectName("activeDock");
    activeDock->setWidget(m_activePanel);
    activeDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::LeftDockWidgetArea, activeDock);
    splitDockWidget(libraryDock, activeDock, Qt::Vertical);

    connect(m_activePanel, &ActiveComponentsPanel::componentArmed,
            this, &MainEditorWindow::onComponentArmed);

    m_propertiesPanel = new PropertiesPanel(m_scene, this);
    auto *propertiesDock = new QDockWidget(tr("Properties"), this);
    propertiesDock->setObjectName("propertiesDock");
    propertiesDock->setWidget(m_propertiesPanel);
    propertiesDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::RightDockWidgetArea, propertiesDock);
}

void MainEditorWindow::setupStatusBar()
{
    auto *bar = statusBar();

    auto *playButton = new QToolButton(this);
    playButton->setText(QStringLiteral("\u25B6"));
    playButton->setToolTip(tr("Run Simulation (not implemented yet)"));
    playButton->setEnabled(false);
    bar->addWidget(playButton);

    auto *pauseButton = new QToolButton(this);
    pauseButton->setText(QStringLiteral("\u23F8"));
    pauseButton->setToolTip(tr("Pause Simulation (not implemented yet)"));
    pauseButton->setEnabled(false);
    bar->addWidget(pauseButton);

    auto *stopButton = new QToolButton(this);
    stopButton->setText(QStringLiteral("\u23F9"));
    stopButton->setToolTip(tr("Stop Simulation (not implemented yet)"));
    stopButton->setEnabled(false);
    bar->addWidget(stopButton);

    m_messagesLabel = new QLabel(tr("No Messages"), this);
    bar->addWidget(m_messagesLabel);

    m_hintLabel = new QLabel(this);
    bar->addWidget(m_hintLabel, 1);

    m_sheetNameLabel = new QLabel(tr("Root sheet 1"), this);
    bar->addPermanentWidget(m_sheetNameLabel);

    m_coordLabel = new QLabel(tr("+0.0    +0.0  mm"), this);
    bar->addPermanentWidget(m_coordLabel);

    m_zoomLabel = new QLabel(tr("Zoom: 100%"), this);
    bar->addPermanentWidget(m_zoomLabel);
}

void MainEditorWindow::applyProjectPageSize()
{
    if (!m_project)
        return;

    const QSizeF sizeMm = m_project->pageSize().effectiveSizeMm();
    m_scene->setPageRectMm(sizeMm, kPixelsPerMm);

    // زوم اولیه‌ی ثابت روی ۷۰٪ (به‌جای Fit-to-View) تا همیشه قابل پیش‌بینی
    // باشد و مستقل از اندازه‌ی پنجره یا ابعاد صفحه یکسان بماند
    m_view->setZoomPercent(70.0);
    m_view->centerOn(m_scene->pageRect().center());

    setWindowTitle(tr("%1 - ProteusClone - Schematic Capture").arg(m_project->name()));
}

void MainEditorWindow::loadProject(Core::Project *project)
{
    m_project = project;
    PlaceholderComponentItem::resetDesignatorCounters();
    applyProjectPageSize();
    applySchematic(project ? project->schematicData() : QJsonObject());
    m_undoManager->clear();
    updateUndoRedoActions();
}

void MainEditorWindow::onMouseMovedOnScene(const QPointF &scenePos)
{
    const double xMm = scenePos.x() / kPixelsPerMm;
    const double yMm = scenePos.y() / kPixelsPerMm;

    const QString xText = QStringLiteral("%1%2").arg(xMm >= 0 ? "+" : "").arg(xMm, 0, 'f', 1);
    const QString yText = QStringLiteral("%1%2").arg(yMm >= 0 ? "+" : "").arg(yMm, 0, 'f', 1);

    m_coordLabel->setText(tr("%1    %2  mm").arg(xText, yText));
}

void MainEditorWindow::onZoomPercentChanged(double percent)
{
    m_zoomLabel->setText(tr("Zoom: %1%").arg(qRound(percent)));
}

void MainEditorWindow::onComponentArmed(const Core::ComponentDefinition &definition)
{
    m_pendingComponent = definition;
    m_view->setPlacementArmed(true);
    m_hintLabel->setText(tr("Click on the canvas to place \"%1\" (Esc to cancel)").arg(definition.name));
}

void MainEditorWindow::onPlacementRequested(const QPointF &scenePos)
{
    checkpoint();

    auto *item = new PlaceholderComponentItem(m_pendingComponent);
    item->setPos(scenePos);

    m_scene->addItem(item);
    m_scene->clearSelection();
    item->setSelected(true);

    // حالت Placement عمداً فعال می‌ماند (نگاه کنید به DesignView::mousePressEvent)
    // تا کاربر بتواند چند نمونه از همان قطعه را پشت‌سرهم روی بوم قرار دهد؛
    // راهنما و دکمه‌ی Selector فقط با لغو صریح (Esc یا کلیک روی Selector)
    // بازنشانی می‌شوند — نگاه کنید به onPlacementCancelled/onSelectorToolClicked.
}

void MainEditorWindow::onPlacementCancelled()
{
    m_hintLabel->clear();
    m_selectorAction->setChecked(true);
}

void MainEditorWindow::onSelectorToolClicked()
{
    m_view->setPlacementArmed(false);
    m_hintLabel->clear();
}

void MainEditorWindow::onSelectionChanged()
{
    const QList<QGraphicsItem *> selected = m_scene->selectedItems();
    const bool hasSelection = !selected.isEmpty();
    const bool hasSingleSelection = selected.size() == 1;
    const bool hasComponentSelected = std::any_of(selected.begin(), selected.end(),
        [](QGraphicsItem *item) { return dynamic_cast<PlaceholderComponentItem *>(item) != nullptr; });

    m_rotateCwAction->setEnabled(hasComponentSelected);
    m_rotateCcwAction->setEnabled(hasComponentSelected);
    m_mirrorHAction->setEnabled(hasComponentSelected);
    m_mirrorVAction->setEnabled(hasComponentSelected);
    m_deleteAction->setEnabled(hasSelection);
    m_propertiesAction->setEnabled(hasSingleSelection && hasComponentSelected);
}

void MainEditorWindow::onWireCreated(WireItem *wire)
{
    if (!wire)
        return;

    m_scene->clearSelection();
    wire->setSelected(true);
    m_messagesLabel->setText(tr("Wire connected."));
}

void MainEditorWindow::onCanvasContextMenuRequested(const QPoint &globalPos)
{
    const QList<QGraphicsItem *> selected = m_scene->selectedItems();
    if (selected.isEmpty())
        return; // فعلاً منوی زمینه‌ی خالی چیزی برای نمایش ندارد

    const bool hasComponentSelected = std::any_of(selected.begin(), selected.end(),
        [](QGraphicsItem *item) { return dynamic_cast<PlaceholderComponentItem *>(item) != nullptr; });

    QMenu menu(this);
    QAction *rotateCwEntry  = nullptr;
    QAction *rotateCcwEntry = nullptr;
    QAction *mirrorHEntry   = nullptr;
    QAction *mirrorVEntry   = nullptr;

    if (hasComponentSelected) {
        rotateCwEntry  = menu.addAction(tr("Rotate 90° Clockwise"));
        rotateCcwEntry = menu.addAction(tr("Rotate 90° Counter-clockwise"));
        menu.addSeparator();
        mirrorHEntry = menu.addAction(tr("Mirror Horizontal"));
        mirrorVEntry = menu.addAction(tr("Mirror Vertical"));
    }

    QAction *propertiesEntry = nullptr;
    if (selected.size() == 1 && dynamic_cast<PlaceholderComponentItem *>(selected.first())) {
        menu.addSeparator();
        propertiesEntry = menu.addAction(tr("Properties..."));
    }

    menu.addSeparator();
    QAction *deleteEntry = menu.addAction(tr("Delete"));

    QAction *chosen = menu.exec(globalPos);
    if (!chosen)
        return;

    if (chosen != propertiesEntry)
        checkpoint();

    if (rotateCwEntry && chosen == rotateCwEntry) {
        for (QGraphicsItem *item : selected)
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->rotateStep(true);
    } else if (rotateCcwEntry && chosen == rotateCcwEntry) {
        for (QGraphicsItem *item : selected)
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->rotateStep(false);
    } else if (mirrorHEntry && chosen == mirrorHEntry) {
        for (QGraphicsItem *item : selected)
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->toggleMirrorHorizontal();
    } else if (mirrorVEntry && chosen == mirrorVEntry) {
        for (QGraphicsItem *item : selected)
            if (auto *component = dynamic_cast<PlaceholderComponentItem *>(item))
                component->toggleMirrorVertical();
    } else if (propertiesEntry && chosen == propertiesEntry) {
        if (auto *component = dynamic_cast<PlaceholderComponentItem *>(selected.first()))
            onComponentPropertiesRequested(component);
    } else if (chosen == deleteEntry) {
        m_scene->deleteItems(selected);
    }
}

void MainEditorWindow::onComponentPropertiesRequested(PlaceholderComponentItem *item)
{
    if (!item)
        return;

    const QString valueLabel = item->hasValueField() ? valueFieldLabelFor(item->definition().type)
                                                        : QString();

    ComponentPropertiesDialog dialog(item->definition().name, valueLabel,
                                       item->designator(), item->value(),
                                       item->gateModel(), this);

    if (dialog.exec() == QDialog::Accepted) {
        checkpoint();
        if (!dialog.label().isEmpty())
            item->setDesignator(dialog.label());
        if (item->hasValueField())
            item->setValue(dialog.value());
        if (item->gateModel()) {
            item->gateModel()->setInputCount(dialog.inputCount());
            item->gateModel()->setPropagationDelayNs(dialog.propagationDelayNs());
            item->notifyPinsChanged();
        }
        m_propertiesPanel->refresh();
    }
}

void MainEditorWindow::onSaveProject()
{
    if (!m_project)
        return;

    QString path = m_project->filePath();
    if (path.isEmpty()) {
        path = QFileDialog::getSaveFileName(
            this,
            tr("Save Project"),
            m_project->name() + ".pproj",
            tr("Project Files (*.pproj)"));

        if (path.isEmpty())
            return;
    }

    saveToPath(path);
}

void MainEditorWindow::onSaveProjectAs()
{
    if (!m_project)
        return;

    const QString suggestedPath = m_project->isSavedOnDisk()
                                       ? m_project->filePath()
                                       : (m_project->name() + ".pproj");

    const QString path = QFileDialog::getSaveFileName(
        this,
        tr("Save Project As"),
        suggestedPath,
        tr("Project Files (*.pproj)"));

    if (path.isEmpty())
        return;

    saveToPath(path);
}

bool MainEditorWindow::saveToPath(const QString &path)
{
    if (!m_project)
        return false;

    // متادیتای پروژه (نام/ابعاد صفحه) از قبل در m_project است؛ محتوای
    // واقعی بوم (قطعات/سیم‌ها) را همین الان سریالایز و ضمیمه می‌کنیم
    m_project->setSchematicData(serializeSchematic());

    if (m_project->saveToFile(path)) {
        m_messagesLabel->setText(tr("Project saved."));
        emit projectSaved(path);
        return true;
    }

    QMessageBox::critical(this, tr("Error"), tr("Failed to save the project."));
    return false;
}

void MainEditorWindow::onExportImage()
{
    const QString suggestedName = (m_project ? m_project->name() : QStringLiteral("schematic")) + ".png";
    const QString path = QFileDialog::getSaveFileName(
        this,
        tr("Export Image"),
        suggestedName,
        tr("PNG Image (*.png);;JPEG Image (*.jpg *.jpeg)"));

    if (path.isEmpty())
        return;

    const QRectF exportRect = m_scene->pageRect().isValid()
                                  ? m_scene->pageRect()
                                  : m_scene->itemsBoundingRect();

    if (exportRect.isEmpty()) {
        QMessageBox::warning(this, tr("Export Image"), tr("There is nothing to export yet."));
        return;
    }

    QImage image(exportRect.size().toSize(), QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    m_scene->render(&painter, QRectF(QPointF(0, 0), exportRect.size()), exportRect);
    painter.end();

    if (image.save(path)) {
        m_messagesLabel->setText(tr("Image exported."));
    } else {
        QMessageBox::critical(this, tr("Error"), tr("Failed to export the image."));
    }
}

// ============================================================
//  سریالایز/بازسازی کامل شماتیک (بخش ۱۰: مدیریت فایل)
// ============================================================

QJsonObject MainEditorWindow::serializeSchematic() const
{
    QJsonObject root;

    QJsonArray componentsArray;
    QHash<PlaceholderComponentItem *, int> componentIndex;

    const QList<QGraphicsItem *> allItems = m_scene->items();
    for (QGraphicsItem *item : allItems) {
        auto *component = dynamic_cast<PlaceholderComponentItem *>(item);
        if (!component)
            continue;

        componentIndex.insert(component, componentsArray.size());

        QJsonObject c;
        c["id"]         = component->definition().id;
        c["designator"] = component->designator();
        c["value"]      = component->value();
        c["x"]          = component->pos().x();
        c["y"]          = component->pos().y();
        c["rotation"]   = component->rotationDegrees();
        c["mirrorH"]    = component->isMirroredHorizontal();
        c["mirrorV"]    = component->isMirroredVertical();

        if (component->gateModel()) {
            c["gateInputCount"] = component->gateModel()->inputCount();
            c["gateDelayNs"]    = component->gateModel()->propagationDelayNs();
        }

        componentsArray.append(c);
    }

    const QList<WireItem *> wires = m_scene->allWires();
    QHash<WireItem *, int> wireIndex;
    for (int i = 0; i < wires.size(); ++i)
        wireIndex.insert(wires.at(i), i);

    QJsonArray wiresArray;
    for (WireItem *wire : wires) {
        QJsonObject w;

        if (PlaceholderComponentItem *startComponent = wire->startComponent()) {
            w["startComponentIndex"] = componentIndex.value(startComponent, -1);
            w["startPin"] = wire->startPinIndex();
        } else {
            w["startComponentIndex"] = -1;
            w["startX"] = wire->startFixedPoint().x();
            w["startY"] = wire->startFixedPoint().y();
            if (WireItem *junctionWire = wire->startJunctionWire())
                w["startJunctionWireIndex"] = wireIndex.value(junctionWire, -1);
        }

        if (PlaceholderComponentItem *endComponent = wire->endComponent()) {
            w["endComponentIndex"] = componentIndex.value(endComponent, -1);
            w["endPin"] = wire->endPinIndex();
        } else {
            w["endComponentIndex"] = -1;
            w["endX"] = wire->endFixedPoint().x();
            w["endY"] = wire->endFixedPoint().y();
            if (WireItem *junctionWire = wire->endJunctionWire())
                w["endJunctionWireIndex"] = wireIndex.value(junctionWire, -1);
        }

        const QVector<QPointF> waypoints = wire->waypoints();
        if (!waypoints.isEmpty()) {
            QJsonArray waypointsArray;
            for (const QPointF &point : waypoints) {
                QJsonObject p;
                p["x"] = point.x();
                p["y"] = point.y();
                waypointsArray.append(p);
            }
            w["waypoints"] = waypointsArray;
        }

        wiresArray.append(w);
    }

    QJsonArray activeComponentsArray;
    for (const QString &id : m_activePanel->componentIds())
        activeComponentsArray.append(id);

    root["components"] = componentsArray;
    root["wires"] = wiresArray;
    root["activeComponents"] = activeComponentsArray;
    return root;
}

void MainEditorWindow::applySchematic(const QJsonObject &schematic)
{
    m_scene->clearAll();

    // بلافاصله بعد از پاک‌سازی صحنه: هر جزئی از UI که به آیتم‌های
    // ازبین‌رفته اشاره می‌کرد (پنل ویژگی‌ها، هاور/سیم‌کشی در حال انجام
    // در DesignView) باید اشاره‌گرش را خالی کند تا Dangling Pointer
    // باقی نماند
    m_propertiesPanel->clearSelection();
    m_view->resetInteractionState();

    QVector<PlaceholderComponentItem *> components;
    const QJsonArray componentsArray = schematic.value("components").toArray();
    components.reserve(componentsArray.size());

    for (const QJsonValue &value : componentsArray) {
        const QJsonObject c = value.toObject();
        const QString id = c.value("id").toString();

        bool found = false;
        const Core::ComponentDefinition definition = Core::ComponentCatalog::findById(id, &found);
        if (!found) {
            // قطعه‌ی ناشناخته (مثلاً از نسخه‌ی جدیدتری از کتابخانه)؛
            // جای آن را خالی نگه می‌داریم تا اندیس بقیه به‌هم نریزد
            components.append(nullptr);
            continue;
        }

        auto *item = new PlaceholderComponentItem(definition);

        const QString designator = c.value("designator").toString();
        if (!designator.isEmpty()) {
            item->setDesignator(designator);
            PlaceholderComponentItem::ensureDesignatorCounterAtLeast(designator);
        }

        item->setValue(c.value("value").toString());
        item->setPos(c.value("x").toDouble(), c.value("y").toDouble());
        item->setRotationDegrees(c.value("rotation").toDouble());
        item->setMirrored(c.value("mirrorH").toBool(), c.value("mirrorV").toBool());

        if (item->gateModel() && c.contains("gateInputCount")) {
            item->gateModel()->setInputCount(c.value("gateInputCount").toInt());
            item->gateModel()->setPropagationDelayNs(c.value("gateDelayNs").toDouble(7.0));
        }

        m_scene->addItem(item);
        components.append(item);
    }

    const QJsonArray wiresArray = schematic.value("wires").toArray();
    QVector<WireItem *> wires;
    wires.reserve(wiresArray.size());

    for (const QJsonValue &value : wiresArray) {
        const QJsonObject w = value.toObject();
        auto *wire = new WireItem();

        const int startComponentIndex = w.value("startComponentIndex").toInt(-1);
        if (startComponentIndex >= 0 && startComponentIndex < components.size() && components.at(startComponentIndex)) {
            wire->setStartPin(components.at(startComponentIndex), w.value("startPin").toInt());
        } else {
            const QPointF startPoint(w.value("startX").toDouble(), w.value("startY").toDouble());
            const int junctionIndex = w.value("startJunctionWireIndex").toInt(-1);
            WireItem *junctionTarget = (junctionIndex >= 0 && junctionIndex < wires.size())
                                           ? wires.at(junctionIndex) : nullptr;
            wire->setStartFixedPoint(startPoint, junctionTarget);
            if (junctionTarget)
                m_scene->registerJunctionDependency(junctionTarget, wire);
        }

        const int endComponentIndex = w.value("endComponentIndex").toInt(-1);
        if (endComponentIndex >= 0 && endComponentIndex < components.size() && components.at(endComponentIndex)) {
            wire->setEndPin(components.at(endComponentIndex), w.value("endPin").toInt());
        } else {
            const QPointF endPoint(w.value("endX").toDouble(), w.value("endY").toDouble());
            const int junctionIndex = w.value("endJunctionWireIndex").toInt(-1);
            WireItem *junctionTarget = (junctionIndex >= 0 && junctionIndex < wires.size())
                                           ? wires.at(junctionIndex) : nullptr;
            wire->setEndFixedPoint(endPoint, junctionTarget);
            if (junctionTarget)
                m_scene->registerJunctionDependency(junctionTarget, wire);
        }

        const QJsonArray waypointsArray = w.value("waypoints").toArray();
        if (!waypointsArray.isEmpty()) {
            QVector<QPointF> waypoints;
            waypoints.reserve(waypointsArray.size());
            for (const QJsonValue &wp : waypointsArray) {
                const QJsonObject p = wp.toObject();
                waypoints.append(QPointF(p.value("x").toDouble(), p.value("y").toDouble()));
            }
            wire->setWaypoints(waypoints);
        }

        m_scene->addItem(wire);
        m_scene->registerWire(wire);
        wires.append(wire);
    }

    QStringList activeComponentIds;
    for (const QJsonValue &value : schematic.value("activeComponents").toArray())
        activeComponentIds.append(value.toString());
    m_activePanel->setComponentIds(activeComponentIds);
}

void MainEditorWindow::checkpoint()
{
    m_undoManager->pushSnapshot(serializeSchematic());
    updateUndoRedoActions();
}

void MainEditorWindow::updateUndoRedoActions()
{
    m_undoAction->setEnabled(m_undoManager->canUndo());
    m_redoAction->setEnabled(m_undoManager->canRedo());
}

void MainEditorWindow::onUndo()
{
    if (!m_undoManager->canUndo())
        return;

    const QJsonObject restored = m_undoManager->undo(serializeSchematic());
    applySchematic(restored);
    updateUndoRedoActions();
    m_messagesLabel->setText(tr("Undo."));
}

void MainEditorWindow::onRedo()
{
    if (!m_undoManager->canRedo())
        return;

    const QJsonObject restored = m_undoManager->redo(serializeSchematic());
    applySchematic(restored);
    updateUndoRedoActions();
    m_messagesLabel->setText(tr("Redo."));
}

void MainEditorWindow::onItemInteractionCheckpoint()
{
    checkpoint();
}

} // namespace UI
