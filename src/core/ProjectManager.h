#pragma once

#include <QObject>

#include "Project.h"

namespace Core {

class RecentProjectsManager;

// مسئول ایجاد، باز کردن و نگهداری پروژه فعلی برنامه.
// نقطه‌ی مرکزی ارتباط بین منوی آغازین و بقیه‌ی بخش‌های برنامه است.
class ProjectManager : public QObject
{
    Q_OBJECT
public:
    explicit ProjectManager(RecentProjectsManager *recentManager, QObject *parent = nullptr);
    ~ProjectManager() override;

    Project *currentProject() const { return m_currentProject; }

    // ایجاد یک پروژه‌ی جدید و خالی با نام و ابعاد صفحه‌ی داده‌شده
    Project *createNewProject(const QString &name, const PageSize &pageSize);

    // باز کردن پروژه از روی فایل؛ در صورت موفقیت true برمی‌گرداند
    bool openProject(const QString &filePath);

signals:
    void projectCreated(Project *project);
    void projectOpened(Project *project);
    void projectOpenFailed(const QString &errorMessage);

private:
    void setCurrentProject(Project *project);

    Project *m_currentProject = nullptr;
    RecentProjectsManager *m_recentManager = nullptr;
};

} // namespace Core
