#pragma once

#include <QJsonObject>
#include <QList>

namespace UI {

// مدیریت Undo/Redo با ساده‌ترین و مطمئن‌ترین الگوریتم ممکن: پیش از
// هر تغییر ساختاری (اضافه/حذف/جابجایی/چرخش/ویرایش ویژگی) یک تصویر
// کامل (Snapshot) از وضعیت فعلی شماتیک (همان JSON سریالایز پروژه)
// در پشته‌ی Undo ذخیره می‌شود. هر تغییر جدید، پشته‌ی Redo را باطل
// می‌کند (رفتار استاندارد اکثر ویرایشگرها).
//
// تعداد Snapshotها محدود به kMaxHistory نگه داشته می‌شود تا مصرف
// حافظه در پروژه‌های طولانی از کنترل خارج نشود؛ طبق سند این «تعداد
// زیاد» باید باشد، نه نامحدود.
class UndoManager
{
public:
    UndoManager() = default;

    // پیش از اعمال یک تغییر ساختاری فراخوانی شود؛ snapshot باید وضعیت
    // "قبل از تغییر" باشد
    void pushSnapshot(const QJsonObject &snapshot);

    bool canUndo() const { return !m_undoStack.isEmpty(); }
    bool canRedo() const { return !m_redoStack.isEmpty(); }

    // currentSnapshot وضعیت فعلی (قبل از خود عمل Undo/Redo) است، تا
    // برای عملگر مقابل نگه داشته شود. مقدار بازگشتی، وضعیتی است که
    // باید روی صحنه اعمال شود.
    QJsonObject undo(const QJsonObject &currentSnapshot);
    QJsonObject redo(const QJsonObject &currentSnapshot);

    void clear();

private:
    static constexpr int kMaxHistory = 50;

    QList<QJsonObject> m_undoStack;
    QList<QJsonObject> m_redoStack;
};

} // namespace UI
