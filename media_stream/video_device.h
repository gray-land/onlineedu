#ifndef VIDEO_DEVICE_H
#define VIDEO_DEVICE_H

#include <QObject>
#include <QCamera>
#include <QCameraDevice>
#include <QMediaCaptureSession>
#include <QVideoSink>
#include <QThread>
#include <QMutex>
#include <QImage>
#include <QSize>
#include <QDateTime>
#include "frame_queue.h"

struct VideoFrame {
    QImage image;
    qint64 timestamp;
};

class VideoDevice : public QObject
{
    Q_OBJECT
public:
    explicit VideoDevice(QObject *parent = nullptr);
    ~VideoDevice();

    QList<QCameraDevice> enumerateDevices();
    QList<QSize> getSupportedResolutions(const QCameraDevice& device);
    QList<int> getSupportedFrameRates(const QCameraDevice& device);

    bool open(int devId, int width, int height, int fps);
    void close();
    bool isOpen() const;

    FrameQueue<VideoFrame>& frameQueue();

signals:
    void deviceStatusChanged(int status);
    void errorOccurred(int errorCode, const QString& message);
    void frameAvailable();

private slots:
    void onVideoFrameChanged(const QVideoFrame& frame);
    void onCameraError();

private:
    QCamera* m_camera = nullptr;
    QMediaCaptureSession m_captureSession;
    QVideoSink* m_videoSink = nullptr;
    QThread* m_processThread = nullptr;
    FrameQueue<VideoFrame> m_frameQueue;
    QMutex m_mutex;
    bool m_isOpen = false;
    QSize m_resolution;
    int m_fps = 30;
};

#endif