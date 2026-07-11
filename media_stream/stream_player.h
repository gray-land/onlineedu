#ifndef STREAM_PLAYER_H
#define STREAM_PLAYER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVideoWidget>
#include <QUrl>

class StreamPlayer : public QObject
{
    Q_OBJECT

public:
    explicit StreamPlayer(QObject *parent = nullptr);
    ~StreamPlayer();

    bool playLocalFile(const QString &filePath);
    bool playNetworkStream(const QString &streamUrl);
    void stop();
    void pause();
    void resume();

    void setVideoOutput(QVideoWidget *widget);

    qint64 duration() const;
    qint64 position() const;
    void setPosition(qint64 position);

    int volume() const;
    void setVolume(int volume);

    bool isPlaying() const;
    bool isPaused() const;

signals:
    void started();
    void paused();
    void stopped();
    void finished();
    void durationChanged(qint64 duration);
    void positionChanged(qint64 position);
    void errorOccurred(const QString &error);

private slots:
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onDurationChanged(qint64 duration);
    void onPositionChanged(qint64 position);
    void onErrorOccurred(QMediaPlayer::Error error);

private:
    QMediaPlayer *m_player;
    QVideoWidget *m_videoWidget;
};

#endif // STREAM_PLAYER_H
