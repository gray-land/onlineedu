#ifndef VIDEO_ENCODER_H
#define VIDEO_ENCODER_H

#include <QObject>
#include <QMutex>
#include <QImage>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}

class VideoEncoder : public QObject
{
    Q_OBJECT
public:
    explicit VideoEncoder(QObject *parent = nullptr);
    ~VideoEncoder();

    bool init(int width, int height, int fps, int bitrateKbps, bool cbr = true);
    void release();
    bool isInitialized() const;
    bool encode(const QImage& image);

    AVCodecContext* codecContext() const;

signals:
    void encoded(void* packet);
    void errorOccurred(int errorCode, const QString& message);

private:
    AVCodecContext* m_codecCtx = nullptr;
    SwsContext* m_swsCtx = nullptr;
    AVFrame* m_frame = nullptr;
    AVPacket* m_packet = nullptr;
    bool m_initialized = false;
    int m_frameCount = 0;
    QMutex m_mutex;
};

#endif