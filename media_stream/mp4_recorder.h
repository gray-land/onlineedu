#ifndef MP4_RECORDER_H
#define MP4_RECORDER_H

#include <QObject>
#include <QMutex>
#include <QFile>
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
}

class Mp4Recorder : public QObject
{
    Q_OBJECT
public:
    explicit Mp4Recorder(QObject *parent = nullptr);
    ~Mp4Recorder();

    bool start(const QString& filePath, int videoWidth, int videoHeight, int fps,
               int audioSampleRate, int audioChannels);
    void stop();
    void pause();
    void resume();
    bool isRecording() const;
    bool isPaused() const;

    bool writeVideo(AVPacket* packet);
    bool writeAudio(AVPacket* packet);

signals:
    void recordStatusChanged(int status);
    void errorOccurred(int errorCode, const QString& message);

private:
    bool checkDiskSpace(qint64 requiredBytes);

    AVFormatContext* m_fmtCtx = nullptr;
    AVStream* m_videoStream = nullptr;
    AVStream* m_audioStream = nullptr;
    QString m_filePath;
    bool m_isRecording = false;
    bool m_isPaused = false;
    QMutex m_mutex;
    int m_videoWidth = 0;
    int m_videoHeight = 0;
    int m_fps = 30;
    int m_audioSampleRate = 44100;
    int m_audioChannels = 2;
};

#endif