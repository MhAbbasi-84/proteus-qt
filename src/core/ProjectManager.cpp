#include "ProjectManager.h"
#include "RecentProjectsManager.h"

namespace Core {

ProjectManager::ProjectManager(RecentProjectsManager *recentManager, QObject *parent)
    : QObject(parent)
    , m_recentManager(recentManager)
{
}

ProjectManager::~ProjectManager()
{
    delete m_currentProject;
}

Project *ProjectManager::createNewProject(const QString &name, const PageSize &pageSize)
{
    auto *project = new Project();
    project->setName(name);
    project->setPageSize(pageSize);

    setCurrentProject(project);
    emit projectCreated(project);
    return project;
}

bool ProjectManager::openProject(const QString &filePath)
{
    QString error;
    Project *project = Project::loadFromFile(filePath, &error);

    if (!project) {
        emit projectOpenFailed(error);
        return false;
    }

    setCurrentProject(project);

    if (m_recentManager)
        m_recentManager->addRecentProject(filePath);

    emit projectOpened(project);
    return true;
}

void ProjectManager::setCurrentProject(Project *project)
{
    if (m_currentProject != project) {
        delete m_currentProject;
        m_currentProject = project;
    }
}

} // namespace Core
