#include "video_compositor.h"
#include "audio_video_capture.h"
#include <QGuiApplication>
#include <QScreen>
#include <QDebug>
#include <QVideoFrameFormat>
#include <QOpenGLFramebufferObject>
#include <QOpenGLContext>

VideoCompositor::VideoCompositor(QObject *parent)
    : QObject(parent),
      m_whiteboard(nullptr),
      m_cameraWidget(nullptr),
      m_outputSink(new QVideoSink(this)),
      m_cameraEnabled(true),
      m_recordingMode(false),
      m_cameraPosition(Qt::BottomRightCorner),
      m_cameraSize(320, 240),
      m_compositeTimer(nullptr),
      m_fps(30)
{
}

VideoCompositor::~VideoCompositor()
{
    stopCompositing();
}

void VideoCompositor::setWhiteboardSource(QQuickWidget *whiteboard)
{
    m_whiteboard = whiteboard;
}

void VideoCompositor::setCameraSource(QVideoWidget *cameraWidget)
{
    m_cameraWidget = cameraWidget;
}

void VideoCompositor::setCameraCapture(AudioVideoCapture *capture)
{
    connect(capture, &AudioVideoCapture::videoFrameAvailable,
            this, &VideoCompositor::onCameraFrameChanged);
}

QVideoSink* VideoCompositor::outputSink() const
{
    return m_outputSink;
}

void VideoCompositor::startCompositing(int fps)
{
    m_fps = fps;
    if (m_compositeTimer) {
        m_compositeTimer->stop();
        delete m_compositeTimer;
    }
    m_compositeTimer = new QTimer(this);
    connect(m_compositeTimer, &QTimer::timeout, this, &VideoCompositor::onCompositeTimer);
    m_compositeTimer->start(1000 / m_fps);
}

void VideoCompositor::stopCompositing()
{
    if (m_compositeTimer) {
        m_compositeTimer->stop();
        delete m_compositeTimer;
        m_compositeTimer = nullptr;
    }
}

void VideoCompositor::setCameraEnabled(bool enabled)
{
    m_cameraEnabled = enabled;
}

bool VideoCompositor::isCameraEnabled() const
{
    return m_cameraEnabled;
}

void VideoCompositor::setRecordingMode(bool recording)
{
    m_recordingMode = recording;
}

bool VideoCompositor::isRecordingMode() const
{
    return m_recordingMode;
}

void VideoCompositor::setCameraPosition(Qt::Corner corner)
{
    m_cameraPosition = corner;
}

void VideoCompositor::setCameraSize(const QSize& size)
{
    m_cameraSize = size;
}

void VideoCompositor::onCameraFrameChanged(const QVideoFrame& frame)
{
    if (!frame.isValid()) {
        return;
    }
    
    m_lastCameraImage = frame.toImage().convertToFormat(QImage::Format_RGB888);
}

void VideoCompositor::onCompositeTimer()
{
    QImage compositedImage = compositeImages();
    if (compositedImage.isNull()) {
        return;
    }

    QImage argbImage = compositedImage.convertToFormat(QImage::Format_ARGB32);
    
    QVideoFrameFormat format(argbImage.size(), QVideoFrameFormat::Format_ARGB8888);
    QVideoFrame frame(format);
    
    if (frame.map(QVideoFrame::WriteOnly)) {
        memcpy(frame.bits(0), argbImage.constBits(), argbImage.sizeInBytes());
        frame.unmap();
        
        m_outputSink->setVideoFrame(frame);
        emit frameComposited(frame);
    }
}

QImage VideoCompositor::compositeImages()
{
    QImage whiteboardImage;
    
    if (m_whiteboard && m_whiteboard->isVisible()) {
        QPixmap pixmap = m_whiteboard->grab();
        whiteboardImage = pixmap.toImage();
    }

    if (whiteboardImage.isNull()) {
        whiteboardImage = QImage(1280, 720, QImage::Format_RGB888);
        whiteboardImage.fill(QColor("#f5f5f5"));
    }

    QImage compositedImage = whiteboardImage.convertToFormat(QImage::Format_RGB888);
    QPainter painter(&compositedImage);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    bool shouldShowCamera = m_cameraEnabled || m_recordingMode;
    if (!m_lastCameraImage.isNull() && shouldShowCamera) {
        QSize scaledSize = m_lastCameraImage.size().scaled(m_cameraSize, Qt::KeepAspectRatio);
        QImage scaledCamera = m_lastCameraImage.scaled(scaledSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        int x, y;
        switch (m_cameraPosition) {
        case Qt::TopLeftCorner:
            x = 10;
            y = 10;
            break;
        case Qt::TopRightCorner:
            x = compositedImage.width() - scaledSize.width() - 10;
            y = 10;
            break;
        case Qt::BottomLeftCorner:
            x = 10;
            y = compositedImage.height() - scaledSize.height() - 10;
            break;
        case Qt::BottomRightCorner:
        default:
            x = compositedImage.width() - scaledSize.width() - 10;
            y = compositedImage.height() - scaledSize.height() - 10;
            break;
        }

        painter.drawImage(QRect(x, y, scaledSize.width(), scaledSize.height()), scaledCamera);
    }

    painter.end();

    return compositedImage;
}

QImage VideoCompositor::widgetToImage(QWidget *widget) const
{
    if (!widget || !widget->isVisible()) {
        return QImage();
    }

    QPixmap pixmap = widget->grab();
    return pixmap.toImage();
}
