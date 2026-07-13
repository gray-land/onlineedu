#ifndef MEDIA_ENUMS_H
#define MEDIA_ENUMS_H

#include <QObject>

class MediaEnums : public QObject
{
    Q_OBJECT
public:
    enum DeviceStatus {
        DeviceDisconnected = 0,
        DeviceConnected = 1,
        DeviceOpenFailed = 2
    };
    Q_ENUM(DeviceStatus)

    enum StreamStatus {
        StreamConnecting = 0,
        StreamPushing = 1,
        StreamDisconnected = 2,
        StreamReconnecting = 3,
        StreamNetworkPoor = 4
    };
    Q_ENUM(StreamStatus)

    enum RecordStatus {
        RecordRecording = 0,
        RecordPaused = 1,
        RecordDiskFull = 2,
        RecordWriteFailed = 3
    };
    Q_ENUM(RecordStatus)

    enum ErrorCode {
        ErrNone = 0,
        ErrDeviceNotFound = 1001,
        ErrDeviceOpenFailed = 1002,
        ErrDeviceDisconnected = 1003,
        ErrEncoderInitFailed = 2001,
        ErrEncoderEncodeFailed = 2002,
        ErrRtmpConnectFailed = 3001,
        ErrRtmpSendFailed = 3002,
        ErrRtmpReconnectFailed = 3003,
        ErrRecordInitFailed = 4001,
        ErrRecordWriteFailed = 4002,
        ErrRecordDiskFull = 4003,
        ErrCompositorFailed = 5001
    };
    Q_ENUM(ErrorCode)

    enum BitrateMode {
        CBR = 0,
        VBR = 1
    };
    Q_ENUM(BitrateMode)

private:
    MediaEnums() = default;
};

#endif