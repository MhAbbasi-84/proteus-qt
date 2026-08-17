#pragma once

#include <QObject>
#include <QStringList>

namespace Core {

// مدیریت لیست پروژه‌های اخیر (ذخیره‌سازی پایدار با QSettings)
class RecentProjectsManager : public QObject
{
    Q_OBJECT
public:
    explicit RecentProjectsManager(QObject *parent = nullptr);

    QStringList recentProjectPaths() const;

    void addRecentProject(const QString &filePath);
    void removeRecentProject(const QString &filePath);
    void clearRecentProjects();

    static constexpr int MaxRecentProjects = 10;

signals:
    void recentProjectsChanged();

private:
    void load();
    void save();

    QStringList m_recentPaths;
};

} // namespace Core
