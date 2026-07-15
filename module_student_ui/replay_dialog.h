#ifndef REPLAY_DIALOG_H
#define REPLAY_DIALOG_H

#include <QDialog>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QSlider>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QTimer>
#include <QCloseEvent>
#include "global_def.h"

namespace Ui {
class ReplayDialog;
}

class ReplayDialog : public QDialog {
    Q_OBJECT

public:
    explicit ReplayDialog(int courseId, const QString& courseName,
                          const RecordFileInfo& record, const UserInfo& user,
                          QWidget *parent = nullptr);
    ~ReplayDialog();

private slots:
    void onPlayPauseClicked();
    void onSeekSliderMoved(int position);
    void onSpeedChanged(int index);
    void updatePosition(qint64 position);
    void updateDuration(qint64 duration);
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void saveProgress();
    void onSkipBackwardClicked();
    void onSkipForwardClicked();

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void setupUi();
    void loadProgress();
    QString formatTime(qint64 milliseconds);
    QString progressKey() const;

    Ui::ReplayDialog *ui;
    int m_courseId;
    QString m_courseName;
    RecordFileInfo m_record;
    UserInfo m_user;

    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    QVideoWidget *m_videoWidget;
    QSlider *m_progressSlider;
    QPushButton *m_playPauseBtn;
    QComboBox *m_speedCombo;
    QLabel *m_timeLabel;
    QPushButton *m_skipBackwardBtn;
    QPushButton *m_skipForwardBtn;

    QTimer *m_progressTimer;
    bool m_isPlaying;
};

#endif // REPLAY_DIALOG_H