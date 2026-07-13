#include "rtmp_pusher.h"

RtmpPusher::RtmpPusher(QObject *parent) : QObject(parent)
{
    m_reconnectTimer = new QTimer(this);
    connect(m_reconnectTimer, &QTimer::timeout, this, &RtmpPusher::onReconnectTimer);
    m_reconnectTimer->setSingleShot(true);
}

RtmpPusher::~RtmpPusher()
{
    stop();
}

bool RtmpPusher::start(const QString& url)
{
    QMutexLocker locker(&m_mutex);

    if (m_isPushing) {
        stop();
    }

    m_url = url;
    m_isReconnecting = false;
    m_reconnectCount = 0;

    emit streamStatusChanged(0);

    if (!connectRtmp(url)) {
        emit errorOccurred(3001, "Failed to connect to RTMP server");
        return false;
    }

    m_isPushing = true;
    emit streamStatusChanged(1);

    return true;
}

void RtmpPusher::stop()
{
    QMutexLocker locker(&m_mutex);

    m_reconnectTimer->stop();
    m_isPushing = false;
    m_isReconnecting = false;

    disconnectRtmp();
    emit streamStatusChanged(2);
}

bool RtmpPusher::isPushing() const
{
    return m_isPushing;
}

bool RtmpPusher::sendVideo(AVPacket* packet)
{
    QMutexLocker locker(&m_mutex);

    if (!m_isPushing || !m_fmtCtx || !m_videoStream) {
        return false;
    }

    AVPacket pkt = *packet;
    pkt.stream_index = m_videoStream->index;

    if (av_interleaved_write_frame(m_fmtCtx, &pkt) < 0) {
        emit streamStatusChanged(2);
        if (!m_isReconnecting) {
            m_isReconnecting = true;
            m_reconnectTimer->start(3000);
            emit streamStatusChanged(3);
        }
        return false;
    }

    return true;
}

bool RtmpPusher::sendAudio(AVPacket* packet)
{
    QMutexLocker locker(&m_mutex);

    if (!m_isPushing || !m_fmtCtx || !m_audioStream) {
        return false;
    }

    AVPacket pkt = *packet;
    pkt.stream_index = m_audioStream->index;

    if (av_interleaved_write_frame(m_fmtCtx, &pkt) < 0) {
        emit streamStatusChanged(2);
        if (!m_isReconnecting) {
            m_isReconnecting = true;
            m_reconnectTimer->start(3000);
            emit streamStatusChanged(3);
        }
        return false;
    }

    return true;
}

bool RtmpPusher::connectRtmp(const QString& url)
{
    avformat_network_init();

    if (avformat_alloc_output_context2(&m_fmtCtx, nullptr, "flv", url.toUtf8().constData()) < 0) {
        return false;
    }

    if (!(m_fmtCtx->oformat->flags & AVFMT_NOFILE)) {
        if (avio_open(&m_fmtCtx->pb, url.toUtf8().constData(), AVIO_FLAG_WRITE) < 0) {
            avformat_free_context(m_fmtCtx);
            m_fmtCtx = nullptr;
            return false;
        }
    }

    m_videoStream = avformat_new_stream(m_fmtCtx, nullptr);
    if (!m_videoStream) {
        disconnectRtmp();
        return false;
    }

    AVCodecParameters* videoParams = m_videoStream->codecpar;
    videoParams->codec_id = AV_CODEC_ID_H264;
    videoParams->codec_type = AVMEDIA_TYPE_VIDEO;

    m_audioStream = avformat_new_stream(m_fmtCtx, nullptr);
    if (!m_audioStream) {
        disconnectRtmp();
        return false;
    }

    AVCodecParameters* audioParams = m_audioStream->codecpar;
    audioParams->codec_id = AV_CODEC_ID_AAC;
    audioParams->codec_type = AVMEDIA_TYPE_AUDIO;

    if (avformat_write_header(m_fmtCtx, nullptr) < 0) {
        disconnectRtmp();
        return false;
    }

    return true;
}

void RtmpPusher::disconnectRtmp()
{
    if (m_fmtCtx) {
        if (m_isPushing) {
            av_write_trailer(m_fmtCtx);
        }

        if (!(m_fmtCtx->oformat->flags & AVFMT_NOFILE)) {
            avio_closep(&m_fmtCtx->pb);
        }

        avformat_free_context(m_fmtCtx);
        m_fmtCtx = nullptr;
    }

    m_videoStream = nullptr;
    m_audioStream = nullptr;
}

void RtmpPusher::onReconnectTimer()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isPushing) {
        return;
    }

    m_reconnectCount++;
    emit streamStatusChanged(3);

    if (connectRtmp(m_url)) {
        m_isReconnecting = false;
        m_reconnectCount = 0;
        emit streamStatusChanged(1);
    } else if (m_reconnectCount < 10) {
        m_reconnectTimer->start(3000 * m_reconnectCount);
    } else {
        m_isPushing = false;
        m_isReconnecting = false;
        emit errorOccurred(3003, "Max reconnection attempts exceeded");
        emit streamStatusChanged(2);
    }
}