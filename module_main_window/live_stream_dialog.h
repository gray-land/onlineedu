#ifndef LIVE_STREAM_DIALOG_H
#define LIVE_STREAM_DIALOG_H

#include <QDialog>
#include "global_def.h"

namespace Ui {
class LiveStreamDialog;
}

class AudioVideoCapture;
class StreamRecorder;
class StreamPlayer;

class LiveStreamDialog : public QDialog {
    Q_OBJECT

public:
    enum StreamMode {
        TeacherLiveMode,    // 教师直播：采集 + 录制
        StudentWatchMode,   // 学生观看：仅播放网络流
        PlaybackMode        // 录播回放：播放本地文件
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

    void onCaptureError(const QString &error);
    void onRecorderError(const QString &error);
    void onPlayerError(const QString &error);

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
    StreamPlayer *m_player;

    bool m_isLiving;
    bool m_isRecording;
};

#endif // LIVE_STREAM_DIALOG_H
