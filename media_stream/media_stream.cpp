#include "media_stream.h"
#include "video_device.h"
#include "audio_device.h"
#include "screen_capture.h"
#include "video_encoder.h"
#include "audio_encoder.h"
#include "rtmp_pusher.h"
#include "mp4_recorder.h"
#include "video_compositor.h"
#include <QCamera>
#include <QCameraDevice>
#include <QMediaDevices>
#include <QAudioDevice>
#include <QScreen>
#include <QGuiApplication>
#include <QByteArray>

MediaStream::MediaStream(QObject *parent)
    : QObject(parent)
{
    m_videoDevice = new VideoDevice(this);
    m_audioDevice = new AudioDevice(this);
    m_screenCapture = new ScreenCapture(this);
    m_videoEncoder = new VideoEncoder(this);
    m_audioEncoder = new AudioEncoder(this);
    m_rtmpPusher = new RtmpPusher(this);
    m_mp4Recorder = new Mp4Recorder(this);
    m_videoCompositor = new VideoCompositor(this);

    connect(m_videoDevice, &VideoDevice::frameAvailable,
            this, &MediaStream::onVideoFrameAvailable);
    connect(m_audioDevice, &AudioDevice::frameAvailable,
            this, &MediaStream::onAudioFrameAvailable);
    connect(m_screenCapture, &ScreenCapture::frameAvailable,
            this, &MediaStream::onScreenFrameAvailable);

    connect(m_videoEncoder, static_cast<void(VideoEncoder::*)(void*)>(&VideoEncoder::encoded),
            this, &MediaStream::onVideoEncoded);
    connect(m_audioEncoder, static_cast<void(AudioEncoder::*)(void*)>(&AudioEncoder::encoded),
            this, &MediaStream::onAudioEncoded);
}

MediaStream::~MediaStream()
{
    cleanup();
}

void MediaStream::cleanup()
{
    stopLiveStream();
    stopRecord();
    closeCamera();
    closeMic();
    stopScreenCapture();

    delete m_videoDevice;
    delete m_audioDevice;
    delete m_screenCapture;
    delete m_videoEncoder;
    delete m_audioEncoder;
    delete m_rtmpPusher;
    delete m_mp4Recorder;
    delete m_videoCompositor;

    m_videoDevice = nullptr;
    m_audioDevice = nullptr;
    m_screenCapture = nullptr;
    m_videoEncoder = nullptr;
    m_audioEncoder = nullptr;
    m_rtmpPusher = nullptr;
    m_mp4Recorder = nullptr;
    m_videoCompositor = nullptr;
}

QList<MediaStream::DeviceInfo> MediaStream::enumerateCameras()
{
    QList<DeviceInfo> devices;
    QList<QCameraDevice> cameraDevices = QMediaDevices::videoInputs();

    for (const QCameraDevice &device : cameraDevices) {
        DeviceInfo info;
        info.id = QString::fromUtf8(device.id());
        info.name = device.description();

        QSet<QSize> resSet;
        for (const QCameraFormat &format : device.videoFormats()) {
            resSet.insert(format.resolution());
        }
        info.resolutions = resSet.values();

        QSet<int> fpsSet;
        for (const QCameraFormat &format : device.videoFormats()) {
            fpsSet.insert(format.maxFrameRate());
        }
        info.frameRates = fpsSet.values();

        devices.append(info);
    }

    return devices;
}

QList<MediaStream::AudioDeviceInfo> MediaStream::enumerateMicrophones()
{
    QList<AudioDeviceInfo> devices;
    QList<QAudioDevice> audioDevices = QMediaDevices::audioInputs();

    for (const QAudioDevice &device : audioDevices) {
        AudioDeviceInfo info;
        info.id = QString::fromUtf8(device.id());
        info.name = device.description();
        info.sampleRates = {8000, 11025, 16000, 22050, 32000, 44100, 48000};
        info.channels = {1, 2};
        devices.append(info);
    }

    return devices;
}

bool MediaStream::openCamera(int devId, int width, int height, int fps)
{
    if (m_videoDevice->open(devId, width, height, fps)) {
        m_cameraOpen = true;
        m_width = width;
        m_height = height;
        m_fps = fps;
        emit deviceStateChanged(DeviceOpened, "Camera");
        return true;
    } else {
        emit deviceStateChanged(DeviceOpenFailed, "Camera");
        return false;
    }
}

void MediaStream::closeCamera()
{
    m_videoDevice->close();
    m_cameraOpen = false;
    emit deviceStateChanged(DeviceDisconnected, "Camera");
}

bool MediaStream::isCameraOpen() const
{
    return m_cameraOpen;
}

bool MediaStream::openMic(int devId)
{
    if (m_audioDevice->open(devId, m_sampleRate, m_channels)) {
        m_micOpen = true;
        emit deviceStateChanged(DeviceOpened, "Microphone");
        return true;
    } else {
        emit deviceStateChanged(DeviceOpenFailed, "Microphone");
        return false;
    }
}

void MediaStream::closeMic()
{
    m_audioDevice->close();
    m_micOpen = false;
    emit deviceStateChanged(DeviceDisconnected, "Microphone");
}

bool MediaStream::isMicOpen() const
{
    return m_micOpen;
}

bool MediaStream::startScreenCapture()
{
    if (m_screenCapture->startFullScreen(0)) {
        m_screenCapturing = true;
        emit deviceStateChanged(DeviceOpened, "Screen");
        return true;
    } else {
        emit deviceStateChanged(DeviceOpenFailed, "Screen");
        return false;
    }
}

void MediaStream::stopScreenCapture()
{
    m_screenCapture->stop();
    m_screenCapturing = false;
    emit deviceStateChanged(DeviceDisconnected, "Screen");
}

bool MediaStream::isScreenCapturing() const
{
    return m_screenCapturing;
}

bool MediaStream::startLiveStream(const QString &rtmpUrl)
{
    if (!m_videoEncoder->isInitialized()) {
        if (!m_videoEncoder->init(m_width, m_height, m_fps, m_videoBitrate)) {
            emit errorOccurred(ErrEncoderInitFailed, "Video encoder init failed");
            return false;
        }
    }

    if (!m_audioEncoder->isInitialized()) {
        if (!m_audioEncoder->init(m_sampleRate, m_channels, m_audioBitrate)) {
            emit errorOccurred(ErrEncoderInitFailed, "Audio encoder init failed");
            return false;
        }
    }

    if (m_rtmpPusher->start(rtmpUrl)) {
        m_liveStreaming = true;
        emit pushStateChanged(PushConnected);
        return true;
    } else {
        emit pushStateChanged(PushDisconnected);
        emit errorOccurred(ErrPushConnectFailed, "RTMP connect failed");
        return false;
    }
}

void MediaStream::stopLiveStream()
{
    m_rtmpPusher->stop();
    m_liveStreaming = false;
    emit pushStateChanged(PushDisconnected);
}

bool MediaStream::isLiveStreaming() const
{
    return m_liveStreaming;
}

bool MediaStream::startRecord(const QString &savePath)
{
    if (!m_videoEncoder->isInitialized()) {
        if (!m_videoEncoder->init(m_width, m_height, m_fps, m_videoBitrate)) {
            emit errorOccurred(ErrEncoderInitFailed, "Video encoder init failed");
            return false;
        }
    }

    if (!m_audioEncoder->isInitialized()) {
        if (!m_audioEncoder->init(m_sampleRate, m_channels, m_audioBitrate)) {
            emit errorOccurred(ErrEncoderInitFailed, "Audio encoder init failed");
            return false;
        }
    }

    if (m_mp4Recorder->start(savePath, m_width, m_height, m_fps, m_sampleRate, m_channels)) {
        m_recording = true;
        emit recordStateChanged(RecordRecording);
        return true;
    } else {
        emit errorOccurred(ErrRecordOpenFailed, "Failed to open record file");
        return false;
    }
}

void MediaStream::pauseRecord()
{
    m_mp4Recorder->pause();
    emit recordStateChanged(RecordPaused);
}

void MediaStream::stopRecord()
{
    m_mp4Recorder->stop();
    m_recording = false;
    emit recordStateChanged(RecordStopped);
}

bool MediaStream::isRecording() const
{
    return m_recording;
}

void MediaStream::setVideoBitrate(int kbps)
{
    m_videoBitrate = kbps;
}

void MediaStream::setMixMode(bool pipEnable)
{
    m_videoCompositor->setPipEnabled(pipEnable);
}

void MediaStream::onVideoFrameAvailable()
{
    VideoFrame frame;
    while (m_videoDevice->frameQueue().pop(frame)) {
        if (m_recording || m_liveStreaming) {
            m_videoEncoder->encode(frame.image);
        }
    }
}

void MediaStream::onAudioFrameAvailable()
{
    AudioFrame frame;
    while (m_audioDevice->frameQueue().pop(frame)) {
        if (m_recording || m_liveStreaming) {
            m_audioEncoder->encode(reinterpret_cast<uint8_t*>(frame.data.data()), frame.data.size());
        }
    }
}

void MediaStream::onScreenFrameAvailable()
{
    ScreenFrame frame;
    while (m_screenCapture->frameQueue().pop(frame)) {
        if (m_recording || m_liveStreaming) {
            QImage composited = frame.image;
            if (m_videoCompositor->isPipEnabled() && m_cameraOpen) {
                VideoFrame cameraFrame;
                if (m_videoDevice->frameQueue().pop(cameraFrame)) {
                    composited = m_videoCompositor->pip(frame.image, cameraFrame.image);
                }
            }
            m_videoEncoder->encode(composited);
        }
    }
}

void MediaStream::onVideoEncoded(void* packet)
{
    AVPacket* pkt = reinterpret_cast<AVPacket*>(packet);
    if (m_recording) {
        m_mp4Recorder->writeVideo(pkt);
    }
    if (m_liveStreaming) {
        m_rtmpPusher->sendVideo(pkt);
    }
    av_packet_free(&pkt);
}

void MediaStream::onAudioEncoded(void* packet)
{
    AVPacket* pkt = reinterpret_cast<AVPacket*>(packet);
    if (m_recording) {
        m_mp4Recorder->writeAudio(pkt);
    }
    if (m_liveStreaming) {
        m_rtmpPusher->sendAudio(pkt);
    }
    av_packet_free(&pkt);
}