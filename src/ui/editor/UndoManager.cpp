#include "UndoManager.h"

namespace UI {

void UndoManager::pushSnapshot(const QJsonObject &snapshot)
{
    m_undoStack.append(snapshot);
    while (m_undoStack.size() > kMaxHistory)
        m_undoStack.removeFirst();

    // هر تغییر جدید، مسیر Redoی قبلی را بی‌معنا می‌کند
    m_redoStack.clear();
}

QJsonObject UndoManager::undo(const QJsonObject &currentSnapshot)
{
    if (m_undoStack.isEmpty())
        return currentSnapshot;

    m_redoStack.append(currentSnapshot);
    while (m_redoStack.size() > kMaxHistory)
        m_redoStack.removeFirst();

    return m_undoStack.takeLast();
}

QJsonObject UndoManager::redo(const QJsonObject &currentSnapshot)
{
    if (m_redoStack.isEmpty())
        return currentSnapshot;

    m_undoStack.append(currentSnapshot);
    while (m_undoStack.size() > kMaxHistory)
        m_undoStack.removeFirst();

    return m_redoStack.takeLast();
}

void UndoManager::clear()
{
    m_undoStack.clear();
    m_redoStack.clear();
}

} // namespace UI
