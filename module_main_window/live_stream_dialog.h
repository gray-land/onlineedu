#ifndef LIVE_STREAM_DIALOG_H
#define LIVE_STREAM_DIALOG_H

#include <QDialog>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QVideoFrame>
#include <QLabel>
#include <QCloseEvent>
#include <QResizeEvent>
#include <QDir>
#include <QLineEdit>
#include <QPushButton>
#include <QPlainTextEdit>
#include "global_def.h"

namespace Ui {
class LiveStreamDialog;
}

class AudioVideoCapture;
class StreamRecorder;
class QmlEngineWrap;
class TcpClient;
class VideoCompositor;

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
    void onViewOnlineClicked();
    void onUserListReceived(const QJsonArray& users);
    void onCameraBtnClicked();
    void onMicBtnClicked();
    void onCompositedFrame(const QVideoFrame &frame);

    void onCaptureError(const QString &error);
    void onRecorderError(const QString &error);
    void onPlayerError(QMediaPlayer::Error error);
    void onRecordingCompleted(const QString& filePath, qint64 fileSize, qint64 duration);

    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);

    void updateViewerCount();
    void monitorPlayerState();
    void updatePipLayout();
    void tryLoadDocumentOverlay();

    void on_sendDanmuBtn_clicked();
    void onDanmuReceived(const QString& nickname, const QString& content, const QString& color);

protected:
    void resizeEvent(QResizeEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void setupUiByMode();
    void loadTeacherCourses();
    void startPlayer(const QString &source, bool isNetwork);
    QString generateRecordFilePath() const;
    int currentCourseId() const;
    void setupWhiteboardAndDanmu();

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
    bool m_isClosing;
    int m_currentLiveId;
    int m_viewerCount;
    QTimer *m_viewerTimer;
    QTimer *m_playerMonitorTimer;

    QmlEngineWrap* m_qmlEngine;
    TcpClient* m_tcpClient;
    QLineEdit* m_danmuInput;
    QPushButton* m_sendDanmuBtn;
    QPlainTextEdit* m_danmuLog;

    VideoCompositor* m_compositor;
    bool m_cameraEnabled;
};

#endif // LIVE_STREAM_DIALOG_H