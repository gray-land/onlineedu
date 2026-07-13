/****************************************************************************
** Meta object code from reading C++ file 'admin_dialog.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../module_admin/admin_dialog.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'admin_dialog.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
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
struct qt_meta_tag_ZN11AdminDialogE_t {};
} // unnamed namespace

template <> constexpr inline auto AdminDialog::qt_create_metaobjectdata<qt_meta_tag_ZN11AdminDialogE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "AdminDialog",
        "on_addUserBtn_clicked",
        "",
        "on_disableUserBtn_clicked",
        "on_resetPwdBtn_clicked",
        "on_deleteUserBtn_clicked",
        "on_refreshUserBtn_clicked",
        "on_approveCourseBtn_clicked",
        "on_rejectCourseBtn_clicked",
        "on_deleteCourseBtn_clicked",
        "on_refreshCourseBtn_clicked",
        "on_viewLiveBtn_clicked",
        "on_viewRecordBtn_clicked",
        "on_deleteDanmuBtn_clicked",
        "on_refreshDanmuBtn_clicked",
        "on_addSensitiveBtn_clicked",
        "on_deleteSensitiveBtn_clicked",
        "on_refreshSensitiveBtn_clicked",
        "on_refreshStatsBtn_clicked",
        "on_refreshDbBtn_clicked"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'on_addUserBtn_clicked'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_disableUserBtn_clicked'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_resetPwdBtn_clicked'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_deleteUserBtn_clicked'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshUserBtn_clicked'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_approveCourseBtn_clicked'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_rejectCourseBtn_clicked'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_deleteCourseBtn_clicked'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshCourseBtn_clicked'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_viewLiveBtn_clicked'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_viewRecordBtn_clicked'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_deleteDanmuBtn_clicked'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshDanmuBtn_clicked'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_addSensitiveBtn_clicked'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_deleteSensitiveBtn_clicked'
        QtMocHelpers::SlotData<void()>(16, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshSensitiveBtn_clicked'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshStatsBtn_clicked'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_refreshDbBtn_clicked'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<AdminDialog, qt_meta_tag_ZN11AdminDialogE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject AdminDialog::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11AdminDialogE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11AdminDialogE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN11AdminDialogE_t>.metaTypes,
    nullptr
} };

void AdminDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<AdminDialog *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->on_addUserBtn_clicked(); break;
        case 1: _t->on_disableUserBtn_clicked(); break;
        case 2: _t->on_resetPwdBtn_clicked(); break;
        case 3: _t->on_deleteUserBtn_clicked(); break;
        case 4: _t->on_refreshUserBtn_clicked(); break;
        case 5: _t->on_approveCourseBtn_clicked(); break;
        case 6: _t->on_rejectCourseBtn_clicked(); break;
        case 7: _t->on_deleteCourseBtn_clicked(); break;
        case 8: _t->on_refreshCourseBtn_clicked(); break;
        case 9: _t->on_viewLiveBtn_clicked(); break;
        case 10: _t->on_viewRecordBtn_clicked(); break;
        case 11: _t->on_deleteDanmuBtn_clicked(); break;
        case 12: _t->on_refreshDanmuBtn_clicked(); break;
        case 13: _t->on_addSensitiveBtn_clicked(); break;
        case 14: _t->on_deleteSensitiveBtn_clicked(); break;
        case 15: _t->on_refreshSensitiveBtn_clicked(); break;
        case 16: _t->on_refreshStatsBtn_clicked(); break;
        case 17: _t->on_refreshDbBtn_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *AdminDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AdminDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11AdminDialogE_t>.strings))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int AdminDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 18)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 18;
    }
    return _id;
}
QT_WARNING_POP
