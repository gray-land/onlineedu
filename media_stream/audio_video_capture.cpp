#include "audio_video_capture.h"

AudioVideoCapture::AudioVideoCapture(QObject *parent)
    : QObject(parent),
      m_camera(nullptr),
      m_audioInput(nullptr),
      m_captureSession(nullptr),
      m_isCapturing(false)
{
    m_captureSession = new QMediaCaptureSession(this);
}

AudioVideoCapture::~AudioVideoCapture()
{
    stopCapture();
}

bool AudioVideoCapture::startCapture()
{
    if (m_isCapturing)
        return true;

    QCameraDevice cameraDevice = QMediaDevices::defaultVideoInput();
    if (cameraDevice.isNull()) {
        emit errorOccurred("No camera device found");
        return false;
    }

    m_camera = new QCamera(cameraDevice, this);
    m_captureSession->setCamera(m_camera);

    QAudioDevice audioDevice = QMediaDevices::defaultAudioInput();
    if (!audioDevice.isNull()) {
        m_audioInput = new QAudioInput(audioDevice, this);
        m_captureSession->setAudioInput(m_audioInput);
    }

    m_camera->start();
    m_isCapturing = true;
    emit captureStarted();

    return true;
}

void AudioVideoCapture::stopCapture()
{
    if (!m_isCapturing)
        return;

    if (m_camera) {
        m_camera->stop();
        delete m_camera;
        m_camera = nullptr;
    }

    if (m_audioInput) {
        delete m_audioInput;
        m_audioInput = nullptr;
    }

    m_isCapturing = false;
    emit captureStopped();
}

bool AudioVideoCapture::isCapturing() const
{
    return m_isCapturing;
}

void AudioVideoCapture::setCameraDevice(const QCameraDevice &device)
{
    if (m_isCapturing)
        stopCapture();

    if (m_camera) {
        delete m_camera;
        m_camera = nullptr;
    }

    m_camera = new QCamera(device, this);
    m_captureSession->setCamera(m_camera);
}

void AudioVideoCapture::setAudioDevice(const QAudioDevice &device)
{
    if (m_audioInput) {
        delete m_audioInput;
        m_audioInput = nullptr;
    }

    m_audioInput = new QAudioInput(device, this);
    m_captureSession->setAudioInput(m_audioInput);
}

QMediaCaptureSession* AudioVideoCapture::captureSession()
{
    return m_captureSession;
}

void AudioVideoCapture::onVideoFrameChanged()
{
}
