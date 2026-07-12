#ifndef AUDIO_VIDEO_CAPTURE_H
#define AUDIO_VIDEO_CAPTURE_H

#include <QObject>
#include <QCamera>
#include <QCameraDevice>
#include <QAudioInput>
#include <QAudioDevice>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QVideoFrame>

class AudioVideoCapture : public QObject
{
    Q_OBJECT

public:
    explicit AudioVideoCapture(QObject *parent = nullptr);
    ~AudioVideoCapture();

    bool startCapture();
    void stopCapture();
    bool isCapturing() const;

    void setCameraDevice(const QCameraDevice &device);
    void setAudioDevice(const QAudioDevice &device);

    QMediaCaptureSession* captureSession();

signals:
    void videoFrameAvailable(const QVideoFrame &frame);
    void captureStarted();
    void captureStopped();
    void errorOccurred(const QString &error);

private slots:
    void onVideoFrameChanged();

private:
    QCamera *m_camera;
    QAudioInput *m_audioInput;
    QMediaCaptureSession *m_captureSession;
    bool m_isCapturing;
};

#endif // AUDIO_VIDEO_CAPTURE_H
