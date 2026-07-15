#ifndef STREAM_RECORDER_H
#define STREAM_RECORDER_H

#pragma once

#include <QObject>
#include <QMediaRecorder>
#include <QMediaFormat>
#include <QUrl>
#include <QString>
#include <QDateTime>
#include <QtGlobal>
#include <QVideoFrameInput>
#include <QVideoFrame>
#include <QQuickWidget>
#include <QTimer>

class AudioVideoCapture;

struct RecordFileInfo;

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

    void setWhiteboardWidget(QQuickWidget *widget);

    RecorderState recorderState() const;

    QString currentVideoPath() const;
    qint64 currentDuration() const;
    qint64 fileSize() const;

    // Deferred DB save: call after stopRecording() returns
    void saveRecordToDatabase();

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
    void onRecordFrame();

private:
    QMediaRecorder *m_recorder;
    AudioVideoCapture *m_capture;
    QQuickWidget *m_whiteboardWidget;
    RecorderState m_state;
    QString m_currentVideoPath;
    int m_currentCourseId;

    QMediaCaptureSession *m_recordSession;
    QVideoFrameInput *m_videoInput;
    QTimer *m_recordTimer;

    // Deferred DB save metadata
    QString m_pendingVideoPath;
    qint64 m_pendingFileSize;
    qint64 m_pendingDuration;
    bool m_hasPendingRecord;
};

#endif // STREAM_RECORDER_H