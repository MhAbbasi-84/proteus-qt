/****************************************************************************
** Meta object code from reading C++ file 'MainEditorWindow.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/editor/MainEditorWindow.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'MainEditorWindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN2UI16MainEditorWindowE_t {};
} // unnamed namespace

template <> constexpr inline auto UI::MainEditorWindow::qt_create_metaobjectdata<qt_meta_tag_ZN2UI16MainEditorWindowE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "UI::MainEditorWindow",
        "newProjectRequested",
        "",
        "openProjectRequested",
        "projectSaved",
        "filePath",
        "onMouseMovedOnScene",
        "QPointF",
        "scenePos",
        "onZoomPercentChanged",
        "percent",
        "onComponentArmed",
        "Core::ComponentDefinition",
        "definition",
        "onPlacementRequested",
        "onPlacementCancelled",
        "onSaveProject",
        "onSelectorToolClicked",
        "onCanvasContextMenuRequested",
        "QPoint",
        "globalPos",
        "onComponentPropertiesRequested",
        "PlaceholderComponentItem*",
        "item",
        "onSelectionChanged",
        "onWireCreated",
        "WireItem*",
        "wire",
        "onUndo",
        "onRedo",
        "onSaveProjectAs",
        "onExportImage",
        "onItemInteractionCheckpoint"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'newProjectRequested'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'openProjectRequested'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'projectSaved'
        QtMocHelpers::SignalData<void(const QString &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Slot 'onMouseMovedOnScene'
        QtMocHelpers::SlotData<void(const QPointF &)>(6, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 7, 8 },
        }}),
        // Slot 'onZoomPercentChanged'
        QtMocHelpers::SlotData<void(double)>(9, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Double, 10 },
        }}),
        // Slot 'onComponentArmed'
        QtMocHelpers::SlotData<void(const Core::ComponentDefinition &)>(11, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 12, 13 },
        }}),
        // Slot 'onPlacementRequested'
        QtMocHelpers::SlotData<void(const QPointF &)>(14, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 7, 8 },
        }}),
        // Slot 'onPlacementCancelled'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSaveProject'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSelectorToolClicked'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onCanvasContextMenuRequested'
        QtMocHelpers::SlotData<void(const QPoint &)>(18, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 19, 20 },
        }}),
        // Slot 'onComponentPropertiesRequested'
        QtMocHelpers::SlotData<void(PlaceholderComponentItem *)>(21, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 22, 23 },
        }}),
        // Slot 'onSelectionChanged'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onWireCreated'
        QtMocHelpers::SlotData<void(WireItem *)>(25, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 26, 27 },
        }}),
        // Slot 'onUndo'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onRedo'
        QtMocHelpers::SlotData<void()>(29, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSaveProjectAs'
        QtMocHelpers::SlotData<void()>(30, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onExportImage'
        QtMocHelpers::SlotData<void()>(31, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onItemInteractionCheckpoint'
        QtMocHelpers::SlotData<void()>(32, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<MainEditorWindow, qt_meta_tag_ZN2UI16MainEditorWindowE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject UI::MainEditorWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN2UI16MainEditorWindowE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN2UI16MainEditorWindowE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN2UI16MainEditorWindowE_t>.metaTypes,
    nullptr
} };

void UI::MainEditorWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MainEditorWindow *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->newProjectRequested(); break;
        case 1: _t->openProjectRequested(); break;
        case 2: _t->projectSaved((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->onMouseMovedOnScene((*reinterpret_cast<std::add_pointer_t<QPointF>>(_a[1]))); break;
        case 4: _t->onZoomPercentChanged((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 5: _t->onComponentArmed((*reinterpret_cast<std::add_pointer_t<Core::ComponentDefinition>>(_a[1]))); break;
        case 6: _t->onPlacementRequested((*reinterpret_cast<std::add_pointer_t<QPointF>>(_a[1]))); break;
        case 7: _t->onPlacementCancelled(); break;
        case 8: _t->onSaveProject(); break;
        case 9: _t->onSelectorToolClicked(); break;
        case 10: _t->onCanvasContextMenuRequested((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1]))); break;
        case 11: _t->onComponentPropertiesRequested((*reinterpret_cast<std::add_pointer_t<PlaceholderComponentItem*>>(_a[1]))); break;
        case 12: _t->onSelectionChanged(); break;
        case 13: _t->onWireCreated((*reinterpret_cast<std::add_pointer_t<WireItem*>>(_a[1]))); break;
        case 14: _t->onUndo(); break;
        case 15: _t->onRedo(); break;
        case 16: _t->onSaveProjectAs(); break;
        case 17: _t->onExportImage(); break;
        case 18: _t->onItemInteractionCheckpoint(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (MainEditorWindow::*)()>(_a, &MainEditorWindow::newProjectRequested, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (MainEditorWindow::*)()>(_a, &MainEditorWindow::openProjectRequested, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (MainEditorWindow::*)(const QString & )>(_a, &MainEditorWindow::projectSaved, 2))
            return;
    }
}

const QMetaObject *UI::MainEditorWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *UI::MainEditorWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN2UI16MainEditorWindowE_t>.strings))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int UI::MainEditorWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 19)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 19)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 19;
    }
    return _id;
}

// SIGNAL 0
void UI::MainEditorWindow::newProjectRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void UI::MainEditorWindow::openProjectRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void UI::MainEditorWindow::projectSaved(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}
QT_WARNING_POP
