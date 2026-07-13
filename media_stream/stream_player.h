#ifndef STREAM_PLAYER_H
#define STREAM_PLAYER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoSink>
#include <QVideoWidget>
#include <QUrl>
#include <QString>

class StreamPlayer : public QObject
{
    Q_OBJECT

public:
    enum PlayerState {
        Idle,
        Playing,
        Paused,
        Stopped,
        Buffering,
        Error
    };

    enum PlayMode {
        LocalFileMode,
        NetworkStreamMode
    };

    explicit StreamPlayer(QObject *parent = nullptr);
    ~StreamPlayer();

    bool playLocalFile(const QString &filePath);
    bool playNetworkStream(const QString &streamUrl);

    void stop();
    void pause();
    void resume();

    void setVideoSink(QVideoSink *sink);
    QVideoSink* videoSink() const;

    void setVideoOutput(QVideoWidget *widget);

    qint64 duration() const;
    qint64 position() const;
    void setPosition(qint64 position);

    int volume() const;
    void setVolume(int volume);

    qreal playbackRate() const;
    void setPlaybackRate(qreal rate);

    bool isMuted() const;
    void setMuted(bool muted);

    PlayerState playerState() const;
    PlayMode playMode() const;

    static bool checkFileExists(const QString &filePath);

signals:
    void playerStateChanged(PlayerState state);
    void playModeChanged(PlayMode mode);
    void started();
    void paused();
    void stopped();
    void finished();
    void buffering(int progress);
    void durationChanged(qint64 duration);
    void positionChanged(qint64 position);
    void volumeChanged(int volume);
    void playbackRateChanged(qreal rate);
    void mutedChanged(bool muted);
    void errorOccurred(const QString &error);
    void networkDisconnected();
    void streamStarted();
    void streamFailed();

private slots:
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onDurationChanged(qint64 duration);
    void onPositionChanged(qint64 position);
    void onErrorOccurred(QMediaPlayer::Error error);
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);

private:
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    QVideoSink *m_videoSink;
    PlayerState m_state;
    PlayMode m_playMode;
    QString m_currentPath;
    bool m_stoppedByUser = false;  // 防止 stop()→StoppedState→自动重启的死循环
};

#endif // STREAM_PLAYER_H