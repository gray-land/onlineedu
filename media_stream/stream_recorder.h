#ifndef STREAM_RECORDER_H
#define STREAM_RECORDER_H

#include <QObject>
#include <QMediaRecorder>
#include <QMediaFormat>
#include <QUrl>
#include <QString>
#include <QtGlobal>

class AudioVideoCapture;

class StreamRecorder : public QObject
{
    Q_OBJECT

public:
    enum RecorderState {
        Idle,
        Recording,
        Paused,
        Error
    };

    explicit StreamRecorder(AudioVideoCapture *capture, QObject *parent = nullptr);
    ~StreamRecorder();

    static QString generateRecordFolderPath();
    static QString generateVideoFileName(int courseId);
    static bool checkDiskSpace(qint64 requiredBytes = 1024 * 1024 * 100);

    bool startRecording(int courseId);
    void pauseRecording();
    void resumeRecording();
    void stopRecording();

    RecorderState recorderState() const;

    QString currentVideoPath() const;
    qint64 currentDuration() const;
    qint64 fileSize() const;

signals:
    void recorderStateChanged(RecorderState state);
    void recordingStarted();
    void recordingPaused();
    void recordingResumed();
    void recordingStopped();
    void durationChanged(qint64 duration);
    void recordingCompleted(const QString &videoPath, qint64 fileSize, qint64 duration);
    void errorOccurred(const QString &error);

private slots:
    void onRecorderStateChanged(QMediaRecorder::RecorderState state);
    void onDurationChanged(qint64 duration);
    void onErrorOccurred(QMediaRecorder::Error error);

private:
    QMediaRecorder *m_recorder;
    AudioVideoCapture *m_capture;
    RecorderState m_state;
    QString m_currentVideoPath;
    int m_currentCourseId;
};

#endif // STREAM_RECORDER_H