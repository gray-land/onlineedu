#ifndef AUDIO_DEVICE_H
#define AUDIO_DEVICE_H

#include <QObject>
#include <QAudioDevice>
#include <QMediaCaptureSession>
#include <QAudioInput>
#include <QAudioSink>
#include <QMutex>
#include <QByteArray>
#include <QDateTime>
#include "frame_queue.h"

struct AudioFrame {
    QByteArray data;
    qint64 timestamp;
    int sampleRate;
    int channels;
    int sampleSize;
};

class AudioDevice : public QObject
{
    Q_OBJECT
public:
    explicit AudioDevice(QObject *parent = nullptr);
    ~AudioDevice();

    QList<QAudioDevice> enumerateDevices();
    QList<int> getSupportedSampleRates(const QAudioDevice& device);

    bool open(int devId, int sampleRate = 44100, int channels = 2, int sampleSize = 16);
    void close();
    bool isOpen() const;

    FrameQueue<AudioFrame>& frameQueue();

signals:
    void deviceStatusChanged(int status);
    void errorOccurred(int errorCode, const QString& message);
    void frameAvailable();

private:
    QAudioInput* m_audioInput = nullptr;
    QMediaCaptureSession m_captureSession;
    QAudioSink* m_audioSink = nullptr;
    FrameQueue<AudioFrame> m_frameQueue;
    QMutex m_mutex;
    bool m_isOpen = false;
    int m_sampleRate = 44100;
    int m_channels = 2;
    int m_sampleSize = 16;
};

#endif