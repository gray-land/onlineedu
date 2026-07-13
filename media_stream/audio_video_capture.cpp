#include "audio_video_capture.h"
#include <QCameraFormat>
#include <QVideoWidget>
#include <QDebug>

AudioVideoCapture::AudioVideoCapture(CaptureRole role, QObject *parent)
    : QObject(parent),
      m_role(role),
      m_state(Idle),
      m_camera(nullptr),
      m_audioInput(nullptr),
      m_captureSession(nullptr),
      m_videoSink(nullptr),
      m_resolution(HD_1280x720),
      m_cameraEnabled(true),
      m_microphoneEnabled(true),
      m_microphoneMuted(false)
{
    m_captureSession = new QMediaCaptureSession(this);
}

AudioVideoCapture::~AudioVideoCapture()
{
    stopCapture();
}

QList<QCameraDevice> AudioVideoCapture::getCameraDevices()
{
    return QMediaDevices::videoInputs();
}

QList<QAudioDevice> AudioVideoCapture::getAudioDevices()
{
    return QMediaDevices::audioInputs();
}

bool AudioVideoCapture::startCapture()
{
    if (m_state == Capturing)
        return true;

    if (!m_cameraEnabled && !m_microphoneEnabled) {
        emit errorOccurred("摄像头和麦克风都未启用");
        return false;
    }

    bool cameraStarted = false;
    bool audioStarted = false;

    if (m_cameraEnabled) {
        QCameraDevice cameraDevice;
        QList<QCameraDevice> cameraDevices = getCameraDevices();
        
        if (cameraDevices.isEmpty()) {
            m_cameraEnabled = false;
        } else {
            if (!m_selectedCameraId.isEmpty()) {
                for (const QCameraDevice &device : cameraDevices) {
                    if (device.id() == m_selectedCameraId) {
                        cameraDevice = device;
                        break;
                    }
                }
            }

            if (cameraDevice.isNull()) {
                cameraDevice = QMediaDevices::defaultVideoInput();
            }

            if (!cameraDevice.isNull()) {
                m_camera = new QCamera(cameraDevice, this);

                QCameraFormat format = m_camera->cameraFormat();
                QSize targetSize = resolutionToSize(m_resolution);
                QList<QCameraFormat> formats = cameraDevice.videoFormats();
                for (const QCameraFormat &f : formats) {
                    if (f.resolution() == targetSize) {
                        format = f;
                        break;
                    }
                }
                m_camera->setCameraFormat(format);

                m_captureSession->setCamera(m_camera);

                if (m_videoSink) {
                    m_captureSession->setVideoSink(m_videoSink);
                }

                connect(m_camera, &QCamera::errorOccurred,
                        this, &AudioVideoCapture::onCameraErrorOccurred);

                m_camera->start();

                m_lastCameraDeviceName = cameraDevice.description();
                cameraStarted = true;
            } else {
                m_cameraEnabled = false;
            }
        }
    }

    if (m_microphoneEnabled) {
        QAudioDevice audioDevice;
        QList<QAudioDevice> audioDevices = getAudioDevices();
        
        if (!audioDevices.isEmpty()) {
            if (!m_selectedAudioId.isEmpty()) {
                for (const QAudioDevice &device : audioDevices) {
                    if (device.id() == m_selectedAudioId) {
                        audioDevice = device;
                        break;
                    }
                }
            }

            if (audioDevice.isNull()) {
                audioDevice = QMediaDevices::defaultAudioInput();
            }

            if (!audioDevice.isNull()) {
                m_audioInput = new QAudioInput(audioDevice, this);
                m_captureSession->setAudioInput(m_audioInput);
                m_lastAudioDeviceName = audioDevice.description();
                audioStarted = true;
            } else {
                m_microphoneEnabled = false;
            }
        } else {
            m_microphoneEnabled = false;
        }
    }

    if (cameraStarted || audioStarted) {
        m_state = Capturing;
        emit captureStateChanged(Capturing);
        return true;
    }

    emit errorOccurred("无法启动采集会话");
    return false;
}

void AudioVideoCapture::stopCapture()
{
    if (m_state != Capturing && m_state != DeviceOccupied && m_state != DeviceOffline)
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

    m_state = Idle;
    emit captureStateChanged(Idle);
}

AudioVideoCapture::CaptureState AudioVideoCapture::captureState() const
{
    return m_state;
}

bool AudioVideoCapture::selectCameraDevice(const QString &deviceId)
{
    bool exists = checkDeviceExists(deviceId, true);
    if (!exists)
        return false;

    m_selectedCameraId = deviceId;

    if (m_state == Capturing) {
        stopCapture();
        startCapture();
    }

    return true;
}

bool AudioVideoCapture::selectAudioDevice(const QString &deviceId)
{
    bool exists = checkDeviceExists(deviceId, false);
    if (!exists)
        return false;

    m_selectedAudioId = deviceId;

    if (m_state == Capturing) {
        stopCapture();
        startCapture();
    }

    return true;
}

void AudioVideoCapture::setCameraEnabled(bool enabled)
{
    if (m_cameraEnabled == enabled)
        return;

    m_cameraEnabled = enabled;
    emit cameraEnabledChanged(enabled);

    if (m_state == Capturing) {
        stopCapture();
        if (enabled || m_microphoneEnabled) {
            startCapture();
        }
    }
}

bool AudioVideoCapture::isCameraEnabled() const
{
    return m_cameraEnabled;
}

void AudioVideoCapture::setMicrophoneEnabled(bool enabled)
{
    if (m_microphoneEnabled == enabled)
        return;

    m_microphoneEnabled = enabled;
    emit microphoneEnabledChanged(enabled);

    if (m_state == Capturing) {
        stopCapture();
        if (enabled || m_cameraEnabled) {
            startCapture();
        }
    }
}

bool AudioVideoCapture::isMicrophoneEnabled() const
{
    return m_microphoneEnabled;
}

void AudioVideoCapture::setMicrophoneMuted(bool muted)
{
    if (m_microphoneMuted == muted)
        return;

    m_microphoneMuted = muted;
    emit microphoneMutedChanged(muted);
}

bool AudioVideoCapture::isMicrophoneMuted() const
{
    return m_microphoneMuted;
}

void AudioVideoCapture::setResolution(Resolution resolution)
{
    if (m_resolution == resolution)
        return;

    m_resolution = resolution;
    emit resolutionChanged(resolution);

    if (m_state == Capturing && m_camera) {
        stopCapture();
        startCapture();
    }
}

AudioVideoCapture::Resolution AudioVideoCapture::currentResolution() const
{
    return m_resolution;
}

QVideoSink* AudioVideoCapture::videoSink() const
{
    return m_videoSink;
}

void AudioVideoCapture::setVideoSink(QVideoSink *sink)
{
    m_videoSink = sink;
    if (m_captureSession) {
        m_captureSession->setVideoSink(sink);
    }
}

void AudioVideoCapture::setVideoOutput(QVideoWidget *widget)
{
    if (widget) {
        m_videoSink = widget->videoSink();
        if (m_captureSession) {
            m_captureSession->setVideoSink(m_videoSink);
        }
    }
}

QMediaCaptureSession* AudioVideoCapture::captureSession()
{
    return m_captureSession;
}

qreal AudioVideoCapture::currentVolume() const
{
    if (m_audioInput) {
        return m_audioInput->volume();
    }
    return 0.0;
}

void AudioVideoCapture::onVideoInputsChanged()
{
    QList<QCameraDevice> devices = getCameraDevices();

    bool found = false;
    for (const QCameraDevice &device : devices) {
        if (device.id() == m_selectedCameraId) {
            found = true;
            break;
        }
    }

    if (!found && !m_selectedCameraId.isEmpty() && m_state == Capturing) {
        emit deviceRemoved(m_lastCameraDeviceName);
        emit errorOccurred("摄像头设备已拔出");
        m_state = DeviceOffline;
        emit captureStateChanged(DeviceOffline);
        stopCapture();
    } else if (!found && !m_selectedCameraId.isEmpty()) {
        emit deviceRemoved(m_lastCameraDeviceName);
    }

    for (const QCameraDevice &device : devices) {
        emit deviceAdded(device.description());
    }
}

void AudioVideoCapture::onAudioInputsChanged()
{
    QList<QAudioDevice> devices = getAudioDevices();

    bool found = false;
    for (const QAudioDevice &device : devices) {
        if (device.id() == m_selectedAudioId) {
            found = true;
            break;
        }
    }

    if (!found && !m_selectedAudioId.isEmpty() && m_state == Capturing) {
        emit deviceRemoved(m_lastAudioDeviceName);
        emit errorOccurred("麦克风设备已拔出");
        m_state = DeviceOffline;
        emit captureStateChanged(DeviceOffline);
        stopCapture();
    } else if (!found && !m_selectedAudioId.isEmpty()) {
        emit deviceRemoved(m_lastAudioDeviceName);
    }

    for (const QAudioDevice &device : devices) {
        emit deviceAdded(device.description());
    }
}

void AudioVideoCapture::onCameraErrorOccurred(QCamera::Error error, const QString &errorString)
{
    Q_UNUSED(error);
    QString errorMsg = errorString;
    emit errorOccurred(errorMsg);

    if (errorMsg.contains("occupied", Qt::CaseInsensitive) ||
        errorMsg.contains("in use", Qt::CaseInsensitive) ||
        errorMsg.contains("busy", Qt::CaseInsensitive)) {
        m_state = DeviceOccupied;
        emit captureStateChanged(DeviceOccupied);
    } else {
        m_state = DeviceOffline;
        emit captureStateChanged(DeviceOffline);
    }

    stopCapture();
}

void AudioVideoCapture::updateVolumeLevel()
{
}

QSize AudioVideoCapture::resolutionToSize(Resolution resolution) const
{
    switch (resolution) {
    case SD_640x480:
        return QSize(640, 480);
    case HD_1280x720:
        return QSize(1280, 720);
    case FHD_1920x1080:
        return QSize(1920, 1080);
    default:
        return QSize(1280, 720);
    }
}

bool AudioVideoCapture::checkDeviceExists(const QString &deviceId, bool isVideo)
{
    if (deviceId.isEmpty())
        return true;

    if (isVideo) {
        for (const QCameraDevice &device : getCameraDevices()) {
            if (device.id() == deviceId)
                return true;
        }
    } else {
        for (const QAudioDevice &device : getAudioDevices()) {
            if (device.id() == deviceId)
                return true;
        }
    }

    return false;
}