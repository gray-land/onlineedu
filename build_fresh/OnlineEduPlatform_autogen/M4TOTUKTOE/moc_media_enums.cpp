/****************************************************************************
** Meta object code from reading C++ file 'media_enums.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../media_stream/media_enums.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'media_enums.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN10MediaEnumsE_t {};
} // unnamed namespace

template <> constexpr inline auto MediaEnums::qt_create_metaobjectdata<qt_meta_tag_ZN10MediaEnumsE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "MediaEnums",
        "DeviceStatus",
        "DeviceDisconnected",
        "DeviceConnected",
        "DeviceOpenFailed",
        "StreamStatus",
        "StreamConnecting",
        "StreamPushing",
        "StreamDisconnected",
        "StreamReconnecting",
        "StreamNetworkPoor",
        "RecordStatus",
        "RecordRecording",
        "RecordPaused",
        "RecordDiskFull",
        "RecordWriteFailed",
        "ErrorCode",
        "ErrNone",
        "ErrDeviceNotFound",
        "ErrDeviceOpenFailed",
        "ErrDeviceDisconnected",
        "ErrEncoderInitFailed",
        "ErrEncoderEncodeFailed",
        "ErrRtmpConnectFailed",
        "ErrRtmpSendFailed",
        "ErrRtmpReconnectFailed",
        "ErrRecordInitFailed",
        "ErrRecordWriteFailed",
        "ErrRecordDiskFull",
        "ErrCompositorFailed",
        "BitrateMode",
        "CBR",
        "VBR"
    };

    QtMocHelpers::UintData qt_methods {
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'DeviceStatus'
        QtMocHelpers::EnumData<enum DeviceStatus>(1, 1, QMC::EnumFlags{}).add({
            {    2, DeviceStatus::DeviceDisconnected },
            {    3, DeviceStatus::DeviceConnected },
            {    4, DeviceStatus::DeviceOpenFailed },
        }),
        // enum 'StreamStatus'
        QtMocHelpers::EnumData<enum StreamStatus>(5, 5, QMC::EnumFlags{}).add({
            {    6, StreamStatus::StreamConnecting },
            {    7, StreamStatus::StreamPushing },
            {    8, StreamStatus::StreamDisconnected },
            {    9, StreamStatus::StreamReconnecting },
            {   10, StreamStatus::StreamNetworkPoor },
        }),
        // enum 'RecordStatus'
        QtMocHelpers::EnumData<enum RecordStatus>(11, 11, QMC::EnumFlags{}).add({
            {   12, RecordStatus::RecordRecording },
            {   13, RecordStatus::RecordPaused },
            {   14, RecordStatus::RecordDiskFull },
            {   15, RecordStatus::RecordWriteFailed },
        }),
        // enum 'ErrorCode'
        QtMocHelpers::EnumData<enum ErrorCode>(16, 16, QMC::EnumFlags{}).add({
            {   17, ErrorCode::ErrNone },
            {   18, ErrorCode::ErrDeviceNotFound },
            {   19, ErrorCode::ErrDeviceOpenFailed },
            {   20, ErrorCode::ErrDeviceDisconnected },
            {   21, ErrorCode::ErrEncoderInitFailed },
            {   22, ErrorCode::ErrEncoderEncodeFailed },
            {   23, ErrorCode::ErrRtmpConnectFailed },
            {   24, ErrorCode::ErrRtmpSendFailed },
            {   25, ErrorCode::ErrRtmpReconnectFailed },
            {   26, ErrorCode::ErrRecordInitFailed },
            {   27, ErrorCode::ErrRecordWriteFailed },
            {   28, ErrorCode::ErrRecordDiskFull },
            {   29, ErrorCode::ErrCompositorFailed },
        }),
        // enum 'BitrateMode'
        QtMocHelpers::EnumData<enum BitrateMode>(30, 30, QMC::EnumFlags{}).add({
            {   31, BitrateMode::CBR },
            {   32, BitrateMode::VBR },
        }),
    };
    return QtMocHelpers::metaObjectData<MediaEnums, qt_meta_tag_ZN10MediaEnumsE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject MediaEnums::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MediaEnumsE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MediaEnumsE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10MediaEnumsE_t>.metaTypes,
    nullptr
} };

void MediaEnums::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MediaEnums *>(_o);
    (void)_t;
    (void)_c;
    (void)_id;
    (void)_a;
}

const QMetaObject *MediaEnums::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MediaEnums::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10MediaEnumsE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int MediaEnums::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
