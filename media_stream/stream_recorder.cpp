#include "stream_recorder.h"

StreamRecorder::StreamRecorder(AudioVideoCapture *capture, QObject *parent)
    : QObject(parent),
      m_recorder(nullptr),
      m_capture(capture),
      m_isRecording(false)
{
}

StreamRecorder::~StreamRecorder()
{
    stopRecording();
}

bool StreamRecorder::startRecording(const QString &filePath)
{
    if (m_isRecording)
        return true;

    if (!m_capture || !m_capture->isCapturing()) {
        emit errorOccurred("Capture is not started");
        return false;
    }

    m_recorder = new QMediaRecorder(this);
    m_recorder->setOutputLocation(QUrl::fromLocalFile(filePath));

    QMediaFormat format;
    format.setFileFormat(QMediaFormat::MPEG4);
    format.setVideoCodec(QMediaFormat::VideoCodec::H264);
    format.setAudioCodec(QMediaFormat::AudioCodec::AAC);
    m_recorder->setMediaFormat(format);

    QMediaCaptureSession *session = m_capture->captureSession();
    if (session) {
        session->setRecorder(m_recorder);
    }

    connect(m_recorder, &QMediaRecorder::recorderStateChanged,
            this, &StreamRecorder::onRecorderStateChanged);
    connect(m_recorder, &QMediaRecorder::durationChanged,
            this, &StreamRecorder::onDurationChanged);
    connect(m_recorder, &QMediaRecorder::errorOccurred,
            this, &StreamRecorder::onErrorOccurred);

    m_recorder->record();
    m_isRecording = true;

    return true;
}

void StreamRecorder::stopRecording()
{
    if (!m_isRecording)
        return;

    if (m_recorder) {
        m_recorder->stop();
        delete m_recorder;
        m_recorder = nullptr;
    }

    m_isRecording = false;
    emit recordingStopped();
}

bool StreamRecorder::isRecording() const
{
    return m_isRecording;
}

qint64 StreamRecorder::duration() const
{
    if (m_recorder)
        return m_recorder->duration();
    return 0;
}

void StreamRecorder::onRecorderStateChanged(QMediaRecorder::RecorderState state)
{
    if (state == QMediaRecorder::RecordingState) {
        emit recordingStarted();
    }
}

void StreamRecorder::onDurationChanged(qint64 duration)
{
    emit durationChanged(duration);
}

void StreamRecorder::onErrorOccurred(QMediaRecorder::Error error)
{
    Q_UNUSED(error);
    if (m_recorder) {
        emit errorOccurred(m_recorder->errorString());
    }
}
