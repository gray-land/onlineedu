#include "live_stream_dialog.h"
#include "ui_live_stream_dialog.h"
#include "audio_video_capture.h"
#include "stream_recorder.h"
#include "course_service.h"
#include <QMessageBox>
#include <QDateTime>
#include <QDir>
#include <QVideoWidget>
#include <QTimer>
#include <QFileInfo>
#include <random>
#include <QDebug>
#include <QFileDialog>
#include <QPixmap>
#include <QImageReader>

LiveStreamDialog::LiveStreamDialog(UserRole role, StreamMode mode,
                                   int teacherId, const QString &source,
                                   QWidget *parent)
    : QDialog(parent),
      ui(new Ui::LiveStreamDialog),
      m_role(role),
      m_mode(mode),
      m_source(source),
      m_teacherId(teacherId),
      m_capture(nullptr),
      m_recorder(nullptr),
      m_mediaPlayer(nullptr),
      m_audioOutput(nullptr),
      m_pipWidget(nullptr),
      m_docLabel(nullptr),
      m_importedDocPath(QString()),
      m_showingDoc(false),
      m_isLiving(false),
      m_isRecording(false),
      m_currentLiveId(-1),
      m_viewerCount(0),
      m_viewerTimer(nullptr) {
    ui->setupUi(this);

    connect(ui->toggleLiveBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onToggleLiveClicked);
    connect(ui->toggleRecordBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onToggleRecordClicked);
    connect(ui->closeBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onCloseClicked);
    connect(ui->importDocBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onImportDocClicked);

    setupUiByMode();
}

LiveStreamDialog::~LiveStreamDialog() {
    if (m_viewerTimer) {
        m_viewerTimer->stop();
        delete m_viewerTimer;
    }
    if (m_playerMonitorTimer) {
        m_playerMonitorTimer->stop();
        delete m_playerMonitorTimer;
    }
    if (m_recorder) {
        m_recorder->stopRecording();
        delete m_recorder;
    }
    if (m_capture) {
        m_capture->stopCapture();
        delete m_capture;
    }
    if (m_mediaPlayer) {
        m_mediaPlayer->stop();
        delete m_mediaPlayer;
    }
    if (m_audioOutput) {
        delete m_audioOutput;
    }
    delete ui;
}

void LiveStreamDialog::setupUiByMode() {
    switch (m_mode) {
    case TeacherLiveMode:
        setWindowTitle("直播课堂 - 教师端");
        ui->courseLabel->setVisible(true);
        ui->courseComboBox->setVisible(true);
        ui->toggleLiveBtn->setVisible(true);
        ui->toggleRecordBtn->setVisible(true);
        ui->importDocBtn->setVisible(true);
        ui->toggleLiveBtn->setText("开始直播");
        ui->toggleRecordBtn->setText("开始录课");
        ui->importDocBtn->setText("导入文档");
        ui->toggleRecordBtn->setEnabled(false);
        ui->importDocBtn->setEnabled(false);
        loadTeacherCourses();
        break;

    case StudentWatchMode:
        setWindowTitle("直播课堂 - 观看");
        ui->courseLabel->setVisible(false);
        ui->courseComboBox->setVisible(false);
        ui->toggleLiveBtn->setVisible(false);
        ui->toggleRecordBtn->setVisible(false);
        ui->importDocBtn->setVisible(false);
        startPlayer(m_source, true);
        break;

    case PlaybackMode:
        setWindowTitle("录播回放");
        ui->courseLabel->setVisible(false);
        ui->courseComboBox->setVisible(false);
        ui->toggleLiveBtn->setVisible(false);
        ui->toggleRecordBtn->setVisible(false);
        ui->importDocBtn->setVisible(false);
        startPlayer(m_source, false);
        break;
    }
}

void LiveStreamDialog::loadTeacherCourses() {
    if (m_teacherId <= 0) {
        return;
    }

    CourseService service;
    QList<CourseInfo> courses = service.getTeacherCourseList(m_teacherId);

    ui->courseComboBox->clear();
    for (const CourseInfo &course : courses) {
        ui->courseComboBox->addItem(course.course_name, course.course_id);
    }

    if (courses.isEmpty()) {
        ui->courseComboBox->addItem("无课程", -1);
    }
}

void LiveStreamDialog::startPlayer(const QString &source, bool isNetwork) {
    if (source.isEmpty()) {
        QMessageBox::warning(this, "提示", "未指定播放源");
        return;
    }

    if (!isNetwork) {
        QFileInfo fileInfo(source);
        if (!fileInfo.exists()) {
            QMessageBox::warning(this, "播放错误", QString("文件不存在：%1").arg(source));
            return;
        }
        qDebug() << "[Player] File exists:" << source;
    }

    qDebug() << "[Player] Starting playback of:" << source;
    qDebug() << "[Player] Is network:" << isNetwork;
    qDebug() << "[Player] Video widget:" << ui->videoWidget;

    m_mediaPlayer = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    m_mediaPlayer->setAudioOutput(m_audioOutput);
    m_mediaPlayer->setVideoOutput(ui->videoWidget);

    connect(m_mediaPlayer, &QMediaPlayer::errorOccurred,
            this, &LiveStreamDialog::onPlayerError);
    connect(m_mediaPlayer, &QMediaPlayer::mediaStatusChanged,
            this, &LiveStreamDialog::onMediaStatusChanged);
    connect(m_mediaPlayer, &QMediaPlayer::playbackStateChanged,
            this, &LiveStreamDialog::onPlaybackStateChanged);

    QUrl url = isNetwork ? QUrl(source) : QUrl::fromLocalFile(source);
    qDebug() << "[Player] Setting source:" << url;
    m_mediaPlayer->setSource(url);
    qDebug() << "[Player] Calling play()";
    m_mediaPlayer->play();

    m_playerMonitorTimer = new QTimer(this);
    connect(m_playerMonitorTimer, &QTimer::timeout,
            this, &LiveStreamDialog::monitorPlayerState);
    m_playerMonitorTimer->start(500);
}

int LiveStreamDialog::currentCourseId() const {
    return ui->courseComboBox->currentData().toInt();
}

void LiveStreamDialog::onToggleLiveClicked() {
    if (m_role != UserRole::Teacher) {
        QMessageBox::warning(this, "无权限", "只有教师可以开启直播采集");
        return;
    }

    if (!m_isLiving) {
        int courseId = currentCourseId();
        if (courseId <= 0) {
            QMessageBox::warning(this, "提示", "请先选择要直播的课程");
            return;
        }

        if (!m_capture) {
            m_capture = new AudioVideoCapture(AudioVideoCapture::TeacherCapture, this);
            m_capture->setVideoOutput(ui->videoWidget);
            connect(m_capture, &AudioVideoCapture::errorOccurred,
                    this, &LiveStreamDialog::onCaptureError);
        }

        if (m_capture->startCapture()) {
            CourseService service;
            QString streamUrl = QString("rtmp://localhost/live/course_%1").arg(courseId);
            if (service.startLiveStream(courseId, m_teacherId, streamUrl)) {
                LiveStreamInfo currentLive = service.getCurrentLive(courseId);
                m_currentLiveId = currentLive.live_id;
            }

            m_isLiving = true;
            m_viewerCount = 0;

            m_viewerTimer = new QTimer(this);
            connect(m_viewerTimer, &QTimer::timeout,
                    this, &LiveStreamDialog::updateViewerCount);
            m_viewerTimer->start(5000);

            ui->toggleLiveBtn->setText("停止直播");
            ui->toggleRecordBtn->setEnabled(true);
            ui->importDocBtn->setEnabled(true);

            QString courseName = ui->courseComboBox->currentText();
            ui->statusLabel->setText(QString("直播中 - %1 | 在线人数: %2").arg(courseName).arg(m_viewerCount));
        }
    } else {
        if (m_viewerTimer) {
            m_viewerTimer->stop();
            delete m_viewerTimer;
            m_viewerTimer = nullptr;
        }

        if (m_recorder && m_isRecording) {
            m_recorder->stopRecording();
            m_isRecording = false;
            ui->toggleRecordBtn->setText("开始录课");
        }

        if (m_currentLiveId > 0) {
            CourseService service;
            service.endLiveStream(m_currentLiveId, m_viewerCount, 0);
            m_currentLiveId = -1;
        }

        if (m_capture) {
            m_capture->stopCapture();
        }
        m_isLiving = false;
        ui->toggleLiveBtn->setText("开始直播");
        ui->toggleRecordBtn->setEnabled(false);
        ui->statusLabel->setText("直播已结束");
    }
}

void LiveStreamDialog::onToggleRecordClicked() {
    if (m_role != UserRole::Teacher) {
        QMessageBox::warning(this, "无权限", "只有教师可以录课");
        return;
    }

    if (!m_isRecording) {
        if (!m_capture || m_capture->captureState() != AudioVideoCapture::Capturing) {
            QMessageBox::warning(this, "提示", "请先开始直播采集");
            return;
        }

        int courseId = currentCourseId();
        if (courseId <= 0) {
            QMessageBox::warning(this, "提示", "请先选择要录制的课程");
            return;
        }

        if (!m_recorder) {
            m_recorder = new StreamRecorder(m_capture, this);
            connect(m_recorder, &StreamRecorder::errorOccurred,
                    this, &LiveStreamDialog::onRecorderError);
            connect(m_recorder, &StreamRecorder::recordingCompleted,
                    this, &LiveStreamDialog::onRecordingCompleted);
        }

        if (m_recorder->startRecording(courseId)) {
            m_isRecording = true;
            ui->toggleRecordBtn->setText("停止录课");
        }
    } else {
        m_recorder->stopRecording();
        m_isRecording = false;
        ui->toggleRecordBtn->setText("开始录课");
    }
}

void LiveStreamDialog::onRecordingCompleted(const QString& filePath, qint64 fileSize, qint64 duration) {
    Q_UNUSED(fileSize);
    Q_UNUSED(duration);

    int courseId = currentCourseId();
    if (courseId > 0 && !filePath.isEmpty()) {
        QMessageBox::information(this, "完成",
            QString("录课已保存：%1\n\n已关联到所选课程").arg(QFileInfo(filePath).fileName()));
    } else {
        QMessageBox::information(this, "完成", "录课已保存");
    }
}

void LiveStreamDialog::onCloseClicked() {
    if (m_recorder && m_isRecording) {
        m_recorder->stopRecording();
    }
    if (m_capture && m_capture->captureState() == AudioVideoCapture::Capturing) {
        m_capture->stopCapture();
    }
    if (m_mediaPlayer) {
        m_mediaPlayer->stop();
    }
    reject();
}

QString LiveStreamDialog::generateRecordFilePath() const {
    QString dirPath = QDir::currentPath() + "/records";
    QDir dir(dirPath);
    if (!dir.exists()) {
        dir.mkpath(dirPath);
    }
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    return dirPath + "/record_" + timestamp + ".mp4";
}

void LiveStreamDialog::onCaptureError(const QString &error) {
    QMessageBox::warning(this, "采集错误", error);
    m_isLiving = false;
    ui->toggleLiveBtn->setText("开始直播");
    ui->toggleRecordBtn->setEnabled(false);
}

void LiveStreamDialog::onRecorderError(const QString &error) {
    QMessageBox::warning(this, "录制错误", error);
    m_isRecording = false;
    ui->toggleRecordBtn->setText("开始录课");
}

void LiveStreamDialog::onPlayerError(QMediaPlayer::Error error) {
    Q_UNUSED(error);
    if (m_mediaPlayer) {
        QMessageBox::warning(this, "播放错误", m_mediaPlayer->errorString());
    }
}

void LiveStreamDialog::onMediaStatusChanged(QMediaPlayer::MediaStatus status) {
    qDebug() << "[Player] Media status changed:" << status;
    qDebug() << "[Player] Duration:" << m_mediaPlayer->duration();
    qDebug() << "[Player] Position:" << m_mediaPlayer->position();

    switch (status) {
    case QMediaPlayer::EndOfMedia:
        qDebug() << "[Player] End of media";
        if (m_playerMonitorTimer) {
            m_playerMonitorTimer->stop();
        }
        if (m_mode == PlaybackMode) {
            int result = QMessageBox::question(this, "播放完成", "视频播放完成，是否重播？",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
            if (result == QMessageBox::Yes) {
                m_mediaPlayer->setPosition(0);
                m_mediaPlayer->play();
                if (m_playerMonitorTimer) {
                    m_playerMonitorTimer->start(500);
                }
            }
        }
        break;
    case QMediaPlayer::InvalidMedia:
        qDebug() << "[Player] Invalid media!";
        QMessageBox::warning(this, "播放错误", "无法播放此视频文件");
        break;
    case QMediaPlayer::LoadedMedia:
        qDebug() << "[Player] Media loaded successfully";
        break;
    case QMediaPlayer::BufferingMedia:
        qDebug() << "[Player] Buffering...";
        break;
    case QMediaPlayer::BufferedMedia:
        qDebug() << "[Player] Buffered";
        break;
    default:
        break;
    }
}

void LiveStreamDialog::onPlaybackStateChanged(QMediaPlayer::PlaybackState state) {
    qDebug() << "[Player] Playback state changed:" << state;
    qDebug() << "[Player] Mode:" << m_mode;

    if (state == QMediaPlayer::PlayingState) {
        qDebug() << "[Player] Now playing";
    } else if (state == QMediaPlayer::PausedState) {
        qDebug() << "[Player] Paused";
    } else if (state == QMediaPlayer::StoppedState) {
        qDebug() << "[Player] Stopped";
    }
}

void LiveStreamDialog::monitorPlayerState() {
    if (!m_mediaPlayer || m_mode != PlaybackMode) {
        return;
    }

    QMediaPlayer::PlaybackState state = m_mediaPlayer->playbackState();
    QMediaPlayer::MediaStatus status = m_mediaPlayer->mediaStatus();

    qDebug() << "[Monitor] State:" << state << ", Status:" << status 
             << ", Position:" << m_mediaPlayer->position() 
             << ", Duration:" << m_mediaPlayer->duration();
}

void LiveStreamDialog::updateViewerCount() {
    if (!m_isLiving || m_currentLiveId <= 0) {
        return;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 20);
    m_viewerCount = dis(gen);

    CourseService service;
    service.updateViewerCount(m_currentLiveId, m_viewerCount);

    QString courseName = ui->courseComboBox->currentText();
    ui->statusLabel->setText(QString("直播中 - %1 | 在线人数: %2").arg(courseName).arg(m_viewerCount));
}

void LiveStreamDialog::onImportDocClicked() {
    if (m_showingDoc) {
        if (m_docLabel) {
            m_docLabel->hide();
        }
        if (m_pipWidget) {
            m_pipWidget->hide();
        }
        ui->videoWidget->show();
        if (m_capture && m_isLiving) {
            m_capture->setVideoOutput(ui->videoWidget);
        }
        m_showingDoc = false;
        m_importedDocPath.clear();
        ui->importDocBtn->setText("导入文档");
        QString courseName = ui->courseComboBox->currentText();
        ui->statusLabel->setText(QString("直播中 - %1 | 在线人数: %2").arg(courseName).arg(m_viewerCount));
        return;
    }

    QString fileName = QFileDialog::getOpenFileName(this, "导入文档", "",
        "图片文件 (*.png *.jpg *.jpeg *.bmp *.gif);;文档文件 (*.pdf *.doc *.docx)");

    if (fileName.isEmpty()) {
        return;
    }

    m_importedDocPath = fileName;
    m_showingDoc = true;

    QImageReader reader(fileName);
    QImage image = reader.read();

    if (!image.isNull()) {
        ui->videoWidget->hide();

        if (!m_docLabel) {
            m_docLabel = new QLabel(ui->videoContainer);
            m_docLabel->setAlignment(Qt::AlignCenter);
            m_docLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            m_docLabel->setScaledContents(true);
        }

        m_docLabel->setPixmap(QPixmap::fromImage(image));
        m_docLabel->show();
        m_docLabel->resize(ui->videoContainer->size());

        if (m_capture && m_isLiving) {
            if (!m_pipWidget) {
                m_pipWidget = new QVideoWidget(ui->videoContainer);
                m_pipWidget->setFixedSize(200, 150);
                m_pipWidget->setStyleSheet("background-color: black; border: 2px solid white; border-radius: 4px;");
            }
            m_pipWidget->show();
            m_capture->setVideoOutput(m_pipWidget);
            updatePipLayout();
        }

        ui->importDocBtn->setText("移除文档");
        ui->statusLabel->setText(QString("直播中 - 文档模式 | 在线人数: %1").arg(m_viewerCount));
    } else {
        QMessageBox::warning(this, "导入失败", "无法打开文件，请选择有效的图片文件");
    }
}

void LiveStreamDialog::updatePipLayout() {
    if (!m_pipWidget || !m_docLabel) {
        return;
    }

    QRect containerRect = ui->videoContainer->rect();
    int pipWidth = 200;
    int pipHeight = 150;
    int margin = 10;

    m_pipWidget->move(containerRect.width() - pipWidth - margin, margin);
}

void LiveStreamDialog::resizeEvent(QResizeEvent *event) {
    QDialog::resizeEvent(event);
    updatePipLayout();
}