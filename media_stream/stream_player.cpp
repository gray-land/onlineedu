#include "stream_player.h"
#include <QFile>
#include <QDebug>

StreamPlayer::StreamPlayer(QObject *parent)
    : QObject(parent),
      m_player(nullptr),
      m_audioOutput(nullptr),
      m_videoSink(nullptr),
      m_state(Idle),
      m_playMode(LocalFileMode)
{
    m_player = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    m_player->setAudioOutput(m_audioOutput);

    connect(m_player, &QMediaPlayer::mediaStatusChanged,
            this, &StreamPlayer::onMediaStatusChanged);
    connect(m_player, &QMediaPlayer::durationChanged,
            this, &StreamPlayer::onDurationChanged);
    connect(m_player, &QMediaPlayer::positionChanged,
            this, &StreamPlayer::onPositionChanged);
    connect(m_player, &QMediaPlayer::errorOccurred,
            this, &StreamPlayer::onErrorOccurred);
    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &StreamPlayer::onPlaybackStateChanged);
}

StreamPlayer::~StreamPlayer()
{
    stop();
}

bool StreamPlayer::playLocalFile(const QString &filePath)
{
    if (!checkFileExists(filePath)) {
        emit errorOccurred("视频文件不存在: " + filePath);
        return false;
    }

    m_playMode = LocalFileMode;
    m_currentPath = filePath;
    emit playModeChanged(LocalFileMode);

    m_player->setSource(QUrl::fromLocalFile(filePath));
    m_player->play();

    return true;
}

bool StreamPlayer::playNetworkStream(const QString &streamUrl)
{
    if (streamUrl.isEmpty()) {
        emit errorOccurred("直播地址为空");
        return false;
    }

m_stoppedByUser = false;
    m_playMode = NetworkStreamMode;
    m_currentPath = streamUrl;
    emit playModeChanged(NetworkStreamMode);

    m_player->setSource(QUrl(streamUrl));
    m_player->play();

    return true;
}

void StreamPlayer::stop()
{
    if (m_player) {
        m_stoppedByUser = true;
        m_currentPath.clear();
        m_player->stop();
        m_state = Stopped;
        emit playerStateChanged(Stopped);
        emit stopped();
    }
}

void StreamPlayer::pause()
{
    if (m_player && m_state == Playing) {
        m_player->pause();
    }
}

void StreamPlayer::resume()
{
    if (m_player && m_state == Paused) {
        m_player->play();
    }
}

void StreamPlayer::setVideoSink(QVideoSink *sink)
{
    m_videoSink = sink;
    if (m_player) {
        m_player->setVideoSink(sink);
    }
}

QVideoSink* StreamPlayer::videoSink() const
{
    return m_videoSink;
}

void StreamPlayer::setVideoOutput(QVideoWidget *widget)
{
    if (m_player) {
        m_player->setVideoOutput(widget);
    }
}

qint64 StreamPlayer::duration() const
{
    if (m_player)
        return m_player->duration();
    return 0;
}

qint64 StreamPlayer::position() const
{
    if (m_player)
        return m_player->position();
    return 0;
}

void StreamPlayer::setPosition(qint64 position)
{
    if (m_player)
        m_player->setPosition(position);
}

int StreamPlayer::volume() const
{
    if (m_audioOutput)
        return m_audioOutput->volume() * 100;
    return 0;
}

void StreamPlayer::setVolume(int volume)
{
    if (m_audioOutput) {
        m_audioOutput->setVolume(volume / 100.0);
        emit volumeChanged(volume);
    }
}

qreal StreamPlayer::playbackRate() const
{
    if (m_player)
        return m_player->playbackRate();
    return 1.0;
}

void StreamPlayer::setPlaybackRate(qreal rate)
{
    if (m_player) {
        m_player->setPlaybackRate(rate);
        emit playbackRateChanged(rate);
    }
}

bool StreamPlayer::isMuted() const
{
    if (m_audioOutput)
        return m_audioOutput->isMuted();
    return false;
}

void StreamPlayer::setMuted(bool muted)
{
    if (m_audioOutput) {
        m_audioOutput->setMuted(muted);
        emit mutedChanged(muted);
    }
}

StreamPlayer::PlayerState StreamPlayer::playerState() const
{
    return m_state;
}

StreamPlayer::PlayMode StreamPlayer::playMode() const
{
    return m_playMode;
}

bool StreamPlayer::checkFileExists(const QString &filePath)
{
    QFile file(filePath);
    return file.exists();
}

void StreamPlayer::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    qDebug() << "Media status changed:" << status << "-" << m_currentPath;
    
    switch (status) {
    case QMediaPlayer::BufferingMedia:
        m_state = Buffering;
        emit playerStateChanged(Buffering);
        if (m_player) {
            emit buffering(m_player->bufferProgress());
        }
        break;
    case QMediaPlayer::BufferedMedia:
        if (m_playMode == NetworkStreamMode) {
            emit streamStarted();
        }
        break;
    case QMediaPlayer::EndOfMedia:
        qDebug() << "End of media reached, looping...";
        emit finished();
        m_player->setPosition(0);
        m_player->play();
        break;
    case QMediaPlayer::InvalidMedia:
        m_state = Error;
        emit playerStateChanged(Error);
        if (m_playMode == NetworkStreamMode) {
            emit streamFailed();
            emit networkDisconnected();
        }
        break;
    case QMediaPlayer::NoMedia:
        m_state = Idle;
        emit playerStateChanged(Idle);
        break;
    case QMediaPlayer::LoadedMedia:
        qDebug() << "Media loaded, duration:" << m_player->duration();
        break;
    case QMediaPlayer::LoadingMedia:
        qDebug() << "Loading media...";
        break;
    default:
        break;
    }
}

void StreamPlayer::onDurationChanged(qint64 duration)
{
    emit durationChanged(duration);
}

void StreamPlayer::onPositionChanged(qint64 position)
{
    emit positionChanged(position);
}

void StreamPlayer::onErrorOccurred(QMediaPlayer::Error error)
{
    if (m_player) {
        QString errorMsg = m_player->errorString();
        qWarning() << "MediaPlayer error:" << error << "-" << errorMsg;
        emit errorOccurred(errorMsg);
        m_state = Error;
        emit playerStateChanged(Error);

        if (m_playMode == NetworkStreamMode) {
            emit streamFailed();
            emit networkDisconnected();
        }
    }
}

void StreamPlayer::onPlaybackStateChanged(QMediaPlayer::PlaybackState state)
{
    qDebug() << "Playback state changed:" << state << "-" << m_currentPath;
    
    switch (state) {
    case QMediaPlayer::PlayingState:
        m_state = Playing;
        emit playerStateChanged(Playing);
        emit started();
        break;
    case QMediaPlayer::PausedState:
        m_state = Paused;
        emit playerStateChanged(Paused);
        emit paused();
        break;
    case QMediaPlayer::StoppedState:
        qDebug() << "Player stopped unexpectedly, attempting to restart...";
        m_state = Stopped;
        emit playerStateChanged(Stopped);
        emit stopped();

        if (!m_stoppedByUser && !m_currentPath.isEmpty() && m_playMode == LocalFileMode) {
            qDebug() << "Restarting playback of:" << m_currentPath;
            m_player->setSource(QUrl::fromLocalFile(m_currentPath));
            m_player->play();
        }
        break;
    default:
        break;
    }
}