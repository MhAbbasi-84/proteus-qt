#pragma once

#include <QWidget>

class QListWidget;
class QListWidgetItem;
class QPoint;

namespace Core {
class RecentProjectsManager;
}

namespace UI {

// ویجت نمایش لیست پروژه‌های اخیر در منوی آغازین.
// با دابل‌کلیک روی هر آیتم، سیگنال projectOpenRequested ارسال می‌شود.
class RecentProjectsListWidget : public QWidget
{
    Q_OBJECT
public:
    explicit RecentProjectsListWidget(Core::RecentProjectsManager *recentManager,
                                       QWidget *parent = nullptr);

signals:
    void projectOpenRequested(const QString &filePath);

private slots:
    void refresh();
    void onItemDoubleClicked(QListWidgetItem *item);
    void showContextMenu(const QPoint &pos);

private:
    void setupUi();

    Core::RecentProjectsManager *m_recentManager = nullptr;
    QListWidget *m_listWidget = nullptr;
};

} // namespace UI
