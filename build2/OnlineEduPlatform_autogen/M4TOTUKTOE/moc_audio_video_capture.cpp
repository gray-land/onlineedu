/****************************************************************************
** Meta object code from reading C++ file 'audio_video_capture.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../media_stream/audio_video_capture.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'audio_video_capture.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN17AudioVideoCaptureE_t {};
} // unnamed namespace

template <> constexpr inline auto AudioVideoCapture::qt_create_metaobjectdata<qt_meta_tag_ZN17AudioVideoCaptureE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "AudioVideoCapture",
        "videoFrameAvailable",
        "",
        "QVideoFrame",
        "frame",
        "captureStateChanged",
        "CaptureState",
        "state",
        "cameraEnabledChanged",
        "enabled",
        "microphoneEnabledChanged",
        "microphoneMutedChanged",
        "muted",
        "resolutionChanged",
        "Resolution",
        "resolution",
        "volumeChanged",
        "volume",
        "errorOccurred",
        "error",
        "deviceRemoved",
        "deviceName",
        "deviceAdded",
        "onVideoInputsChanged",
        "onAudioInputsChanged",
        "onCameraErrorOccurred",
        "QCamera::Error",
        "errorString",
        "updateVolumeLevel"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'videoFrameAvailable'
        QtMocHelpers::SignalData<void(const QVideoFrame &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'captureStateChanged'
        QtMocHelpers::SignalData<void(enum CaptureState)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 7 },
        }}),
        // Signal 'cameraEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'microphoneEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'microphoneMutedChanged'
        QtMocHelpers::SignalData<void(bool)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 12 },
        }}),
        // Signal 'resolutionChanged'
        QtMocHelpers::SignalData<void(enum Resolution)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 14, 15 },
        }}),
        // Signal 'volumeChanged'
        QtMocHelpers::SignalData<void(qreal)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QReal, 17 },
        }}),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(const QString &)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 19 },
        }}),
        // Signal 'deviceRemoved'
        QtMocHelpers::SignalData<void(const QString &)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 21 },
        }}),
        // Signal 'deviceAdded'
        QtMocHelpers::SignalData<void(const QString &)>(22, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 21 },
        }}),
        // Slot 'onVideoInputsChanged'
        QtMocHelpers::SlotData<void()>(23, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onAudioInputsChanged'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onCameraErrorOccurred'
        QtMocHelpers::SlotData<void(QCamera::Error, const QString &)>(25, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 26, 19 }, { QMetaType::QString, 27 },
        }}),
        // Slot 'updateVolumeLevel'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<AudioVideoCapture, qt_meta_tag_ZN17AudioVideoCaptureE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject AudioVideoCapture::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17AudioVideoCaptureE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17AudioVideoCaptureE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN17AudioVideoCaptureE_t>.metaTypes,
    nullptr
} };

void AudioVideoCapture::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<AudioVideoCapture *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->videoFrameAvailable((*reinterpret_cast<std::add_pointer_t<QVideoFrame>>(_a[1]))); break;
        case 1: _t->captureStateChanged((*reinterpret_cast<std::add_pointer_t<enum CaptureState>>(_a[1]))); break;
        case 2: _t->cameraEnabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->microphoneEnabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->microphoneMutedChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->resolutionChanged((*reinterpret_cast<std::add_pointer_t<enum Resolution>>(_a[1]))); break;
        case 6: _t->volumeChanged((*reinterpret_cast<std::add_pointer_t<qreal>>(_a[1]))); break;
        case 7: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 8: _t->deviceRemoved((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 9: _t->deviceAdded((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 10: _t->onVideoInputsChanged(); break;
        case 11: _t->onAudioInputsChanged(); break;
        case 12: _t->onCameraErrorOccurred((*reinterpret_cast<std::add_pointer_t<QCamera::Error>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 13: _t->updateVolumeLevel(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QVideoFrame >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(const QVideoFrame & )>(_a, &AudioVideoCapture::videoFrameAvailable, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(CaptureState )>(_a, &AudioVideoCapture::captureStateChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(bool )>(_a, &AudioVideoCapture::cameraEnabledChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(bool )>(_a, &AudioVideoCapture::microphoneEnabledChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(bool )>(_a, &AudioVideoCapture::microphoneMutedChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(Resolution )>(_a, &AudioVideoCapture::resolutionChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(qreal )>(_a, &AudioVideoCapture::volumeChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(const QString & )>(_a, &AudioVideoCapture::errorOccurred, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(const QString & )>(_a, &AudioVideoCapture::deviceRemoved, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (AudioVideoCapture::*)(const QString & )>(_a, &AudioVideoCapture::deviceAdded, 9))
            return;
    }
}

const QMetaObject *AudioVideoCapture::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AudioVideoCapture::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17AudioVideoCaptureE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int AudioVideoCapture::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 14)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void AudioVideoCapture::videoFrameAvailable(const QVideoFrame & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void AudioVideoCapture::captureStateChanged(CaptureState _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void AudioVideoCapture::cameraEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void AudioVideoCapture::microphoneEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void AudioVideoCapture::microphoneMutedChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void AudioVideoCapture::resolutionChanged(Resolution _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void AudioVideoCapture::volumeChanged(qreal _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void AudioVideoCapture::errorOccurred(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void AudioVideoCapture::deviceRemoved(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void AudioVideoCapture::deviceAdded(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}
QT_WARNING_POP
