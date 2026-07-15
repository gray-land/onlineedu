#include "stream_recorder.h"
#include "audio_video_capture.h"
#include "../database/dao_record_file.h"
#include "../base_tool/global_def.h"
#include <QDir>
#include <QDateTime>
#include <QFileInfo>
#include <QStorageInfo>
#include <QMediaCaptureSession>
#include <QCoreApplication>
#include <QDebug>
#include <QQuickWidget>
#include <QTimer>
#include <QPainter>
#include <QVideoFrameFormat>

StreamRecorder::StreamRecorder(AudioVideoCapture *capture, QObject *parent)
    : QObject(parent),
      m_recorder(nullptr),
      m_capture(capture),
      m_whiteboardWidget(nullptr),
      m_state(Idle),
      m_currentCourseId(0),
      m_pendingFileSize(0),
      m_pendingDuration(0),
      m_hasPendingRecord(false),
      m_recordSession(nullptr),
      m_videoInput(nullptr),
      m_recordTimer(nullptr)
{
}

StreamRecorder::~StreamRecorder()
{
    stopRecording();
}

void StreamRecorder::setWhiteboardWidget(QQuickWidget *widget)
{
    m_whiteboardWidget = widget;
}

QString StreamRecorder::generateRecordFolderPath()
{
    QString exePath = QCoreApplication::applicationDirPath();
    QString recordPath = QDir(exePath).absoluteFilePath("record");
    QDir dir(recordPath);
    if (!dir.exists()) {
        dir.mkpath(recordPath);
    }
    return recordPath;
}

QString StreamRecorder::generateVideoFileName(int courseId)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    return QString("course_%1_%2.mp4").arg(courseId).arg(timestamp);
}

bool StreamRecorder::checkDiskSpace(qint64 requiredBytes)
{
    QString path = generateRecordFolderPath();
    QStorageInfo storage(path);
    if (!storage.isValid() || !storage.isReady()) {
        return false;
    }
    return storage.bytesAvailable() >= requiredBytes;
}

bool StreamRecorder::startRecording(int courseId)
{
    if (m_state == Recording || m_state == Paused) {
        emit errorOccurred("正在录制中");
        return false;
    }

    if (!m_capture || m_capture->captureState() != AudioVideoCapture::Capturing) {
        emit errorOccurred("采集会话未启动");
        return false;
    }

    if (!checkDiskSpace()) {
        emit errorOccurred("磁盘空间不足，无法录制");
        return false;
    }

    QString folderPath = generateRecordFolderPath();
    QString fileName = generateVideoFileName(courseId);
    m_currentVideoPath = QDir(folderPath).absoluteFilePath(fileName);

    m_recordSession = new QMediaCaptureSession(this);
    m_videoInput = new QVideoFrameInput(this);
    m_recorder = new QMediaRecorder(this);

    QMediaFormat format;
    format.setFileFormat(QMediaFormat::MPEG4);
    format.setVideoCodec(QMediaFormat::VideoCodec::H264);
    format.setAudioCodec(QMediaFormat::AudioCodec::AAC);
    m_recorder->setMediaFormat(format);
    m_recorder->setOutputLocation(QUrl::fromLocalFile(m_currentVideoPath));

    m_recordSession->setVideoFrameInput(m_videoInput);
    
    if (m_capture && m_capture->captureSession()) {
        QAudioInput *audioInput = m_capture->captureSession()->audioInput();
        if (audioInput) {
            m_recordSession->setAudioInput(audioInput);
        }
    }
    
    m_recordSession->setRecorder(m_recorder);

    connect(m_recorder, &QMediaRecorder::recorderStateChanged,
            this, &StreamRecorder::onRecorderStateChanged);
    connect(m_recorder, &QMediaRecorder::durationChanged,
            this, &StreamRecorder::onDurationChanged);
    connect(m_recorder, &QMediaRecorder::errorOccurred,
            this, &StreamRecorder::onErrorOccurred);

    m_recordTimer = new QTimer(this);
    connect(m_recordTimer, &QTimer::timeout, this, &StreamRecorder::onRecordFrame);
    m_recordTimer->start(33);

    m_currentCourseId = courseId;
    m_recorder->record();

    return true;
}

void StreamRecorder::onRecordFrame()
{
    if (m_state != Recording || !m_videoInput) {
        return;
    }

    QImage frameImage;
    
    if (m_whiteboardWidget && m_whiteboardWidget->isVisible()) {
        QPixmap pixmap = m_whiteboardWidget->grab();
        frameImage = pixmap.toImage();
    }

    if (frameImage.isNull()) {
        frameImage = QImage(1280, 720, QImage::Format_RGB888);
        frameImage.fill(QColor("#f5f5f5"));
    }

    QImage argbImage = frameImage.convertToFormat(QImage::Format_ARGB32);
    
    QVideoFrameFormat format(argbImage.size(), QVideoFrameFormat::Format_ARGB8888);
    QVideoFrame frame(format);
    
    if (frame.map(QVideoFrame::WriteOnly)) {
        memcpy(frame.bits(0), argbImage.constBits(), argbImage.sizeInBytes());
        frame.unmap();
        m_videoInput->sendVideoFrame(frame);
    }
}

void StreamRecorder::pauseRecording()
{
    if (m_state != Recording || !m_recorder)
        return;

    m_recorder->pause();
}

void StreamRecorder::resumeRecording()
{
    if (m_state != Paused || !m_recorder)
        return;

    m_recorder->record();
}

void StreamRecorder::stopRecording()
{
    if (m_state == Idle)
        return;

    if (m_recordTimer) {
        m_recordTimer->stop();
        delete m_recordTimer;
        m_recordTimer = nullptr;
    }

    if (m_recorder) {
        if (m_recorder->recorderState() == QMediaRecorder::RecordingState ||
            m_recorder->recorderState() == QMediaRecorder::PausedState) {
            m_recorder->stop();
        }
        m_recordSession->setRecorder(nullptr);
        delete m_recorder;
        m_recorder = nullptr;
    }
    if (m_videoInput) {
        delete m_videoInput;
        m_videoInput = nullptr;
    }
    if (m_recordSession) {
        delete m_recordSession;
        m_recordSession = nullptr;
    }

    emit recordingCompleted(m_pendingVideoPath, m_pendingFileSize, m_pendingDuration);

    m_state = Idle;
}

StreamRecorder::RecorderState StreamRecorder::recorderState() const
{
    return m_state;
}

QString StreamRecorder::currentVideoPath() const
{
    return m_currentVideoPath;
}

qint64 StreamRecorder::currentDuration() const
{
    if (m_recorder) {
        return m_recorder->duration();
    }
    return 0;
}

qint64 StreamRecorder::fileSize() const
{
    QFileInfo info(m_currentVideoPath);
    return info.size();
}

void StreamRecorder::saveRecordToDatabase()
{
    if (!m_hasPendingRecord || m_pendingVideoPath.isEmpty()) {
        return;
    }

    RecordFileInfo record;
    record.course_id = m_currentCourseId;
    record.file_path = m_pendingVideoPath;
    record.file_size = m_pendingFileSize;
    record.duration = m_pendingDuration;
    record.create_time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    DaoRecordFile dao;
    dao.addRecordFile(record);

    m_hasPendingRecord = false;
    m_pendingVideoPath.clear();
    m_pendingFileSize = 0;
    m_pendingDuration = 0;
}

void StreamRecorder::onRecorderStateChanged(QMediaRecorder::RecorderState state)
{
    switch (state) {
    case QMediaRecorder::RecordingState:
        m_state = Recording;
        emit recordingStarted();
        break;
    case QMediaRecorder::PausedState:
        m_state = Paused;
        emit recordingPaused();
        break;
    case QMediaRecorder::StoppedState:
        m_pendingVideoPath = m_currentVideoPath;
        m_pendingFileSize = fileSize();
        m_pendingDuration = currentDuration();
        m_hasPendingRecord = true;
        m_state = Idle;
        emit recordingStopped();
        break;
    default:
        break;
    }
    emit recorderStateChanged(m_state);
}

void StreamRecorder::onDurationChanged(qint64 duration)
{
    emit durationChanged(duration);
}

void StreamRecorder::onErrorOccurred(QMediaRecorder::Error error)
{
    Q_UNUSED(error);
    m_state = Error;
    emit recorderStateChanged(Error);
    emit errorOccurred(m_recorder->errorString());
}
