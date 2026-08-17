#include "RecentProjectsListWidget.h"
#include "core/RecentProjectsManager.h"

#include <QVBoxLayout>
#include <QListWidget>
#include <QFileInfo>
#include <QMenu>
#include <QLabel>
#include <QStyle>

namespace UI {

RecentProjectsListWidget::RecentProjectsListWidget(Core::RecentProjectsManager *recentManager,
                                                     QWidget *parent)
    : QWidget(parent)
    , m_recentManager(recentManager)
{
    setupUi();

    connect(m_recentManager, &Core::RecentProjectsManager::recentProjectsChanged,
            this, &RecentProjectsListWidget::refresh);

    refresh();
}

void RecentProjectsListWidget::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    auto *title = new QLabel(tr("Recent Projects"), this);
    title->setStyleSheet("font-weight: bold; font-size: 13px;");
    layout->addWidget(title);

    m_listWidget = new QListWidget(this);
    m_listWidget->setAlternatingRowColors(true);
    m_listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    layout->addWidget(m_listWidget);

    connect(m_listWidget, &QListWidget::itemDoubleClicked,
            this, &RecentProjectsListWidget::onItemDoubleClicked);
    connect(m_listWidget, &QListWidget::customContextMenuRequested,
            this, &RecentProjectsListWidget::showContextMenu);
}

void RecentProjectsListWidget::refresh()
{
    m_listWidget->clear();

    const QStringList paths = m_recentManager->recentProjectPaths();

    if (paths.isEmpty()) {
        auto *emptyItem = new QListWidgetItem(tr("(No recent projects)"));
        emptyItem->setFlags(Qt::NoItemFlags);
        m_listWidget->addItem(emptyItem);
        return;
    }

    for (const QString &path : paths) {
        const QFileInfo info(path);
        auto *item = new QListWidgetItem(
            style()->standardIcon(QStyle::SP_FileIcon), info.fileName());
        item->setData(Qt::UserRole, path);
        item->setToolTip(path);
        m_listWidget->addItem(item);
    }
}

void RecentProjectsListWidget::onItemDoubleClicked(QListWidgetItem *item)
{
    if (!item)
        return;

    const QString path = item->data(Qt::UserRole).toString();
    if (!path.isEmpty())
        emit projectOpenRequested(path);
}

void RecentProjectsListWidget::showContextMenu(const QPoint &pos)
{
    QListWidgetItem *item = m_listWidget->itemAt(pos);
    if (!item)
        return;

    const QString path = item->data(Qt::UserRole).toString();
    if (path.isEmpty())
        return;

    QMenu menu(this);
    QAction *openAction = menu.addAction(tr("Open"));
    QAction *removeAction = menu.addAction(tr("Remove from List"));

    QAction *chosen = menu.exec(m_listWidget->viewport()->mapToGlobal(pos));
    if (chosen == openAction) {
        emit projectOpenRequested(path);
    } else if (chosen == removeAction) {
        m_recentManager->removeRecentProject(path);
    }
}

} // namespace UI
