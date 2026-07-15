#ifndef AUDIO_VIDEO_CAPTURE_H
#define AUDIO_VIDEO_CAPTURE_H

#include <QObject>
#include <QCamera>
#include <QCameraDevice>
#include <QAudioInput>
#include <QAudioDevice>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QVideoSink>
#include <QVideoWidget>
#include <QList>
#include <QString>
#include <QSize>

class MultiVideoSink;

class AudioVideoCapture : public QObject
{
    Q_OBJECT

public:
    enum CaptureRole {
        TeacherCapture,
        StudentCapture
    };

    enum Resolution {
        SD_640x480,
        HD_1280x720,
        FHD_1920x1080
    };

    enum CaptureState {
        Idle,
        Capturing,
        DeviceOccupied,
        DeviceOffline,
        Error
    };

    explicit AudioVideoCapture(CaptureRole role, QObject *parent = nullptr);
    ~AudioVideoCapture();

    static QList<QCameraDevice> getCameraDevices();
    static QList<QAudioDevice> getAudioDevices();

    bool startCapture();
    void stopCapture();
    CaptureState captureState() const;

    bool selectCameraDevice(const QString &deviceId);
    bool selectAudioDevice(const QString &deviceId);

    void setCameraEnabled(bool enabled);
    bool isCameraEnabled() const;

    void setMicrophoneEnabled(bool enabled);
    bool isMicrophoneEnabled() const;

    void setMicrophoneMuted(bool muted);
    bool isMicrophoneMuted() const;

    void setResolution(Resolution resolution);
    Resolution currentResolution() const;

    QVideoSink* videoSink() const;
    void setVideoSink(QVideoSink *sink);
    void setVideoOutput(QVideoWidget *widget);

    QMediaCaptureSession* captureSession();
    QCamera* camera() const;

    qreal currentVolume() const;

signals:
    void videoFrameAvailable(const QVideoFrame& frame);
    void captureStateChanged(CaptureState state);
    void cameraEnabledChanged(bool enabled);
    void microphoneEnabledChanged(bool enabled);
    void microphoneMutedChanged(bool muted);
    void resolutionChanged(Resolution resolution);
    void volumeChanged(qreal volume);
    void errorOccurred(const QString &error);
    void deviceRemoved(const QString &deviceName);
    void deviceAdded(const QString &deviceName);

private slots:
    void onVideoInputsChanged();
    void onAudioInputsChanged();
    void onCameraErrorOccurred(QCamera::Error error, const QString &errorString);
    void updateVolumeLevel();

private:
    QSize resolutionToSize(Resolution resolution) const;
    bool checkDeviceExists(const QString &deviceId, bool isVideo);

    CaptureRole m_role;
    CaptureState m_state;

    QCamera *m_camera;
    QAudioInput *m_audioInput;
    QMediaCaptureSession *m_captureSession;
    QVideoSink *m_videoSink;

    QString m_selectedCameraId;
    QString m_selectedAudioId;
    Resolution m_resolution;

    bool m_cameraEnabled;
    bool m_microphoneEnabled;
    bool m_microphoneMuted;

    QString m_lastCameraDeviceName;
    QString m_lastAudioDeviceName;
};

#endif // AUDIO_VIDEO_CAPTURE_H