#include "Project.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCoreApplication>

namespace Core {

Project::Project()
{
    m_createdAt = QDateTime::currentDateTime();
}

bool Project::saveToFile(const QString &path)
{
    QJsonObject root;
    root["name"]            = m_name;
    root["pageSizeType"]    = static_cast<int>(m_pageSize.type);
    root["pageOrientation"] = static_cast<int>(m_pageSize.orientation);
    root["customWidthMm"]   = m_pageSize.customWidthMm;
    root["customHeightMm"]  = m_pageSize.customHeightMm;
    root["createdAt"]       = m_createdAt.toString(Qt::ISODate);
    root["schematic"]       = m_schematicData;

    QJsonDocument doc(root);

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    m_filePath = path;
    m_modified = false;
    return true;
}

Project *Project::loadFromFile(const QString &path, QString *errorMessage)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        if (errorMessage)
            *errorMessage = QCoreApplication::translate(
                "Project", "امکان باز کردن فایل وجود ندارد:\n%1").arg(path);
        return nullptr;
    }

    const QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        if (errorMessage)
            *errorMessage = QCoreApplication::translate(
                "Project", "خطا در خواندن فایل پروژه:\n%1").arg(parseError.errorString());
        return nullptr;
    }

    const QJsonObject root = doc.object();

    auto *project = new Project();
    project->m_name     = root.value("name").toString();
    project->m_filePath = path;

    PageSize ps;
    ps.type            = static_cast<PageSizeType>(root.value("pageSizeType").toInt());
    ps.orientation      = static_cast<PageOrientation>(root.value("pageOrientation").toInt());
    ps.customWidthMm   = root.value("customWidthMm").toDouble(297.0);
    ps.customHeightMm  = root.value("customHeightMm").toDouble(210.0);
    project->m_pageSize = ps;

    project->m_createdAt = QDateTime::fromString(root.value("createdAt").toString(), Qt::ISODate);
    project->m_modified  = false;
    project->m_schematicData = root.value("schematic").toObject();

    return project;
}

} // namespace Core
