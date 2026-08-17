/****************************************************************************
** Meta object code from reading C++ file 'DesignView.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/editor/DesignView.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'DesignView.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN2UI10DesignViewE_t {};
} // unnamed namespace

template <> constexpr inline auto UI::DesignView::qt_create_metaobjectdata<qt_meta_tag_ZN2UI10DesignViewE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "UI::DesignView",
        "mouseMovedOnScene",
        "",
        "QPointF",
        "scenePos",
        "zoomPercentChanged",
        "percent",
        "placementRequested",
        "placementCancelled",
        "contextMenuRequested",
        "QPoint",
        "globalPos",
        "componentDoubleClicked",
        "PlaceholderComponentItem*",
        "item",
        "wireCreated",
        "WireItem*",
        "wire",
        "itemInteractionCheckpointRequested",
        "zoomIn",
        "zoomOut",
        "resetZoom",
        "setZoomPercent",
        "panBy",
        "dx",
        "dy",
        "fitToRect",
        "QRectF",
        "sceneRect"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'mouseMovedOnScene'
        QtMocHelpers::SignalData<void(const QPointF &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'zoomPercentChanged'
        QtMocHelpers::SignalData<void(double)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Signal 'placementRequested'
        QtMocHelpers::SignalData<void(const QPointF &)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'placementCancelled'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'contextMenuRequested'
        QtMocHelpers::SignalData<void(const QPoint &)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 10, 11 },
        }}),
        // Signal 'componentDoubleClicked'
        QtMocHelpers::SignalData<void(PlaceholderComponentItem *)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 13, 14 },
        }}),
        // Signal 'wireCreated'
        QtMocHelpers::SignalData<void(WireItem *)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 16, 17 },
        }}),
        // Signal 'itemInteractionCheckpointRequested'
        QtMocHelpers::SignalData<void()>(18, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'zoomIn'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'zoomOut'
        QtMocHelpers::SlotData<void()>(20, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'resetZoom'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setZoomPercent'
        QtMocHelpers::SlotData<void(double)>(22, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 6 },
        }}),
        // Slot 'panBy'
        QtMocHelpers::SlotData<void(int, int)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 24 }, { QMetaType::Int, 25 },
        }}),
        // Slot 'fitToRect'
        QtMocHelpers::SlotData<void(const QRectF &)>(26, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 27, 28 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<DesignView, qt_meta_tag_ZN2UI10DesignViewE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject UI::DesignView::staticMetaObject = { {
    QMetaObject::SuperData::link<QGraphicsView::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN2UI10DesignViewE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN2UI10DesignViewE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN2UI10DesignViewE_t>.metaTypes,
    nullptr
} };

void UI::DesignView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<DesignView *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->mouseMovedOnScene((*reinterpret_cast<std::add_pointer_t<QPointF>>(_a[1]))); break;
        case 1: _t->zoomPercentChanged((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 2: _t->placementRequested((*reinterpret_cast<std::add_pointer_t<QPointF>>(_a[1]))); break;
        case 3: _t->placementCancelled(); break;
        case 4: _t->contextMenuRequested((*reinterpret_cast<std::add_pointer_t<QPoint>>(_a[1]))); break;
        case 5: _t->componentDoubleClicked((*reinterpret_cast<std::add_pointer_t<PlaceholderComponentItem*>>(_a[1]))); break;
        case 6: _t->wireCreated((*reinterpret_cast<std::add_pointer_t<WireItem*>>(_a[1]))); break;
        case 7: _t->itemInteractionCheckpointRequested(); break;
        case 8: _t->zoomIn(); break;
        case 9: _t->zoomOut(); break;
        case 10: _t->resetZoom(); break;
        case 11: _t->setZoomPercent((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 12: _t->panBy((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 13: _t->fitToRect((*reinterpret_cast<std::add_pointer_t<QRectF>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)(const QPointF & )>(_a, &DesignView::mouseMovedOnScene, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)(double )>(_a, &DesignView::zoomPercentChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)(const QPointF & )>(_a, &DesignView::placementRequested, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)()>(_a, &DesignView::placementCancelled, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)(const QPoint & )>(_a, &DesignView::contextMenuRequested, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)(PlaceholderComponentItem * )>(_a, &DesignView::componentDoubleClicked, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)(WireItem * )>(_a, &DesignView::wireCreated, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (DesignView::*)()>(_a, &DesignView::itemInteractionCheckpointRequested, 7))
            return;
    }
}

const QMetaObject *UI::DesignView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *UI::DesignView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN2UI10DesignViewE_t>.strings))
        return static_cast<void*>(this);
    return QGraphicsView::qt_metacast(_clname);
}

int UI::DesignView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QGraphicsView::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void UI::DesignView::mouseMovedOnScene(const QPointF & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void UI::DesignView::zoomPercentChanged(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void UI::DesignView::placementRequested(const QPointF & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void UI::DesignView::placementCancelled()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void UI::DesignView::contextMenuRequested(const QPoint & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void UI::DesignView::componentDoubleClicked(PlaceholderComponentItem * _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void UI::DesignView::wireCreated(WireItem * _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void UI::DesignView::itemInteractionCheckpointRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}
QT_WARNING_POP
