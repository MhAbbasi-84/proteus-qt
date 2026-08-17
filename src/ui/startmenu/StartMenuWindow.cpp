#include "StartMenuWindow.h"
#include "NewProjectDialog.h"
#include "RecentProjectsListWidget.h"

#include "core/ProjectManager.h"
#include "core/RecentProjectsManager.h"
#include "core/Project.h"
#include "core/ComponentCatalog.h"

#include "ui/library/ComponentSymbolPainter.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QFrame>
#include <QPainter>
#include <QVector>

namespace {

// ویجت تزئینی: ردیفی از نمادهای واقعی شماتیک (از همان کتابخانه‌ی
// قطعات) برای غنی‌تر و شیک‌تر شدن ظاهر منوی آغازین. کاملاً بصری است
// و هیچ سیگنال/اسلاتی ندارد، برای همین نیازی به فایل جدا و moc ندارد.
class ComponentShowcaseWidget : public QWidget
{
public:
    explicit ComponentShowcaseWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setMinimumHeight(84);
        setMaximumHeight(84);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        struct Item { Core::ComponentType type; QColor color; };
        const QVector<Item> items = {
            { Core::ComponentType::Resistor,   QColor(0x29, 0x80, 0xB9) },
            { Core::ComponentType::Capacitor,  QColor(0x29, 0x80, 0xB9) },
            { Core::ComponentType::Diode,      QColor(0x8E, 0x44, 0xAD) },
            { Core::ComponentType::Transistor, QColor(0x8E, 0x44, 0xAD) },
            { Core::ComponentType::ANDGate,    QColor(0x27, 0xAE, 0x60) },
            { Core::ComponentType::ACSource,   QColor(0xE7, 0x4C, 0x3C) },
        };

        const int count = items.size();
        const qreal cellW = qreal(width()) / count;

        for (int i = 0; i < count; ++i) {
            const QRectF cell(cellW * i + 6, 4, cellW - 12, height() - 8);

            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(255, 255, 255, 210));
            painter.drawRoundedRect(cell, 8, 8);

            UI::ComponentSymbolPainter::paint(&painter, items.at(i).type,
                                               cell.adjusted(6, 6, -6, -6), items.at(i).color);
        }
    }
};

} // namespace

namespace UI {

StartMenuWindow::StartMenuWindow(Core::ProjectManager *projectManager,
                                  Core::RecentProjectsManager *recentManager,
                                  QWidget *parent)
    : QMainWindow(parent)
    , m_projectManager(projectManager)
    , m_recentManager(recentManager)
{
    setWindowTitle(tr("ProteusClone - Start Menu"));
    resize(820, 540);

    setupUi();

    connect(m_projectManager, &Core::ProjectManager::projectCreated,
            this, &StartMenuWindow::onProjectCreated);
    connect(m_projectManager, &Core::ProjectManager::projectOpened,
            this, &StartMenuWindow::onProjectOpened);
    connect(m_projectManager, &Core::ProjectManager::projectOpenFailed,
            this, &StartMenuWindow::onProjectOpenFailed);
}

void StartMenuWindow::setupUi()
{
    auto *central = new QWidget(this);
    central->setStyleSheet("background: #ece9d8;");
    setCentralWidget(central);

    auto *rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(16, 16, 16, 16);
    rootLayout->setSpacing(16);

    // --- ستون سمت راست: عنوان، نمادهای تزئینی، ویژگی‌ها و دکمه‌های اقدام ---
    auto *actionsPanel = new QFrame(this);
    actionsPanel->setFrameShape(QFrame::StyledPanel);
    actionsPanel->setStyleSheet(
        "QFrame { background: #f6f4ec; border: 1px solid #c9c6ba; border-radius: 10px; }");
    auto *actionsLayout = new QVBoxLayout(actionsPanel);
    actionsLayout->setContentsMargins(20, 20, 20, 20);
    actionsLayout->setSpacing(6);

    auto *titleLabel = new QLabel(tr("ProteusClone"), this);
    titleLabel->setStyleSheet("font-size: 22px; font-weight: bold; border: none;");
    actionsLayout->addWidget(titleLabel);

    auto *subtitleLabel = new QLabel(tr("Design and simulate electronic circuits"), this);
    subtitleLabel->setStyleSheet("color: #6a6a5c; border: none;");
    actionsLayout->addWidget(subtitleLabel);

    actionsLayout->addSpacing(12);

    // ردیف نمادهای شماتیک واقعی (تزئینی)
    auto *showcase = new ComponentShowcaseWidget(actionsPanel);
    actionsLayout->addWidget(showcase);

    actionsLayout->addSpacing(12);

    // فهرست کوتاه ویژگی‌های محیط، برای معرفی بهتر برنامه در همین صفحه
    auto *featuresLabel = new QLabel(actionsPanel);
    featuresLabel->setTextFormat(Qt::RichText);
    featuresLabel->setStyleSheet("border: none; color: #333;");
    featuresLabel->setText(tr(
        "<div style='line-height:150%;'>"
        "&#10003; Schematic capture with real component symbols<br/>"
        "&#10003; Grid, snap-to-grid, zoom &amp; pan<br/>"
        "&#10003; Categorized component library with search<br/>"
        "&#10003; Circuit simulation <i>(coming soon)</i>"
        "</div>"));
    actionsLayout->addWidget(featuresLabel);

    actionsLayout->addSpacing(16);

    auto *newProjectButton = new QPushButton(tr("+ New Project"), this);
    newProjectButton->setObjectName("primaryButton");
    newProjectButton->setMinimumHeight(42);
    connect(newProjectButton, &QPushButton::clicked,
            this, &StartMenuWindow::onNewProjectClicked);
    actionsLayout->addWidget(newProjectButton);

    auto *openProjectButton = new QPushButton(tr("Open Project..."), this);
    openProjectButton->setMinimumHeight(42);
    connect(openProjectButton, &QPushButton::clicked,
            this, &StartMenuWindow::onOpenProjectClicked);
    actionsLayout->addWidget(openProjectButton);

    actionsLayout->addStretch();

    auto *versionLabel = new QLabel(tr("ProteusClone v0.1 — Educational circuit design environment"), this);
    versionLabel->setStyleSheet("color: #9a9684; font-size: 8pt; border: none;");
    versionLabel->setWordWrap(true);
    actionsLayout->addWidget(versionLabel);

    rootLayout->addWidget(actionsPanel, 1);

    // --- ستون سمت چپ: لیست پروژه‌های اخیر ---
    m_recentListWidget = new RecentProjectsListWidget(m_recentManager, this);
    connect(m_recentListWidget, &RecentProjectsListWidget::projectOpenRequested,
            this, &StartMenuWindow::onOpenRecentRequested);

    rootLayout->addWidget(m_recentListWidget, 2);
}

void StartMenuWindow::onNewProjectClicked()
{
    NewProjectDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    m_projectManager->createNewProject(dialog.projectName(), dialog.selectedPageSize());
}

void StartMenuWindow::onOpenProjectClicked()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        tr("Open Project"),
        QString(),
        tr("Project Files (*.pproj);;All Files (*.*)"));

    if (filePath.isEmpty())
        return;

    m_projectManager->openProject(filePath);
}

void StartMenuWindow::onOpenRecentRequested(const QString &filePath)
{
    m_projectManager->openProject(filePath);
}

void StartMenuWindow::onProjectCreated(Core::Project *project)
{
    emit projectReady(project);
}

void StartMenuWindow::onProjectOpened(Core::Project *project)
{
    emit projectReady(project);
}

void StartMenuWindow::onProjectOpenFailed(const QString &errorMessage)
{
    QMessageBox::critical(this, tr("Failed to Open Project"), errorMessage);
}

} // namespace UI
