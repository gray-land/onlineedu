#ifndef RTMP_PUSHER_H
#define RTMP_PUSHER_H

#include <QObject>
#include <QMutex>
#include <QTimer>
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
}

class RtmpPusher : public QObject
{
    Q_OBJECT
public:
    explicit RtmpPusher(QObject *parent = nullptr);
    ~RtmpPusher();

    bool start(const QString& url);
    void stop();
    bool isPushing() const;

    bool sendVideo(AVPacket* packet);
    bool sendAudio(AVPacket* packet);

signals:
    void streamStatusChanged(int status);
    void errorOccurred(int errorCode, const QString& message);

private slots:
    void onReconnectTimer();

private:
    bool connectRtmp(const QString& url);
    void disconnectRtmp();

    AVFormatContext* m_fmtCtx = nullptr;
    AVStream* m_videoStream = nullptr;
    AVStream* m_audioStream = nullptr;
    QString m_url;
    bool m_isPushing = false;
    bool m_isReconnecting = false;
    int m_reconnectCount = 0;
    QTimer* m_reconnectTimer = nullptr;
    QMutex m_mutex;
};

#endif