#pragma once

#include <QMainWindow>

namespace Core {
class ProjectManager;
class RecentProjectsManager;
class Project;
}

namespace UI {

class RecentProjectsListWidget;

// پنجره‌ی اصلی منوی آغازین برنامه.
// شامل دکمه‌های «پروژه جدید» و «باز کردن پروژه» و لیست پروژه‌های اخیر.
// پس از انتخاب موفق پروژه، سیگنال projectReady ارسال می‌شود تا لایه‌ی
// بالاتر (main.cpp یا یک StartupController) بتواند پنجره‌ی اصلی
// طراحی/شبیه‌سازی را باز کند.
class StartMenuWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit StartMenuWindow(Core::ProjectManager *projectManager,
                              Core::RecentProjectsManager *recentManager,
                              QWidget *parent = nullptr);

signals:
    void projectReady(Core::Project *project);

private slots:
    void onNewProjectClicked();
    void onOpenProjectClicked();
    void onOpenRecentRequested(const QString &filePath);

    void onProjectCreated(Core::Project *project);
    void onProjectOpened(Core::Project *project);
    void onProjectOpenFailed(const QString &errorMessage);

private:
    void setupUi();

    Core::ProjectManager         *m_projectManager = nullptr;
    Core::RecentProjectsManager  *m_recentManager   = nullptr;
    RecentProjectsListWidget     *m_recentListWidget = nullptr;
};

} // namespace UI
