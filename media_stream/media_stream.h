#ifndef MEDIA_STREAM_H
#define MEDIA_STREAM_H

#include <QObject>
#include <QString>
#include <QList>
#include <QSize>

class VideoDevice;
class AudioDevice;
class ScreenCapture;
class VideoEncoder;
class AudioEncoder;
class RtmpPusher;
class Mp4Recorder;
class VideoCompositor;

class MediaStream : public QObject {
    Q_OBJECT

public:
    enum DeviceState {
        DeviceConnected,
        DeviceDisconnected,
        DeviceOpenFailed,
        DeviceOpened
    };

    enum PushState {
        PushConnecting,
        PushConnected,
        PushDisconnected,
        PushReconnecting,
        PushNetworkBad
    };

    enum RecordState {
        RecordRecording,
        RecordPaused,
        RecordDiskLow,
        RecordWriteFailed,
        RecordStopped
    };

    enum ErrorCode {
        ErrNone = 0,
        ErrDeviceNotFound,
        ErrDeviceBusy,
        ErrDeviceOpenFailed,
        ErrEncoderInitFailed,
        ErrEncoderError,
        ErrPushConnectFailed,
        ErrPushDisconnect,
        ErrPushReconnectFailed,
        ErrRecordOpenFailed,
        ErrRecordDiskFull,
        ErrRecordWriteError,
        ErrCompositorInitFailed
    };

    struct DeviceInfo {
        QString id;
        QString name;
        QList<QSize> resolutions;
        QList<int> frameRates;
    };

    struct AudioDeviceInfo {
        QString id;
        QString name;
        QList<int> sampleRates;
        QList<int> channels;
    };

    struct Stats {
        int videoBitrate;
        int audioBitrate;
        int fps;
        int lostFrames;
        int cpuUsage;
    };

    MediaStream(QObject *parent = nullptr);
    ~MediaStream();

    static QList<DeviceInfo> enumerateCameras();
    static QList<AudioDeviceInfo> enumerateMicrophones();

    bool openCamera(int devId, int width, int height, int fps);
    void closeCamera();
    bool isCameraOpen() const;

    bool openMic(int devId);
    void closeMic();
    bool isMicOpen() const;

    bool startScreenCapture();
    void stopScreenCapture();
    bool isScreenCapturing() const;

    bool startLiveStream(const QString &rtmpUrl);
    void stopLiveStream();
    bool isLiveStreaming() const;

    bool startRecord(const QString &savePath);
    void pauseRecord();
    void stopRecord();
    bool isRecording() const;

    void setVideoBitrate(int kbps);
    void setMixMode(bool pipEnable);

signals:
    void deviceStateChanged(DeviceState state, const QString &deviceName);
    void pushStateChanged(PushState state);
    void recordStateChanged(RecordState state);
    void errorOccurred(ErrorCode code, const QString &message);
    void statsUpdated(const Stats &stats);

private slots:
    void onVideoFrameAvailable();
    void onAudioFrameAvailable();
    void onScreenFrameAvailable();
    void onVideoEncoded(void* packet);
    void onAudioEncoded(void* packet);

private:
    void cleanup();

    VideoDevice* m_videoDevice = nullptr;
    AudioDevice* m_audioDevice = nullptr;
    ScreenCapture* m_screenCapture = nullptr;
    VideoEncoder* m_videoEncoder = nullptr;
    AudioEncoder* m_audioEncoder = nullptr;
    RtmpPusher* m_rtmpPusher = nullptr;
    Mp4Recorder* m_mp4Recorder = nullptr;
    VideoCompositor* m_videoCompositor = nullptr;

    bool m_cameraOpen = false;
    bool m_micOpen = false;
    bool m_screenCapturing = false;
    bool m_liveStreaming = false;
    bool m_recording = false;

    int m_videoBitrate = 2000;
    int m_audioBitrate = 128;
    int m_fps = 30;
    int m_width = 1920;
    int m_height = 1080;
    int m_sampleRate = 44100;
    int m_channels = 2;
};

#endif