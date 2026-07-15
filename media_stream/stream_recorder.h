#ifndef STREAM_RECORDER_H
#define STREAM_RECORDER_H

#pragma once

#include <QObject>
#include <QMediaRecorder>
#include <QMediaFormat>
#include <QMediaCaptureSession>
#include <QVideoFrameInput>
#include <QVideoFrame>
#include <QVideoFrameFormat>
#include <QUrl>
#include <QString>
#include <QDateTime>
#include <QTimer>
#include <QtGlobal>

class QQuickWidget;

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

    explicit StreamRecorder(QObject *parent = nullptr);
    ~StreamRecorder();

    void setWhiteboardSource(QQuickWidget *widget);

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
    void grabWhiteboardFrame();

private:
    QMediaRecorder *m_recorder;
    QMediaCaptureSession *m_recordSession;
    QVideoFrameInput *m_videoInput;
    QQuickWidget *m_whiteboardWidget;
    QTimer *m_frameTimer;
    RecorderState m_state;
    QString m_currentVideoPath;
    int m_currentCourseId;
    QImage m_lastFrame;  // Keep alive for QVideoFrame reference
};

#endif // STREAM_RECORDER_H