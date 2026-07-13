#include "screen_capture.h"
#include <QGuiApplication>
#include <QPixmap>
#include <QDateTime>

ScreenCapture::ScreenCapture(QObject *parent) : QObject(parent)
{
    m_captureTimer = new QTimer(this);
    connect(m_captureTimer, &QTimer::timeout, this, &ScreenCapture::onCaptureTimer);
}

ScreenCapture::~ScreenCapture()
{
    stop();
}

QList<QScreen*> ScreenCapture::enumerateScreens()
{
    return QGuiApplication::screens();
}

bool ScreenCapture::startFullScreen(int screenIndex)
{
    QMutexLocker locker(&m_mutex);

    if (m_isCapturing) {
        stop();
    }

    QList<QScreen*> screens = enumerateScreens();
    if (screenIndex < 0 || screenIndex >= screens.size()) {
        emit errorOccurred(1001, "Screen not found");
        return false;
    }

    m_screen = screens[screenIndex];
    m_isWindowCapture = false;
    m_isCapturing = true;

    m_captureTimer->start(1000 / m_fps);
    emit captureStatusChanged(true);

    return true;
}

bool ScreenCapture::startWindowCapture(WId windowId)
{
    QMutexLocker locker(&m_mutex);

    if (m_isCapturing) {
        stop();
    }

    m_windowId = windowId;
    m_isWindowCapture = true;
    m_isCapturing = true;

    m_captureTimer->start(1000 / m_fps);
    emit captureStatusChanged(true);

    return true;
}

void ScreenCapture::stop()
{
    QMutexLocker locker(&m_mutex);

    if (m_captureTimer) {
        m_captureTimer->stop();
    }

    m_isCapturing = false;
    m_frameQueue.clear();
    emit captureStatusChanged(false);
}

bool ScreenCapture::isCapturing() const
{
    return m_isCapturing;
}

void ScreenCapture::setFrameRate(int fps)
{
    QMutexLocker locker(&m_mutex);
    m_fps = fps;
    if (m_isCapturing && m_captureTimer) {
        m_captureTimer->setInterval(1000 / m_fps);
    }
}

FrameQueue<ScreenFrame>& ScreenCapture::frameQueue()
{
    return m_frameQueue;
}

void ScreenCapture::onCaptureTimer()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isCapturing) {
        return;
    }

    QImage image;
    QRect rect;

    if (!m_isWindowCapture && m_screen) {
        rect = m_screen->geometry();
        image = m_screen->grabWindow(0, rect.x(), rect.y(), rect.width(), rect.height()).toImage();
    } else {
        image = QGuiApplication::primaryScreen()->grabWindow(m_windowId).toImage();
        rect = QRect(0, 0, image.width(), image.height());
    }

    if (image.isNull()) {
        return;
    }

    ScreenFrame screenFrame;
    screenFrame.image = image;
    screenFrame.timestamp = QDateTime::currentMSecsSinceEpoch();
    screenFrame.captureRect = rect;

    m_frameQueue.push(screenFrame);
    emit frameAvailable();
}