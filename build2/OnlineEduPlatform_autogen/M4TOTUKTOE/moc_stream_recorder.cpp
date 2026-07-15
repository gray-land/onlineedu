/****************************************************************************
** Meta object code from reading C++ file 'stream_recorder.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../media_stream/stream_recorder.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'stream_recorder.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN14StreamRecorderE_t {};
} // unnamed namespace

template <> constexpr inline auto StreamRecorder::qt_create_metaobjectdata<qt_meta_tag_ZN14StreamRecorderE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "StreamRecorder",
        "recorderStateChanged",
        "",
        "RecorderState",
        "state",
        "recordingStarted",
        "recordingPaused",
        "recordingResumed",
        "recordingStopped",
        "durationChanged",
        "duration",
        "recordingCompleted",
        "videoPath",
        "fileSize",
        "errorOccurred",
        "error",
        "onRecorderStateChanged",
        "QMediaRecorder::RecorderState",
        "onDurationChanged",
        "onErrorOccurred",
        "QMediaRecorder::Error",
        "onRecordFrame"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'recorderStateChanged'
        QtMocHelpers::SignalData<void(enum RecorderState)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'recordingStarted'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'recordingPaused'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'recordingResumed'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'recordingStopped'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'durationChanged'
        QtMocHelpers::SignalData<void(qint64)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 10 },
        }}),
        // Signal 'recordingCompleted'
        QtMocHelpers::SignalData<void(const QString &, qint64, qint64)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 12 }, { QMetaType::LongLong, 13 }, { QMetaType::LongLong, 10 },
        }}),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(const QString &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 15 },
        }}),
        // Slot 'onRecorderStateChanged'
        QtMocHelpers::SlotData<void(QMediaRecorder::RecorderState)>(16, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 17, 4 },
        }}),
        // Slot 'onDurationChanged'
        QtMocHelpers::SlotData<void(qint64)>(18, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::LongLong, 10 },
        }}),
        // Slot 'onErrorOccurred'
        QtMocHelpers::SlotData<void(QMediaRecorder::Error)>(19, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 20, 15 },
        }}),
        // Slot 'onRecordFrame'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<StreamRecorder, qt_meta_tag_ZN14StreamRecorderE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject StreamRecorder::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14StreamRecorderE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14StreamRecorderE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN14StreamRecorderE_t>.metaTypes,
    nullptr
} };

void StreamRecorder::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<StreamRecorder *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->recorderStateChanged((*reinterpret_cast<std::add_pointer_t<enum RecorderState>>(_a[1]))); break;
        case 1: _t->recordingStarted(); break;
        case 2: _t->recordingPaused(); break;
        case 3: _t->recordingResumed(); break;
        case 4: _t->recordingStopped(); break;
        case 5: _t->durationChanged((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 6: _t->recordingCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qint64>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qint64>>(_a[3]))); break;
        case 7: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 8: _t->onRecorderStateChanged((*reinterpret_cast<std::add_pointer_t<QMediaRecorder::RecorderState>>(_a[1]))); break;
        case 9: _t->onDurationChanged((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 10: _t->onErrorOccurred((*reinterpret_cast<std::add_pointer_t<QMediaRecorder::Error>>(_a[1]))); break;
        case 11: _t->onRecordFrame(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)(RecorderState )>(_a, &StreamRecorder::recorderStateChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)()>(_a, &StreamRecorder::recordingStarted, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)()>(_a, &StreamRecorder::recordingPaused, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)()>(_a, &StreamRecorder::recordingResumed, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)()>(_a, &StreamRecorder::recordingStopped, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)(qint64 )>(_a, &StreamRecorder::durationChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)(const QString & , qint64 , qint64 )>(_a, &StreamRecorder::recordingCompleted, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (StreamRecorder::*)(const QString & )>(_a, &StreamRecorder::errorOccurred, 7))
            return;
    }
}

const QMetaObject *StreamRecorder::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *StreamRecorder::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14StreamRecorderE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int StreamRecorder::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void StreamRecorder::recorderStateChanged(RecorderState _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void StreamRecorder::recordingStarted()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void StreamRecorder::recordingPaused()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void StreamRecorder::recordingResumed()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void StreamRecorder::recordingStopped()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void StreamRecorder::durationChanged(qint64 _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void StreamRecorder::recordingCompleted(const QString & _t1, qint64 _t2, qint64 _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1, _t2, _t3);
}

// SIGNAL 7
void StreamRecorder::errorOccurred(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}
QT_WARNING_POP
