#include "EditCommands.h"
#include "DesignScene.h"
#include "PlaceholderComponentItem.h"

#include <QObject>
#include <utility>

namespace UI {

// ------------------------------------------------------------------
// AddComponentsCommand
// ------------------------------------------------------------------

AddComponentsCommand::AddComponentsCommand(DesignScene *scene,
                                            const QVector<ComponentSnapshot> &snapshots,
                                            const QString &actionLabel,
                                            QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_scene(scene)
    , m_snapshots(snapshots)
{
    if (!actionLabel.isEmpty()) {
        setText(actionLabel);
    } else {
        setText(snapshots.size() == 1
                    ? QObject::tr("Paste Component")
                    : QObject::tr("Paste %1 Components").arg(snapshots.size()));
    }
}

AddComponentsCommand::~AddComponentsCommand()
{
    // اگر در لحظه‌ی نابودی این دستور، آیتم‌ها بیرون از صحنه هستند (یعنی آخرین
    // عمل روی آن‌ها undo بوده)، مالکیت‌شان با ماست و باید حذف شوند؛ در غیر
    // این صورت آیتم‌ها داخل صحنه‌اند و خود صحنه مسئول حذف‌شان است.
    if (m_ownsItems) {
        qDeleteAll(m_items);
    }
}

void AddComponentsCommand::redo()
{
    if (!m_scene)
        return;

    if (!m_itemsCreated) {
        m_items.reserve(m_snapshots.size());
        for (const ComponentSnapshot &snap : m_snapshots) {
            auto *item = new PlaceholderComponentItem(snap.definition);
            item->setPos(snap.pos);
            item->setPropertyValues(snap.propertyValues);
            m_items.append(item);
        }
        m_itemsCreated = true;
    }

    m_scene->clearSelection();
    for (auto *item : std::as_const(m_items)) {
        m_scene->addItem(item);
        item->setSelected(true);
    }
    m_ownsItems = false;
}

void AddComponentsCommand::undo()
{
    if (!m_scene)
        return;

    for (auto *item : std::as_const(m_items))
        m_scene->removeItem(item);
    m_ownsItems = true;
}

// ------------------------------------------------------------------
// RemoveComponentsCommand
// ------------------------------------------------------------------

RemoveComponentsCommand::RemoveComponentsCommand(DesignScene *scene,
                                                  const QVector<PlaceholderComponentItem *> &items,
                                                  QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_scene(scene)
    , m_items(items)
{
    setText(items.size() == 1
                ? QObject::tr("Delete Component")
                : QObject::tr("Delete %1 Components").arg(items.size()));
}

RemoveComponentsCommand::~RemoveComponentsCommand()
{
    if (m_ownsItems)
        qDeleteAll(m_items);
}

void RemoveComponentsCommand::redo()
{
    if (!m_scene)
        return;

    for (auto *item : std::as_const(m_items))
        m_scene->removeItem(item);
    m_ownsItems = true;
}

void RemoveComponentsCommand::undo()
{
    if (!m_scene)
        return;

    m_scene->clearSelection();
    for (auto *item : std::as_const(m_items)) {
        m_scene->addItem(item);
        item->setSelected(true);
    }
    m_ownsItems = false;
}

} // namespace UI
