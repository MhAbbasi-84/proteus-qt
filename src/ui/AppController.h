#pragma once

#include <QObject>

namespace Core {
class Project;
class ProjectManager;
class RecentProjectsManager;
}

namespace UI {

class StartMenuWindow;
class MainEditorWindow;

// نقطه‌ی مرکزی هماهنگی برنامه: منوی آغازین را نمایش می‌دهد و پس از
// آماده شدن پروژه (ایجاد/باز شدن)، محیط طراحی را باز می‌کند. همچنین
// امکان بازگشت از محیط طراحی به منوی آغازین (پروژه جدید/باز کردن
// پروژه‌ی دیگر) را فراهم می‌کند.
class AppController : public QObject
{
    Q_OBJECT
public:
    explicit AppController(QObject *parent = nullptr);

    void start();

private slots:
    void showStartMenu();
    void onProjectReady(Core::Project *project);

private:
    Core::RecentProjectsManager *m_recentManager  = nullptr;
    Core::ProjectManager        *m_projectManager = nullptr;

    StartMenuWindow  *m_startMenuWindow = nullptr;
    MainEditorWindow *m_editorWindow    = nullptr;
};

} // namespace UI
