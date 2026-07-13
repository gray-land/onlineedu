#include "audio_encoder.h"

AudioEncoder::AudioEncoder(QObject *parent) : QObject(parent)
{
}

AudioEncoder::~AudioEncoder()
{
    release();
}

bool AudioEncoder::init(int sampleRate, int channels, int bitrateKbps)
{
    QMutexLocker locker(&m_mutex);

    if (m_initialized) {
        release();
    }

    const AVCodec* codec = avcodec_find_encoder(AV_CODEC_ID_AAC);
    if (!codec) {
        emit errorOccurred(2001, "AAC encoder not found");
        return false;
    }

    m_codecCtx = avcodec_alloc_context3(codec);
    if (!m_codecCtx) {
        emit errorOccurred(2001, "Failed to allocate codec context");
        return false;
    }

    m_codecCtx->sample_rate = sampleRate;
    av_channel_layout_default(&m_codecCtx->ch_layout, channels);
    m_codecCtx->bit_rate = bitrateKbps * 1000;
    m_codecCtx->sample_fmt = AV_SAMPLE_FMT_FLTP;

    if (avcodec_open2(m_codecCtx, codec, nullptr) < 0) {
        emit errorOccurred(2001, "Failed to open codec");
        release();
        return false;
    }

    m_frame = av_frame_alloc();
    if (!m_frame) {
        emit errorOccurred(2001, "Failed to allocate frame");
        release();
        return false;
    }

    m_frame->format = m_codecCtx->sample_fmt;
    m_frame->sample_rate = m_codecCtx->sample_rate;
    m_frame->ch_layout = m_codecCtx->ch_layout;
    m_frame->nb_samples = m_codecCtx->frame_size;

    if (av_frame_get_buffer(m_frame, 0) < 0) {
        emit errorOccurred(2001, "Failed to get frame buffer");
        release();
        return false;
    }

    m_packet = av_packet_alloc();
    if (!m_packet) {
        emit errorOccurred(2001, "Failed to allocate packet");
        release();
        return false;
    }

    m_initialized = true;
    return true;
}

void AudioEncoder::release()
{
    QMutexLocker locker(&m_mutex);

    if (m_packet) {
        av_packet_free(&m_packet);
        m_packet = nullptr;
    }

    if (m_frame) {
        av_frame_free(&m_frame);
        m_frame = nullptr;
    }

    if (m_swrCtx) {
        swr_free(&m_swrCtx);
        m_swrCtx = nullptr;
    }

    if (m_codecCtx) {
        avcodec_free_context(&m_codecCtx);
        m_codecCtx = nullptr;
    }

    m_initialized = false;
}

bool AudioEncoder::isInitialized() const
{
    return m_initialized;
}

AVCodecContext* AudioEncoder::codecContext() const
{
    return m_codecCtx;
}

bool AudioEncoder::encode(uint8_t* data, int size)
{
    QMutexLocker locker(&m_mutex);

    if (!m_initialized || !m_frame || !m_packet) {
        return false;
    }

    if (!data || size <= 0) {
        return false;
    }

    int samples = size / (m_codecCtx->ch_layout.nb_channels * 2);

    if (m_frame->nb_samples != samples) {
        m_frame->nb_samples = samples;
        av_frame_get_buffer(m_frame, 0);
    }

    for (int ch = 0; ch < m_codecCtx->ch_layout.nb_channels; ch++) {
        for (int i = 0; i < samples; i++) {
            int16_t* src = reinterpret_cast<int16_t*>(data);
            float* dst = reinterpret_cast<float*>(m_frame->data[ch]);
            dst[i] = src[i * m_codecCtx->ch_layout.nb_channels + ch] / 32768.0f;
        }
    }

    m_frame->pts = m_frameCount++ * m_frame->nb_samples;

    if (avcodec_send_frame(m_codecCtx, m_frame) < 0) {
        return false;
    }

    while (avcodec_receive_packet(m_codecCtx, m_packet) == 0) {
        AVPacket* pkt = av_packet_clone(m_packet);
        emit encoded(reinterpret_cast<void*>(pkt));
        av_packet_unref(m_packet);
    }

    return true;
}