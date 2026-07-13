#include "video_device.h"
#include <QMediaDevices>
#include <QCameraFormat>
#include <QVideoFrameFormat>

VideoDevice::VideoDevice(QObject *parent) : QObject(parent)
{
    m_videoSink = new QVideoSink(this);
    connect(m_videoSink, &QVideoSink::videoFrameChanged,
            this, &VideoDevice::onVideoFrameChanged);
}

VideoDevice::~VideoDevice()
{
    close();
}

QList<QCameraDevice> VideoDevice::enumerateDevices()
{
    return QMediaDevices::videoInputs();
}

QList<QSize> VideoDevice::getSupportedResolutions(const QCameraDevice& device)
{
    QSet<QSize> resolutions;
    for (const QCameraFormat& format : device.videoFormats()) {
        resolutions.insert(format.resolution());
    }
    return resolutions.values();
}

QList<int> VideoDevice::getSupportedFrameRates(const QCameraDevice& device)
{
    QSet<int> rates;
    for (const QCameraFormat& format : device.videoFormats()) {
        rates.insert(format.maxFrameRate());
    }
    return rates.values();
}

bool VideoDevice::open(int devId, int width, int height, int fps)
{
    QMutexLocker locker(&m_mutex);

    if (m_isOpen) {
        close();
    }

    QList<QCameraDevice> devices = enumerateDevices();
    if (devId < 0 || devId >= devices.size()) {
        emit errorOccurred(1001, "Camera device not found");
        return false;
    }

    m_camera = new QCamera(devices[devId]);
    connect(m_camera, &QCamera::errorOccurred, this, &VideoDevice::onCameraError);

    QCameraFormat format;
    for (const QCameraFormat& fmt : devices[devId].videoFormats()) {
        if (fmt.resolution().width() == width && fmt.resolution().height() == height) {
            format = fmt;
            break;
        }
    }

    if (format.isNull()) {
        format = devices[devId].videoFormats().first();
    }

    m_camera->setCameraFormat(format);
    m_captureSession.setCamera(m_camera);
    m_captureSession.setVideoSink(m_videoSink);

    m_resolution = QSize(width, height);
    m_fps = fps;
    m_isOpen = true;

    m_camera->start();
    emit deviceStatusChanged(1);

    return true;
}

void VideoDevice::close()
{
    QMutexLocker locker(&m_mutex);

    if (m_camera) {
        m_camera->stop();
        disconnect(m_camera, &QCamera::errorOccurred, this, &VideoDevice::onCameraError);
        m_captureSession.setCamera(nullptr);
        delete m_camera;
        m_camera = nullptr;
    }

    m_frameQueue.clear();
    m_isOpen = false;
    emit deviceStatusChanged(0);
}

bool VideoDevice::isOpen() const
{
    return m_isOpen;
}

FrameQueue<VideoFrame>& VideoDevice::frameQueue()
{
    return m_frameQueue;
}

void VideoDevice::onVideoFrameChanged(const QVideoFrame& frame)
{
    if (!frame.isValid()) {
        return;
    }

    QVideoFrame cloneFrame(frame);
    if (!cloneFrame.map(QVideoFrame::ReadOnly)) {
        return;
    }

    QImage image(cloneFrame.bits(0), cloneFrame.width(), cloneFrame.height(),
                 cloneFrame.bytesPerLine(0), QImage::Format_RGB32);

    VideoFrame videoFrame;
    videoFrame.image = image.copy();
    videoFrame.timestamp = QDateTime::currentMSecsSinceEpoch();

    m_frameQueue.push(videoFrame);
    emit frameAvailable();

    cloneFrame.unmap();
}

void VideoDevice::onCameraError()
{
    emit errorOccurred(1002, "Camera error occurred");
}