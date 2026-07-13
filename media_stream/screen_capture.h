#ifndef SCREEN_CAPTURE_H
#define SCREEN_CAPTURE_H

#include <QObject>
#include <QScreen>
#include <QTimer>
#include <QMutex>
#include <QImage>
#include <QRect>
#include "frame_queue.h"

struct ScreenFrame {
    QImage image;
    qint64 timestamp;
    QRect captureRect;
};

class ScreenCapture : public QObject
{
    Q_OBJECT
public:
    explicit ScreenCapture(QObject *parent = nullptr);
    ~ScreenCapture();

    QList<QScreen*> enumerateScreens();

    bool startFullScreen(int screenIndex = 0);
    bool startWindowCapture(WId windowId);
    void stop();
    bool isCapturing() const;

    void setFrameRate(int fps);
    FrameQueue<ScreenFrame>& frameQueue();

signals:
    void captureStatusChanged(bool isCapturing);
    void errorOccurred(int errorCode, const QString& message);
    void frameAvailable();

private slots:
    void onCaptureTimer();

private:
    QScreen* m_screen = nullptr;
    WId m_windowId = 0;
    QTimer* m_captureTimer = nullptr;
    FrameQueue<ScreenFrame> m_frameQueue;
    QMutex m_mutex;
    bool m_isCapturing = false;
    bool m_isWindowCapture = false;
    int m_fps = 30;
};

#endif