#include "stream_player.h"

StreamPlayer::StreamPlayer(QObject *parent)
    : QObject(parent),
      m_player(nullptr),
      m_videoWidget(nullptr)
{
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(new QAudioOutput(this));

    connect(m_player, &QMediaPlayer::mediaStatusChanged,
            this, &StreamPlayer::onMediaStatusChanged);
    connect(m_player, &QMediaPlayer::durationChanged,
            this, &StreamPlayer::onDurationChanged);
    connect(m_player, &QMediaPlayer::positionChanged,
            this, &StreamPlayer::onPositionChanged);
    connect(m_player, &QMediaPlayer::errorOccurred,
            this, &StreamPlayer::onErrorOccurred);
}

StreamPlayer::~StreamPlayer()
{
    stop();
}

bool StreamPlayer::playLocalFile(const QString &filePath)
{
    m_player->setSource(QUrl::fromLocalFile(filePath));
    m_player->play();
    return true;
}

bool StreamPlayer::playNetworkStream(const QString &streamUrl)
{
    m_player->setSource(QUrl(streamUrl));
    m_player->play();
    return true;
}

void StreamPlayer::stop()
{
    if (m_player) {
        m_player->stop();
        emit stopped();
    }
}

void StreamPlayer::pause()
{
    if (m_player && m_player->isPlaying()) {
        m_player->pause();
        emit paused();
    }
}

void StreamPlayer::resume()
{
    if (m_player && !m_player->isPlaying()) {
        m_player->play();
        emit started();
    }
}

void StreamPlayer::setVideoOutput(QVideoWidget *widget)
{
    m_videoWidget = widget;
    m_player->setVideoOutput(widget);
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
    QAudioOutput *audioOutput = m_player->audioOutput();
    if (audioOutput)
        return audioOutput->volume() * 100;
    return 0;
}

void StreamPlayer::setVolume(int volume)
{
    QAudioOutput *audioOutput = m_player->audioOutput();
    if (audioOutput)
        audioOutput->setVolume(volume / 100.0);
}

bool StreamPlayer::isPlaying() const
{
    return m_player && m_player->isPlaying();
}

bool StreamPlayer::isPaused() const
{
    return m_player && m_player->playbackState() == QMediaPlayer::PausedState;
}

void StreamPlayer::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if (status == QMediaPlayer::EndOfMedia) {
        emit finished();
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
    Q_UNUSED(error);
    if (m_player) {
        emit errorOccurred(m_player->errorString());
    }
}
