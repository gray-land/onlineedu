/****************************************************************************
** Meta object code from reading C++ file 'media_stream.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../media_stream/media_stream.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'media_stream.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN11MediaStreamE_t {};
} // unnamed namespace

template <> constexpr inline auto MediaStream::qt_create_metaobjectdata<qt_meta_tag_ZN11MediaStreamE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "MediaStream",
        "deviceStateChanged",
        "",
        "DeviceState",
        "state",
        "deviceName",
        "pushStateChanged",
        "PushState",
        "recordStateChanged",
        "RecordState",
        "errorOccurred",
        "ErrorCode",
        "code",
        "message",
        "statsUpdated",
        "Stats",
        "stats",
        "onVideoFrameAvailable",
        "onAudioFrameAvailable",
        "onScreenFrameAvailable",
        "onVideoEncoded",
        "packet",
        "onAudioEncoded"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'deviceStateChanged'
        QtMocHelpers::SignalData<void(enum DeviceState, const QString &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { QMetaType::QString, 5 },
        }}),
        // Signal 'pushStateChanged'
        QtMocHelpers::SignalData<void(enum PushState)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 7, 4 },
        }}),
        // Signal 'recordStateChanged'
        QtMocHelpers::SignalData<void(enum RecordState)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 9, 4 },
        }}),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(enum ErrorCode, const QString &)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 11, 12 }, { QMetaType::QString, 13 },
        }}),
        // Signal 'statsUpdated'
        QtMocHelpers::SignalData<void(const Stats &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 15, 16 },
        }}),
        // Slot 'onVideoFrameAvailable'
        QtMocHelpers::SlotData<void()>(17, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAudioFrameAvailable'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onScreenFrameAvailable'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onVideoEncoded'
        QtMocHelpers::SlotData<void(void *)>(20, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::VoidStar, 21 },
        }}),
        // Slot 'onAudioEncoded'
        QtMocHelpers::SlotData<void(void *)>(22, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::VoidStar, 21 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<MediaStream, qt_meta_tag_ZN11MediaStreamE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject MediaStream::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11MediaStreamE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11MediaStreamE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN11MediaStreamE_t>.metaTypes,
    nullptr
} };

void MediaStream::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MediaStream *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->deviceStateChanged((*reinterpret_cast<std::add_pointer_t<enum DeviceState>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 1: _t->pushStateChanged((*reinterpret_cast<std::add_pointer_t<enum PushState>>(_a[1]))); break;
        case 2: _t->recordStateChanged((*reinterpret_cast<std::add_pointer_t<enum RecordState>>(_a[1]))); break;
        case 3: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<enum ErrorCode>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 4: _t->statsUpdated((*reinterpret_cast<std::add_pointer_t<Stats>>(_a[1]))); break;
        case 5: _t->onVideoFrameAvailable(); break;
        case 6: _t->onAudioFrameAvailable(); break;
        case 7: _t->onScreenFrameAvailable(); break;
        case 8: _t->onVideoEncoded((*reinterpret_cast<std::add_pointer_t<void*>>(_a[1]))); break;
        case 9: _t->onAudioEncoded((*reinterpret_cast<std::add_pointer_t<void*>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (MediaStream::*)(DeviceState , const QString & )>(_a, &MediaStream::deviceStateChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (MediaStream::*)(PushState )>(_a, &MediaStream::pushStateChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (MediaStream::*)(RecordState )>(_a, &MediaStream::recordStateChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (MediaStream::*)(ErrorCode , const QString & )>(_a, &MediaStream::errorOccurred, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (MediaStream::*)(const Stats & )>(_a, &MediaStream::statsUpdated, 4))
            return;
    }
}

const QMetaObject *MediaStream::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MediaStream::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN11MediaStreamE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int MediaStream::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void MediaStream::deviceStateChanged(DeviceState _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2);
}

// SIGNAL 1
void MediaStream::pushStateChanged(PushState _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void MediaStream::recordStateChanged(RecordState _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void MediaStream::errorOccurred(ErrorCode _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2);
}

// SIGNAL 4
void MediaStream::statsUpdated(const Stats & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}
QT_WARNING_POP
