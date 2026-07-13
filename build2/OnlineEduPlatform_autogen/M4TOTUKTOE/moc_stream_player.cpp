/****************************************************************************
** Meta object code from reading C++ file 'stream_player.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../media_stream/stream_player.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'stream_player.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN12StreamPlayerE_t {};
} // unnamed namespace

template <> constexpr inline auto StreamPlayer::qt_create_metaobjectdata<qt_meta_tag_ZN12StreamPlayerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "StreamPlayer",
        "playerStateChanged",
        "",
        "PlayerState",
        "state",
        "playModeChanged",
        "PlayMode",
        "mode",
        "started",
        "paused",
        "stopped",
        "finished",
        "buffering",
        "progress",
        "durationChanged",
        "duration",
        "positionChanged",
        "position",
        "volumeChanged",
        "volume",
        "playbackRateChanged",
        "rate",
        "mutedChanged",
        "muted",
        "errorOccurred",
        "error",
        "networkDisconnected",
        "streamStarted",
        "streamFailed",
        "onMediaStatusChanged",
        "QMediaPlayer::MediaStatus",
        "status",
        "onDurationChanged",
        "onPositionChanged",
        "onErrorOccurred",
        "QMediaPlayer::Error",
        "onPlaybackStateChanged",
        "QMediaPlayer::PlaybackState"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'playerStateChanged'
        QtMocHelpers::SignalData<void(enum PlayerState)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'playModeChanged'
        QtMocHelpers::SignalData<void(enum PlayMode)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 7 },
        }}),
        // Signal 'started'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'paused'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'stopped'
        QtMocHelpers::SignalData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'finished'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'buffering'
        QtMocHelpers::SignalData<void(int)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 13 },
        }}),
        // Signal 'durationChanged'
        QtMocHelpers::SignalData<void(qint64)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 15 },
        }}),
        // Signal 'positionChanged'
        QtMocHelpers::SignalData<void(qint64)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 17 },
        }}),
        // Signal 'volumeChanged'
        QtMocHelpers::SignalData<void(int)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 19 },
        }}),
        // Signal 'playbackRateChanged'
        QtMocHelpers::SignalData<void(qreal)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 21 },
        }}),
        // Signal 'mutedChanged'
        QtMocHelpers::SignalData<void(bool)>(22, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 23 },
        }}),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(const QString &)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 25 },
        }}),
        // Signal 'networkDisconnected'
        QtMocHelpers::SignalData<void()>(26, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'streamStarted'
        QtMocHelpers::SignalData<void()>(27, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'streamFailed'
        QtMocHelpers::SignalData<void()>(28, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'onMediaStatusChanged'
        QtMocHelpers::SlotData<void(QMediaPlayer::MediaStatus)>(29, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 30, 31 },
        }}),
        // Slot 'onDurationChanged'
        QtMocHelpers::SlotData<void(qint64)>(32, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::LongLong, 15 },
        }}),
        // Slot 'onPositionChanged'
        QtMocHelpers::SlotData<void(qint64)>(33, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::LongLong, 17 },
        }}),
        // Slot 'onErrorOccurred'
        QtMocHelpers::SlotData<void(QMediaPlayer::Error)>(34, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 35, 25 },
        }}),
        // Slot 'onPlaybackStateChanged'
        QtMocHelpers::SlotData<void(QMediaPlayer::PlaybackState)>(36, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 37, 4 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<StreamPlayer, qt_meta_tag_ZN12StreamPlayerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject StreamPlayer::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12StreamPlayerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12StreamPlayerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12StreamPlayerE_t>.metaTypes,
    nullptr
} };

void StreamPlayer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<StreamPlayer *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->playerStateChanged((*reinterpret_cast<std::add_pointer_t<enum PlayerState>>(_a[1]))); break;
        case 1: _t->playModeChanged((*reinterpret_cast<std::add_pointer_t<enum PlayMode>>(_a[1]))); break;
        case 2: _t->started(); break;
        case 3: _t->paused(); break;
        case 4: _t->stopped(); break;
        case 5: _t->finished(); break;
        case 6: _t->buffering((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->durationChanged((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 8: _t->positionChanged((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 9: _t->volumeChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->playbackRateChanged((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 11: _t->mutedChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 12: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 13: _t->networkDisconnected(); break;
        case 14: _t->streamStarted(); break;
        case 15: _t->streamFailed(); break;
        case 16: _t->onMediaStatusChanged((*reinterpret_cast<std::add_pointer_t<QMediaPlayer::MediaStatus>>(_a[1]))); break;
        case 17: _t->onDurationChanged((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 18: _t->onPositionChanged((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 19: _t->onErrorOccurred((*reinterpret_cast<std::add_pointer_t<QMediaPlayer::Error>>(_a[1]))); break;
        case 20: _t->onPlaybackStateChanged((*reinterpret_cast<std::add_pointer_t<QMediaPlayer::PlaybackState>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(PlayerState )>(_a, &StreamPlayer::playerStateChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(PlayMode )>(_a, &StreamPlayer::playModeChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)()>(_a, &StreamPlayer::started, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)()>(_a, &StreamPlayer::paused, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)()>(_a, &StreamPlayer::stopped, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)()>(_a, &StreamPlayer::finished, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(int )>(_a, &StreamPlayer::buffering, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(qint64 )>(_a, &StreamPlayer::durationChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(qint64 )>(_a, &StreamPlayer::positionChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(int )>(_a, &StreamPlayer::volumeChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(qreal )>(_a, &StreamPlayer::playbackRateChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(bool )>(_a, &StreamPlayer::mutedChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)(const QString & )>(_a, &StreamPlayer::errorOccurred, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)()>(_a, &StreamPlayer::networkDisconnected, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)()>(_a, &StreamPlayer::streamStarted, 14))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamPlayer::*)()>(_a, &StreamPlayer::streamFailed, 15))
            return;
    }
}

const QMetaObject *StreamPlayer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *StreamPlayer::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12StreamPlayerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int StreamPlayer::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 21)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 21;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 21)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 21;
    }
    return _id;
}

// SIGNAL 0
void StreamPlayer::playerStateChanged(PlayerState _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void StreamPlayer::playModeChanged(PlayMode _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void StreamPlayer::started()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void StreamPlayer::paused()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void StreamPlayer::stopped()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void StreamPlayer::finished()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void StreamPlayer::buffering(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void StreamPlayer::durationChanged(qint64 _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void StreamPlayer::positionChanged(qint64 _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void StreamPlayer::volumeChanged(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void StreamPlayer::playbackRateChanged(qreal _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void StreamPlayer::mutedChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void StreamPlayer::errorOccurred(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}

// SIGNAL 13
void StreamPlayer::networkDisconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void StreamPlayer::streamStarted()
{
    QMetaObject::activate(this, &staticMetaObject, 14, nullptr);
}

// SIGNAL 15
void StreamPlayer::streamFailed()
{
    QMetaObject::activate(this, &staticMetaObject, 15, nullptr);
}
QT_WARNING_POP
