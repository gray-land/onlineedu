#ifndef LIVE_STREAM_DIALOG_H
#define LIVE_STREAM_DIALOG_H

#include <QDialog>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QLabel>
#include <QResizeEvent>
#include "global_def.h"

namespace Ui {
class LiveStreamDialog;
}

class AudioVideoCapture;
class StreamRecorder;

class LiveStreamDialog : public QDialog {
    Q_OBJECT

public:
    enum StreamMode {
        TeacherLiveMode,
        StudentWatchMode,
        PlaybackMode
    };

    explicit LiveStreamDialog(UserRole role, StreamMode mode,
                              int teacherId = -1,
                              const QString &source = QString(),
                              QWidget *parent = nullptr);
    ~LiveStreamDialog();

private slots:
    void onToggleLiveClicked();
    void onToggleRecordClicked();
    void onCloseClicked();
    void onImportDocClicked();

    void onCaptureError(const QString &error);
    void onRecorderError(const QString &error);
    void onPlayerError(QMediaPlayer::Error error);
    void onRecordingCompleted(const QString& filePath, qint64 fileSize, qint64 duration);

    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);

    void updateViewerCount();
    void monitorPlayerState();
    void updatePipLayout();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void setupUiByMode();
    void loadTeacherCourses();
    void startPlayer(const QString &source, bool isNetwork);
    QString generateRecordFilePath() const;
    int currentCourseId() const;

    Ui::LiveStreamDialog *ui;
    UserRole m_role;
    StreamMode m_mode;
    QString m_source;
    int m_teacherId;

    AudioVideoCapture *m_capture;
    StreamRecorder *m_recorder;
    QMediaPlayer *m_mediaPlayer;
    QAudioOutput *m_audioOutput;

    QVideoWidget *m_pipWidget;
    QLabel *m_docLabel;
    QString m_importedDocPath;
    bool m_showingDoc;

    bool m_isLiving;
    bool m_isRecording;
    int m_currentLiveId;
    int m_viewerCount;
    QTimer *m_viewerTimer;
    QTimer *m_playerMonitorTimer;
};

#endif // LIVE_STREAM_DIALOG_H