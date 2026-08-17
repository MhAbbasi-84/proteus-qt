#pragma once

#include <QString>
#include <QDateTime>
#include <QJsonObject>

#include "PageSize.h"

namespace Core {

// کلاس مدل پروژه: نماینده‌ی یک سند طراحی مدار.
// محتوای واقعی شماتیک (قطعات، سیم‌ها، اتصالات) به‌صورت یک QJsonObject
// نامعین (opaque) نگه‌داری می‌شود؛ خودِ این کلاس (که در لایه‌ی core و
// مستقل از Qt Widgets/UI است) از ساختار داخلی آن سر در نمی‌آورد — فقط
// آن را در فایل ذخیره/بازیابی می‌کند. تولید و تفسیر این داده به عهده‌ی
// MainEditorWindow (لایه‌ی UI) است.
class Project
{
public:
    Project();

    QString name() const { return m_name; }
    void setName(const QString &name) { m_name = name; }

    QString filePath() const { return m_filePath; }
    void setFilePath(const QString &path) { m_filePath = path; }

    PageSize pageSize() const { return m_pageSize; }
    void setPageSize(const PageSize &size) { m_pageSize = size; }

    bool isModified() const { return m_modified; }
    void setModified(bool modified) { m_modified = modified; }

    QDateTime createdAt() const { return m_createdAt; }

    bool isSavedOnDisk() const { return !m_filePath.isEmpty(); }

    // داده‌ی خام شماتیک (قطعات/سیم‌ها)؛ فرمت داخلی آن به UI مربوط است
    QJsonObject schematicData() const { return m_schematicData; }
    void setSchematicData(const QJsonObject &data) { m_schematicData = data; }

    // ذخیره پروژه در مسیر مشخص (فرمت JSON، شامل متادیتا + schematicData)
    bool saveToFile(const QString &path);

    // بارگذاری پروژه از فایل. در صورت خطا nullptr برمی‌گرداند و
    // پیام خطا (در صورت غیر nullptr بودن errorMessage) پر می‌شود.
    static Project *loadFromFile(const QString &path, QString *errorMessage = nullptr);

private:
    QString     m_name;
    QString     m_filePath;
    PageSize    m_pageSize;
    bool        m_modified = false;
    QDateTime   m_createdAt;
    QJsonObject m_schematicData;
};

} // namespace Core
