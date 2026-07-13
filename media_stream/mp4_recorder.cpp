#include "mp4_recorder.h"
#include <QStorageInfo>

Mp4Recorder::Mp4Recorder(QObject *parent) : QObject(parent)
{
}

Mp4Recorder::~Mp4Recorder()
{
    stop();
}

bool Mp4Recorder::start(const QString& filePath, int videoWidth, int videoHeight, int fps,
                        int audioSampleRate, int audioChannels)
{
    QMutexLocker locker(&m_mutex);

    if (m_isRecording) {
        stop();
    }

    if (!checkDiskSpace(100 * 1024 * 1024)) {
        emit errorOccurred(4003, "Insufficient disk space");
        return false;
    }

    m_filePath = filePath;
    m_videoWidth = videoWidth;
    m_videoHeight = videoHeight;
    m_fps = fps;
    m_audioSampleRate = audioSampleRate;
    m_audioChannels = audioChannels;

    avformat_network_init();

    if (avformat_alloc_output_context2(&m_fmtCtx, nullptr, "mp4", filePath.toUtf8().constData()) < 0) {
        emit errorOccurred(4001, "Failed to create output context");
        return false;
    }

    m_videoStream = avformat_new_stream(m_fmtCtx, nullptr);
    if (!m_videoStream) {
        emit errorOccurred(4001, "Failed to create video stream");
        return false;
    }

    AVCodecParameters* videoParams = m_videoStream->codecpar;
    videoParams->codec_id = AV_CODEC_ID_H264;
    videoParams->codec_type = AVMEDIA_TYPE_VIDEO;
    videoParams->width = videoWidth;
    videoParams->height = videoHeight;
    videoParams->format = AV_PIX_FMT_YUV420P;
    m_videoStream->time_base = {1, fps};

    m_audioStream = avformat_new_stream(m_fmtCtx, nullptr);
    if (!m_audioStream) {
        emit errorOccurred(4001, "Failed to create audio stream");
        return false;
    }

    AVCodecParameters* audioParams = m_audioStream->codecpar;
    audioParams->codec_id = AV_CODEC_ID_AAC;
    audioParams->codec_type = AVMEDIA_TYPE_AUDIO;
    audioParams->sample_rate = audioSampleRate;
    av_channel_layout_default(&audioParams->ch_layout, audioChannels);
    audioParams->format = AV_SAMPLE_FMT_FLTP;

    if (!(m_fmtCtx->oformat->flags & AVFMT_NOFILE)) {
        if (avio_open(&m_fmtCtx->pb, filePath.toUtf8().constData(), AVIO_FLAG_WRITE) < 0) {
            emit errorOccurred(4002, "Failed to open output file");
            return false;
        }
    }

    if (avformat_write_header(m_fmtCtx, nullptr) < 0) {
        emit errorOccurred(4002, "Failed to write header");
        return false;
    }

    m_isRecording = true;
    m_isPaused = false;
    emit recordStatusChanged(0);

    return true;
}

void Mp4Recorder::stop()
{
    QMutexLocker locker(&m_mutex);

    if (!m_isRecording && !m_isPaused) {
        return;
    }

    m_isRecording = false;
    m_isPaused = false;

    if (m_fmtCtx) {
        av_write_trailer(m_fmtCtx);

        if (!(m_fmtCtx->oformat->flags & AVFMT_NOFILE)) {
            avio_closep(&m_fmtCtx->pb);
        }

        avformat_free_context(m_fmtCtx);
        m_fmtCtx = nullptr;
    }

    m_videoStream = nullptr;
    m_audioStream = nullptr;
    emit recordStatusChanged(2);
}

void Mp4Recorder::pause()
{
    QMutexLocker locker(&m_mutex);

    if (m_isRecording && !m_isPaused) {
        m_isPaused = true;
        emit recordStatusChanged(1);
    }
}

void Mp4Recorder::resume()
{
    QMutexLocker locker(&m_mutex);

    if (m_isRecording && m_isPaused) {
        m_isPaused = false;
        emit recordStatusChanged(0);
    }
}

bool Mp4Recorder::isRecording() const
{
    return m_isRecording || m_isPaused;
}

bool Mp4Recorder::isPaused() const
{
    return m_isPaused;
}

bool Mp4Recorder::writeVideo(AVPacket* packet)
{
    QMutexLocker locker(&m_mutex);

    if (!m_isRecording || m_isPaused || !m_fmtCtx || !m_videoStream) {
        return false;
    }

    if (!checkDiskSpace(packet->size)) {
        emit errorOccurred(4003, "Insufficient disk space");
        return false;
    }

    AVPacket pkt = *packet;
    pkt.stream_index = m_videoStream->index;

    if (av_interleaved_write_frame(m_fmtCtx, &pkt) < 0) {
        emit errorOccurred(4002, "Failed to write video frame");
        return false;
    }

    return true;
}

bool Mp4Recorder::writeAudio(AVPacket* packet)
{
    QMutexLocker locker(&m_mutex);

    if (!m_isRecording || m_isPaused || !m_fmtCtx || !m_audioStream) {
        return false;
    }

    if (!checkDiskSpace(packet->size)) {
        emit errorOccurred(4003, "Insufficient disk space");
        return false;
    }

    AVPacket pkt = *packet;
    pkt.stream_index = m_audioStream->index;

    if (av_interleaved_write_frame(m_fmtCtx, &pkt) < 0) {
        emit errorOccurred(4002, "Failed to write audio frame");
        return false;
    }

    return true;
}

bool Mp4Recorder::checkDiskSpace(qint64 requiredBytes)
{
    QFileInfo fileInfo(m_filePath);
    QStorageInfo storageInfo(fileInfo.path());

    if (!storageInfo.isValid()) {
        return true;
    }

    return (storageInfo.bytesAvailable() > requiredBytes);
}