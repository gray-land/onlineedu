#ifndef STREAM_RECORDER_H
#define STREAM_RECORDER_H

#include <QObject>
#include <QMediaRecorder>
#include <QMediaFormat>
#include <QUrl>
#include "audio_video_capture.h"

class StreamRecorder : public QObject
{
    Q_OBJECT

public:
    explicit StreamRecorder(AudioVideoCapture *capture, QObject *parent = nullptr);
    ~StreamRecorder();

    bool startRecording(const QString &filePath);
    void stopRecording();
    bool isRecording() const;

    qint64 duration() const;

signals:
    void recordingStarted();
    void recordingStopped();
    void durationChanged(qint64 duration);
    void errorOccurred(const QString &error);

private slots:
    void onRecorderStateChanged(QMediaRecorder::RecorderState state);
    void onDurationChanged(qint64 duration);
    void onErrorOccurred(QMediaRecorder::Error error);

private:
    QMediaRecorder *m_recorder;
    AudioVideoCapture *m_capture;
    bool m_isRecording;
};

#endif // STREAM_RECORDER_H
