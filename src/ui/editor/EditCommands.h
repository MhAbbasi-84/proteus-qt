#pragma once

#include <QUndoCommand>
#include <QVector>
#include <QPointF>
#include <QMap>
#include <QString>

#include "core/ComponentCatalog.h"

namespace UI {

class DesignScene;
class PlaceholderComponentItem;

// یک «عکس‌فوری» کامل از یک قطعه (تعریف کاتالوگ + موقعیت + مقادیر ویژگی‌های
// الکتریکی) که برای کپی/برش/چسباندن قطعات استفاده می‌شود؛ چون این‌ها فقط
// داده‌اند (نه اشاره‌گر به آیتم زنده‌ی صحنه)، در کلیپ‌بورد داخلی برنامه هم
// قابل نگه‌داری‌اند.
struct ComponentSnapshot {
    Core::ComponentDefinition definition;
    QPointF                   pos;
    QMap<QString, double>     propertyValues;
};

// دستور Undo/Redo برای افزودن یک یا چند قطعه به صحنه (استفاده در Paste).
// اولین بار که فراخوانی می‌شود (redo)، آیتم‌های واقعی صحنه از روی
// snapshot ها ساخته می‌شوند؛ در undo، همان آیتم‌ها از صحنه حذف (ولی نگه
// داشته) می‌شوند تا در صورت redo مجدد دوباره اضافه شوند.
class AddComponentsCommand : public QUndoCommand
{
public:
    AddComponentsCommand(DesignScene *scene,
                          const QVector<ComponentSnapshot> &snapshots,
                          const QString &actionLabel = QString(),
                          QUndoCommand *parent = nullptr);
    ~AddComponentsCommand() override;

    void undo() override;
    void redo() override;

private:
    DesignScene *m_scene;
    QVector<ComponentSnapshot> m_snapshots;
    QVector<PlaceholderComponentItem *> m_items;
    bool m_itemsCreated = false;
    bool m_ownsItems    = false; // true وقتی آیتم‌ها الان بیرون از صحنه‌اند و مالکیت‌شان با این دستور است
};

// دستور Undo/Redo برای حذف یک یا چند قطعه‌ی موجود در صحنه (استفاده در
// Delete و Cut). آیتم‌ها از قبل در صحنه وجود دارند؛ این دستور فقط
// حذف/بازگردانی آن‌ها را مدیریت می‌کند (بدون کپی/بازسازی).
class RemoveComponentsCommand : public QUndoCommand
{
public:
    RemoveComponentsCommand(DesignScene *scene,
                             const QVector<PlaceholderComponentItem *> &items,
                             QUndoCommand *parent = nullptr);
    ~RemoveComponentsCommand() override;

    void undo() override;
    void redo() override;

private:
    DesignScene *m_scene;
    QVector<PlaceholderComponentItem *> m_items;
    bool m_ownsItems = false; // true وقتی آیتم‌ها الان بیرون از صحنه‌اند
};

} // namespace UI
