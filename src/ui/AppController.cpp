#include "AppController.h"

#include "core/ProjectManager.h"
#include "core/RecentProjectsManager.h"
#include "startmenu/StartMenuWindow.h"
#include "editor/MainEditorWindow.h"

#include <QApplication>

namespace UI {

AppController::AppController(QObject *parent)
    : QObject(parent)
{
    m_recentManager  = new Core::RecentProjectsManager(this);
    m_projectManager = new Core::ProjectManager(m_recentManager, this);
}

void AppController::start()
{
    showStartMenu();
}

void AppController::showStartMenu()
{
    if (!m_startMenuWindow) {
        m_startMenuWindow = new StartMenuWindow(m_projectManager, m_recentManager);
        m_startMenuWindow->setAttribute(Qt::WA_DeleteOnClose);

        connect(m_startMenuWindow, &StartMenuWindow::projectReady,
                this, &AppController::onProjectReady);
        connect(m_startMenuWindow, &QObject::destroyed, this, [this]() {
            m_startMenuWindow = nullptr;
        });
    }

    if (m_editorWindow)
        m_editorWindow->hide();

    m_startMenuWindow->show();
    m_startMenuWindow->raise();
    m_startMenuWindow->activateWindow();
}

void AppController::onProjectReady(Core::Project *project)
{
    if (!m_editorWindow) {
        m_editorWindow = new MainEditorWindow(project);
        m_editorWindow->setAttribute(Qt::WA_DeleteOnClose);

        connect(m_editorWindow, &MainEditorWindow::newProjectRequested,
                this, &AppController::showStartMenu);
        connect(m_editorWindow, &MainEditorWindow::openProjectRequested,
                this, &AppController::showStartMenu);
        connect(m_editorWindow, &MainEditorWindow::projectSaved,
                m_recentManager, &Core::RecentProjectsManager::addRecentProject);

        connect(m_editorWindow, &QObject::destroyed, this, [this]() {
            m_editorWindow = nullptr;
            QApplication::quit();
        });
    } else {
        m_editorWindow->loadProject(project);
    }

    if (m_startMenuWindow)
        m_startMenuWindow->hide();

    m_editorWindow->show();
    m_editorWindow->raise();
    m_editorWindow->activateWindow();
}

} // namespace UI
