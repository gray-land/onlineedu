#include "stream_recorder.h"
#include "../database/dao_record_file.h"
#include "../base_tool/global_def.h"
#include <QDir>
#include <QDateTime>
#include <QFileInfo>
#include <QStorageInfo>
#include <QQuickWidget>
#include <QQuickItem>
#include <QImage>
#include <QCoreApplication>
#include <QDebug>

StreamRecorder::StreamRecorder(QObject *parent)
    : QObject(parent),
      m_recorder(nullptr),
      m_recordSession(nullptr),
      m_videoInput(nullptr),
      m_whiteboardWidget(nullptr),
      m_frameTimer(nullptr),
      m_state(Idle),
      m_currentCourseId(0)
{
}

StreamRecorder::~StreamRecorder()
{
    if (m_frameTimer) {
        m_frameTimer->stop();
        delete m_frameTimer;
        m_frameTimer = nullptr;
    }
    if (m_recorder) {
        m_recorder->stop();
        m_recorder->deleteLater();
        m_recorder = nullptr;
    }
    if (m_recordSession) {
        delete m_recordSession;
        m_recordSession = nullptr;
    }
    if (m_videoInput) {
        delete m_videoInput;
        m_videoInput = nullptr;
    }
}

void StreamRecorder::setWhiteboardSource(QQuickWidget *widget)
{
    m_whiteboardWidget = widget;
}

QString StreamRecorder::generateRecordFolderPath()
{
    QString exePath = QCoreApplication::applicationDirPath();
    QString recordPath = QDir(exePath).absoluteFilePath("recordings");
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

    if (!m_whiteboardWidget) {
        emit errorOccurred("未设置白板源");
        return false;
    }

    if (!checkDiskSpace()) {
        emit errorOccurred("磁盘空间不足，无法录制");
        return false;
    }

    QString folderPath = generateRecordFolderPath();
    QString fileName = generateVideoFileName(courseId);
    m_currentVideoPath = QDir(folderPath).absoluteFilePath(fileName);

    // Create recorder
    m_recorder = new QMediaRecorder(this);
    m_recorder->setOutputLocation(QUrl::fromLocalFile(m_currentVideoPath));

    QMediaFormat format;
    format.setFileFormat(QMediaFormat::MPEG4);
    format.setVideoCodec(QMediaFormat::VideoCodec::H264);
    // No audio codec - whiteboard only (no audio)
    m_recorder->setMediaFormat(format);

    // Create separate capture session for whiteboard recording
    m_recordSession = new QMediaCaptureSession(this);
    m_videoInput = new QVideoFrameInput(this);
    m_recordSession->setVideoFrameInput(m_videoInput);
    m_recordSession->setRecorder(m_recorder);

    connect(m_recorder, &QMediaRecorder::recorderStateChanged,
            this, &StreamRecorder::onRecorderStateChanged);
    connect(m_recorder, &QMediaRecorder::durationChanged,
            this, &StreamRecorder::onDurationChanged);
    connect(m_recorder, &QMediaRecorder::errorOccurred,
            this, &StreamRecorder::onErrorOccurred);

    // Start frame grabber timer at ~10fps for performance
    m_frameTimer = new QTimer(this);
    connect(m_frameTimer, &QTimer::timeout, this, &StreamRecorder::grabWhiteboardFrame);
    m_frameTimer->start(100);

    m_currentCourseId = courseId;
    m_recorder->record();

    qDebug() << "[Recorder] Starting whiteboard recording to:" << m_currentVideoPath;
    return true;
}

void StreamRecorder::grabWhiteboardFrame()
{
    if (m_state != Recording || !m_whiteboardWidget || !m_videoInput)
        return;

    // Grab the whiteboard widget synchronously
    QPixmap pixmap = m_whiteboardWidget->grab();
    if (pixmap.isNull())
        return;

    // Store as member to keep data alive for QVideoFrame's shallow reference
    m_lastFrame = pixmap.toImage().convertToFormat(QImage::Format_RGBA8888);
    if (m_lastFrame.isNull())
        return;

    // Build QVideoFrame from the member QImage (keeps data alive)
    QVideoFrame frame(m_lastFrame);
    if (!frame.isValid())
        return;

    m_videoInput->sendVideoFrame(frame);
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

    if (m_frameTimer) {
        m_frameTimer->stop();
    }

    if (m_recorder) {
        m_recorder->stop();
    }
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
    if (m_recorder)
        return m_recorder->duration();
    return 0;
}

qint64 StreamRecorder::fileSize() const
{
    if (m_currentVideoPath.isEmpty())
        return 0;

    QFileInfo fileInfo(m_currentVideoPath);
    return fileInfo.size();
}

void StreamRecorder::onRecorderStateChanged(QMediaRecorder::RecorderState state)
{
    switch (state) {
    case QMediaRecorder::RecordingState:
        m_state = Recording;
        emit recorderStateChanged(Recording);
        emit recordingStarted();
        break;
    case QMediaRecorder::PausedState:
        m_state = Paused;
        emit recorderStateChanged(Paused);
        emit recordingPaused();
        break;
    case QMediaRecorder::StoppedState:
        if (m_state == Recording || m_state == Paused) {
            qint64 duration = currentDuration();
            qint64 size = fileSize();

            qDebug() << "[Recorder] Recording stopped - path:" << m_currentVideoPath
                     << ", size:" << size << ", duration:" << duration;

            if (!m_currentVideoPath.isEmpty() && size > 0) {
                RecordFileInfo recordInfo;
                recordInfo.record_id = 0;
                recordInfo.course_id = m_currentCourseId;
                recordInfo.file_path = QFileInfo(m_currentVideoPath).fileName();
                recordInfo.file_size = size;
                recordInfo.duration = duration;
                recordInfo.create_time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

                DaoRecordFile dao;
                bool saved = dao.addRecordFile(recordInfo);
                if (saved) {
                    qDebug() << "[Recorder] Record file saved to database successfully";
                } else {
                    qWarning() << "[Recorder] Failed to save record file to database";
                }
            } else {
                qWarning() << "[Recorder] Record file is empty or path is invalid, not saving to database";
            }

            emit recordingCompleted(m_currentVideoPath, size, duration);
        }

        // Cleanup
        if (m_frameTimer) {
            m_frameTimer->stop();
            delete m_frameTimer;
            m_frameTimer = nullptr;
        }
        if (m_videoInput) {
            delete m_videoInput;
            m_videoInput = nullptr;
        }
        if (m_recordSession) {
            delete m_recordSession;
            m_recordSession = nullptr;
        }
        if (m_recorder) {
            m_recorder->deleteLater();
            m_recorder = nullptr;
        }

        m_state = Idle;
        emit recorderStateChanged(Idle);
        emit recordingStopped();
        break;
    default:
        break;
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
        QString errorMsg = m_recorder->errorString();
        qDebug() << "[Recorder] Error:" << errorMsg;
        emit errorOccurred(errorMsg);
        m_state = Error;
        emit recorderStateChanged(Error);
    }
}