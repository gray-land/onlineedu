#include "audio_device.h"
#include <QMediaDevices>

AudioDevice::AudioDevice(QObject *parent) : QObject(parent)
{
}

AudioDevice::~AudioDevice()
{
    close();
}

QList<QAudioDevice> AudioDevice::enumerateDevices()
{
    return QMediaDevices::audioInputs();
}

QList<int> AudioDevice::getSupportedSampleRates(const QAudioDevice& device)
{
    return {8000, 11025, 16000, 22050, 32000, 44100, 48000};
}

bool AudioDevice::open(int devId, int sampleRate, int channels, int sampleSize)
{
    QMutexLocker locker(&m_mutex);

    if (m_isOpen) {
        close();
    }

    QList<QAudioDevice> devices = enumerateDevices();
    if (devId < 0 || devId >= devices.size()) {
        emit errorOccurred(1001, "Audio device not found");
        return false;
    }

    m_audioInput = new QAudioInput(devices[devId], this);
    m_captureSession.setAudioInput(m_audioInput);

    m_sampleRate = sampleRate;
    m_channels = channels;
    m_sampleSize = sampleSize;
    m_isOpen = true;

    emit deviceStatusChanged(1);
    return true;
}

void AudioDevice::close()
{
    QMutexLocker locker(&m_mutex);

    if (m_audioInput) {
        m_captureSession.setAudioInput(nullptr);
        delete m_audioInput;
        m_audioInput = nullptr;
    }

    m_frameQueue.clear();
    m_isOpen = false;
    emit deviceStatusChanged(0);
}

bool AudioDevice::isOpen() const
{
    return m_isOpen;
}

FrameQueue<AudioFrame>& AudioDevice::frameQueue()
{
    return m_frameQueue;
}