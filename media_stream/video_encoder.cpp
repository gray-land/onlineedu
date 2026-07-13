#include "video_encoder.h"

VideoEncoder::VideoEncoder(QObject *parent) : QObject(parent)
{
}

VideoEncoder::~VideoEncoder()
{
    release();
}

bool VideoEncoder::init(int width, int height, int fps, int bitrateKbps, bool cbr)
{
    QMutexLocker locker(&m_mutex);

    if (m_initialized) {
        release();
    }

    const AVCodec* codec = avcodec_find_encoder(AV_CODEC_ID_H264);
    if (!codec) {
        emit errorOccurred(2001, "H264 encoder not found");
        return false;
    }

    m_codecCtx = avcodec_alloc_context3(codec);
    if (!m_codecCtx) {
        emit errorOccurred(2001, "Failed to allocate codec context");
        return false;
    }

    m_codecCtx->width = width;
    m_codecCtx->height = height;
    m_codecCtx->time_base = {1, fps};
    m_codecCtx->framerate = {fps, 1};
    m_codecCtx->bit_rate = bitrateKbps * 1000;
    m_codecCtx->gop_size = fps * 2;
    m_codecCtx->max_b_frames = 0;
    m_codecCtx->pix_fmt = AV_PIX_FMT_YUV420P;

    if (cbr) {
        m_codecCtx->rc_min_rate = m_codecCtx->bit_rate;
        m_codecCtx->rc_max_rate = m_codecCtx->bit_rate;
        m_codecCtx->rc_buffer_size = m_codecCtx->bit_rate / 2;
    }

    AVDictionary* opts = nullptr;
    av_dict_set(&opts, "preset", "ultrafast", 0);
    av_dict_set(&opts, "tune", "zerolatency", 0);

    if (avcodec_open2(m_codecCtx, codec, &opts) < 0) {
        emit errorOccurred(2001, "Failed to open codec");
        release();
        return false;
    }

    av_dict_free(&opts);

    m_frame = av_frame_alloc();
    if (!m_frame) {
        emit errorOccurred(2001, "Failed to allocate frame");
        release();
        return false;
    }

    m_frame->format = m_codecCtx->pix_fmt;
    m_frame->width = m_codecCtx->width;
    m_frame->height = m_codecCtx->height;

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

void VideoEncoder::release()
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

    if (m_swsCtx) {
        sws_freeContext(m_swsCtx);
        m_swsCtx = nullptr;
    }

    if (m_codecCtx) {
        avcodec_free_context(&m_codecCtx);
        m_codecCtx = nullptr;
    }

    m_initialized = false;
}

bool VideoEncoder::isInitialized() const
{
    return m_initialized;
}

AVCodecContext* VideoEncoder::codecContext() const
{
    return m_codecCtx;
}

bool VideoEncoder::encode(const QImage& image)
{
    QMutexLocker locker(&m_mutex);

    if (!m_initialized || !m_frame || !m_packet) {
        return false;
    }

    if (image.isNull()) {
        return false;
    }

    QImage rgbImage = image.convertToFormat(QImage::Format_RGB888);

    if (!m_swsCtx) {
        m_swsCtx = sws_getContext(
            rgbImage.width(), rgbImage.height(), AV_PIX_FMT_RGB24,
            m_codecCtx->width, m_codecCtx->height, m_codecCtx->pix_fmt,
            SWS_BILINEAR, nullptr, nullptr, nullptr);
    }

    if (!m_swsCtx) {
        emit errorOccurred(2001, "Failed to create sws context");
        return false;
    }

    uint8_t* srcData[1] = {rgbImage.bits()};
    int srcLinesize[1] = {rgbImage.bytesPerLine()};

    sws_scale(m_swsCtx, srcData, srcLinesize, 0, rgbImage.height(),
              m_frame->data, m_frame->linesize);

    m_frame->pts = m_frameCount++;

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