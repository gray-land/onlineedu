#ifndef AUDIO_ENCODER_H
#define AUDIO_ENCODER_H

#include <QObject>
#include <QMutex>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/avutil.h>
#include <libswresample/swresample.h>
}

class AudioEncoder : public QObject
{
    Q_OBJECT
public:
    explicit AudioEncoder(QObject *parent = nullptr);
    ~AudioEncoder();

    bool init(int sampleRate, int channels, int bitrateKbps);
    void release();
    bool isInitialized() const;
    bool encode(uint8_t* data, int size);

    AVCodecContext* codecContext() const;

signals:
    void encoded(void* packet);
    void errorOccurred(int errorCode, const QString& message);

private:
    AVCodecContext* m_codecCtx = nullptr;
    SwrContext* m_swrCtx = nullptr;
    AVFrame* m_frame = nullptr;
    AVPacket* m_packet = nullptr;
    bool m_initialized = false;
    int m_frameCount = 0;
    QMutex m_mutex;
};

#endif