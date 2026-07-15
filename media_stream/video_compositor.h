#pragma once

#include <QObject>
#include <QVideoSink>
#include <QVideoFrame>
#include <QQuickWidget>
#include <QVideoWidget>
#include <QPainter>
#include <QTimer>
#include <QImage>

class AudioVideoCapture;

class VideoCompositor : public QObject
{
    Q_OBJECT

public:
    explicit VideoCompositor(QObject *parent = nullptr);
    ~VideoCompositor();

    void setWhiteboardSource(QQuickWidget *whiteboard);
    void setCameraSource(QVideoWidget *cameraWidget);
    void setCameraCapture(AudioVideoCapture *capture);

    QVideoSink* outputSink() const;
    void startCompositing(int fps = 30);
    void stopCompositing();

    void setCameraEnabled(bool enabled);
    bool isCameraEnabled() const;

    void setRecordingMode(bool recording);
    bool isRecordingMode() const;

    void setCameraPosition(Qt::Corner corner = Qt::BottomRightCorner);
    void setCameraSize(const QSize& size);

signals:
    void frameComposited(const QVideoFrame& frame);

private slots:
    void onCameraFrameChanged(const QVideoFrame& frame);
    void onCompositeTimer();

private:
    QImage compositeImages();
    QImage widgetToImage(QWidget *widget) const;

    QQuickWidget *m_whiteboard;
    QVideoWidget *m_cameraWidget;
    QVideoSink *m_outputSink;

    QImage m_lastCameraImage;
    QImage m_lastCompositedImage;
    bool m_cameraEnabled;
    bool m_recordingMode;
    Qt::Corner m_cameraPosition;
    QSize m_cameraSize;

    QTimer *m_compositeTimer;
    int m_fps;
};
