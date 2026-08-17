#include "RecentProjectsManager.h"

#include <QSettings>
#include <QFileInfo>

namespace {
constexpr auto kSettingsGroup = "RecentProjects";
constexpr auto kSettingsKey   = "paths";
}

namespace Core {

RecentProjectsManager::RecentProjectsManager(QObject *parent)
    : QObject(parent)
{
    load();
}

QStringList RecentProjectsManager::recentProjectPaths() const
{
    return m_recentPaths;
}

void RecentProjectsManager::addRecentProject(const QString &filePath)
{
    const QFileInfo info(filePath);
    if (!info.exists())
        return;

    const QString absolutePath = info.absoluteFilePath();

    m_recentPaths.removeAll(absolutePath);
    m_recentPaths.prepend(absolutePath);

    while (m_recentPaths.size() > MaxRecentProjects)
        m_recentPaths.removeLast();

    save();
    emit recentProjectsChanged();
}

void RecentProjectsManager::removeRecentProject(const QString &filePath)
{
    if (m_recentPaths.removeAll(filePath) > 0) {
        save();
        emit recentProjectsChanged();
    }
}

void RecentProjectsManager::clearRecentProjects()
{
    m_recentPaths.clear();
    save();
    emit recentProjectsChanged();
}

void RecentProjectsManager::load()
{
    QSettings settings;
    settings.beginGroup(kSettingsGroup);
    m_recentPaths = settings.value(kSettingsKey).toStringList();
    settings.endGroup();

    // حذف مسیرهایی که دیگر روی دیسک وجود ندارند
    QStringList valid;
    valid.reserve(m_recentPaths.size());
    for (const QString &path : std::as_const(m_recentPaths)) {
        if (QFileInfo::exists(path))
            valid << path;
    }
    m_recentPaths = valid;
}

void RecentProjectsManager::save()
{
    QSettings settings;
    settings.beginGroup(kSettingsGroup);
    settings.setValue(kSettingsKey, m_recentPaths);
    settings.endGroup();
}

} // namespace Core
