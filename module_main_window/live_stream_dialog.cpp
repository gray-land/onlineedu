#include "live_stream_dialog.h"
#include "ui_live_stream_dialog.h"
#include "audio_video_capture.h"
#include "stream_recorder.h"
#include "video_compositor.h"
#include "course_service.h"
#include "module_interact_qml/qml_engine_wrap.h"
#include "module_network/tcp_client.h"
#include <QMessageBox>
#include <QDateTime>
#include <QJsonArray>
#include <QDir>
#include <QVideoWidget>
#include <QTimer>
#include <QFileInfo>
#include <QDebug>
#include <QFileDialog>
#include <QPixmap>
#include <QImageReader>
#include <QBuffer>
#include <QIODevice>
#include <QApplication>
#include <QGuiApplication>
#include <QPainter>
#include <QHBoxLayout>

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
      m_isClosing(false),
      m_currentLiveId(-1),
      m_viewerCount(0),
      m_viewerTimer(nullptr),
      m_qmlEngine(nullptr),
      m_tcpClient(nullptr),
      m_danmuInput(nullptr),
      m_sendDanmuBtn(nullptr),
      m_danmuLog(nullptr),
      m_compositor(nullptr),
      m_cameraEnabled(true) {
    ui->setupUi(this);

    connect(ui->toggleLiveBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onToggleLiveClicked);
    connect(ui->toggleRecordBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onToggleRecordClicked);
    connect(ui->closeBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onCloseClicked);
    connect(ui->importDocBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onImportDocClicked);
    connect(ui->viewOnlineBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onViewOnlineClicked);
    connect(ui->cameraBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onCameraBtnClicked);
    connect(ui->micBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onMicBtnClicked);

    setupUiByMode();
    setupWhiteboardAndDanmu();

    QHBoxLayout* centerLayout = ui->centerLayout;
    if (centerLayout) {
        centerLayout->setStretchFactor(ui->whiteboardContainer, 5);
        centerLayout->setStretchFactor(ui->videoContainer, 1);
    }

    ui->videoContainer->setFixedWidth(320);
    ui->videoContainer->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    ui->whiteboardContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    ui->videoWidget->setStyleSheet("background-color: black;");
    ui->videoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    setWindowState(Qt::WindowMaximized);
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
    if (m_tcpClient) {
        m_tcpClient->disconnectFromServer();
        delete m_tcpClient;
    }
    delete m_qmlEngine;
    delete m_compositor;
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
        // Auto-detect: if source is HTTP URL, play as network stream
        startPlayer(m_source, m_source.startsWith("http://") || m_source.startsWith("https://"));
        // Check if a document snapshot was saved alongside the recording
        QTimer::singleShot(1000, this, [this]() {
            tryLoadDocumentOverlay();
        });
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
            connect(m_capture, &AudioVideoCapture::errorOccurred,
                    this, &LiveStreamDialog::onCaptureError);
        }

        m_capture->setVideoOutput(ui->videoWidget);
        
        if (m_capture->startCapture()) {
            if (!m_compositor && m_qmlEngine) {
                m_compositor = new VideoCompositor(this);
                m_compositor->setWhiteboardSource(m_qmlEngine->findChild<QQuickWidget*>());
                m_compositor->setCameraSource(ui->videoWidget);
                m_compositor->setCameraCapture(m_capture);
                m_compositor->setCameraSize(QSize(320, 240));
                connect(m_compositor, &VideoCompositor::frameComposited,
                        this, &LiveStreamDialog::onCompositedFrame);
            }
            if (m_compositor) {
                m_compositor->startCompositing(15);
            }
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

            if (m_tcpClient && m_tcpClient->isConnected()) {
                m_tcpClient->joinRoom(QString("course_%1").arg(courseId), "teacher");
                m_tcpClient->startPush(QString("course_%1").arg(courseId));
                m_danmuLog->appendPlainText("[系统] 已加入直播间并开始推流");
            }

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

        if (m_tcpClient) {
            m_tcpClient->stopPush();
            m_tcpClient->leaveRoom();
            m_danmuLog->appendPlainText("[系统] 已停止推流并离开直播间");
        }

        if (m_compositor) {
            m_compositor->stopCompositing();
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
            if (m_qmlEngine) {
                m_recorder->setWhiteboardWidget(m_qmlEngine->quickWidget());
            }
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
        m_recorder->saveRecordToDatabase();
        m_isRecording = false;
        ui->toggleRecordBtn->setText("开始录课");
    }
}

void LiveStreamDialog::onRecordingCompleted(const QString& filePath, qint64 fileSize, qint64 duration) {
    Q_UNUSED(fileSize);
    Q_UNUSED(duration);

    // Skip dialog during close to prevent event loop nesting
    if (m_isClosing) {
        qDebug() << "[Dialog] Recording completed while closing, skipping alert";
        return;
    }

    // If teacher had a document imported, save a copy alongside the recording
    if (!m_importedDocPath.isEmpty()) {
        QFileInfo vidInfo(filePath);
        QString docCopyPath = vidInfo.absolutePath() + "/" + vidInfo.completeBaseName() + "_doc.png";
        if (QFile::copy(m_importedDocPath, docCopyPath)) {
            qDebug() << "[Dialog] Document saved alongside recording:" << docCopyPath;
        }
    }

    int courseId = currentCourseId();
    if (courseId > 0 && !filePath.isEmpty()) {
        QMessageBox::information(this, "完成",
            QString("录课已保存：%1\n\n已关联到所选课程").arg(QFileInfo(filePath).fileName()));
    } else {
        QMessageBox::information(this, "完成", "录课已保存");
    }
}

void LiveStreamDialog::onCloseClicked() {
    if (m_isClosing) return;
    m_isClosing = true;
    m_isRecording = false;
    m_isLiving = false;

    // Stop timers first (fast, non-blocking)
    if (m_viewerTimer) {
        m_viewerTimer->stop();
        delete m_viewerTimer;
        m_viewerTimer = nullptr;
    }
    if (m_playerMonitorTimer) {
        m_playerMonitorTimer->stop();
        delete m_playerMonitorTimer;
        m_playerMonitorTimer = nullptr;
    }

    // Hide dialog immediately before any blocking operations
    hide();
    QApplication::processEvents();
    QApplication::processEvents();

    // Stop recorder FIRST, then cleanup other resources.
    if (m_recorder) {
        m_recorder->stopRecording();  // MP4 finalization (blocks, but dialog already hidden)
        m_recorder->saveRecordToDatabase();  // DB save AFTER stop
        delete m_recorder;
        m_recorder = nullptr;
    }

    if (m_currentLiveId > 0) {
        CourseService service;
        service.endLiveStream(m_currentLiveId, m_viewerCount, 0);
        m_currentLiveId = -1;
    }
    if (m_capture) {
        m_capture->stopCapture();
        delete m_capture;
        m_capture = nullptr;
    }
    if (m_mediaPlayer) {
        m_mediaPlayer->stop();
        delete m_mediaPlayer;
        m_mediaPlayer = nullptr;
    }
    if (m_audioOutput) {
        delete m_audioOutput;
        m_audioOutput = nullptr;
    }
    if (m_tcpClient) {
        m_tcpClient->disconnectFromServer();
        delete m_tcpClient;
        m_tcpClient = nullptr;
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

    // 从数据库读取真实的在线人数（由学生端进出课堂时原子增减）
    CourseService service;
    LiveStreamInfo live = service.getCurrentLive(currentCourseId());
    m_viewerCount = (live.live_id > 0) ? live.viewer_count : 0;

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
        ui->videoWidget->setStyleSheet("background-color: black;");
        if (m_capture && m_isLiving && m_cameraEnabled) {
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
        ui->videoWidget->setStyleSheet("background-color: #333333;");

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
    QRect containerRect = ui->videoContainer->rect();
    int pipWidth = 200;
    int pipHeight = 150;
    int margin = 10;

    // Update doc mode PIP position
    if (m_pipWidget && m_pipWidget->isVisible()) {
        m_pipWidget->move(containerRect.width() - pipWidth - margin, margin);
    }
}

void LiveStreamDialog::tryLoadDocumentOverlay() {
    if (m_mode != PlaybackMode || m_source.isEmpty()) {
        return;
    }

    // For HTTP URLs, we can't check local file system directly
    if (m_source.startsWith("http://") || m_source.startsWith("https://")) {
        return;
    }

    QFileInfo vidInfo(m_source);

    // First, try to load document snapshot
    QString docPath = vidInfo.absolutePath() + "/" + vidInfo.completeBaseName() + "_doc.png";
    QString loadPath;
    QString modeLabel;

    if (QFile::exists(docPath)) {
        loadPath = docPath;
        modeLabel = "回放中 - 文档模式";
    } else {
        // Try screen snapshot
        QString scrnPath = vidInfo.absolutePath() + "/" + vidInfo.completeBaseName() + "_scrn.png";
        if (QFile::exists(scrnPath)) {
            loadPath = scrnPath;
            modeLabel = "回放中 - 投屏模式";
        }
    }

    if (loadPath.isEmpty()) {
        qDebug() << "[Dialog] No document or screen snapshot found for:" << m_source;
        return;
    }

    qDebug() << "[Dialog] Loading overlay from:" << loadPath;

    QImageReader reader(loadPath);
    QImage image = reader.read();
    if (image.isNull()) {
        return;
    }

    // Hide original video from full view, show it as PIP
    m_showingDoc = true;
    m_importedDocPath = loadPath;

    if (!m_docLabel) {
        m_docLabel = new QLabel(ui->videoContainer);
        m_docLabel->setAlignment(Qt::AlignCenter);
        m_docLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        m_docLabel->setScaledContents(true);
    }

    m_docLabel->setPixmap(QPixmap::fromImage(image));
    m_docLabel->show();
    m_docLabel->raise();
    m_docLabel->resize(ui->videoContainer->size());

    // Create a small PIP video widget for the playback video
    if (!m_pipWidget) {
        m_pipWidget = new QVideoWidget(ui->videoContainer);
        m_pipWidget->setFixedSize(200, 150);
        m_pipWidget->setStyleSheet("background-color: black; border: 2px solid white; border-radius: 4px;");
    }
    m_pipWidget->show();
    m_pipWidget->raise();
    if (m_mediaPlayer) {
        m_mediaPlayer->setVideoOutput(m_pipWidget);
    }
    updatePipLayout();

    ui->statusLabel->setText(modeLabel);
}

void LiveStreamDialog::resizeEvent(QResizeEvent *event) {
    QDialog::resizeEvent(event);
    updatePipLayout();
}

void LiveStreamDialog::setupWhiteboardAndDanmu() {
    m_qmlEngine = new QmlEngineWrap(ui->whiteboardContainer);
    m_qmlEngine->loadWhiteboardWithDanmu();
    ui->whiteboardLayout->addWidget(m_qmlEngine);

    m_danmuInput = ui->danmuInput;
    m_sendDanmuBtn = ui->sendDanmuBtn;
    m_danmuLog = ui->danmuLog;

    connect(m_sendDanmuBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::on_sendDanmuBtn_clicked);
    connect(m_danmuInput, &QLineEdit::returnPressed,
            this, &LiveStreamDialog::on_sendDanmuBtn_clicked);

    m_tcpClient = new TcpClient(this);
    m_qmlEngine->setTcpClient(m_tcpClient);

    connect(m_tcpClient, &TcpClient::danmakuReceived,
            this, &LiveStreamDialog::onDanmuReceived);
    connect(m_tcpClient, &TcpClient::userListReceived,
            this, &LiveStreamDialog::onUserListReceived);

    connect(m_tcpClient, &TcpClient::connected, [this]() {
        m_danmuLog->appendPlainText("[网络] 已连接到弹幕服务器");
    });
    connect(m_tcpClient, &TcpClient::disconnected, [this]() {
        m_danmuLog->appendPlainText("[网络] 已断开弹幕服务器连接");
    });

    m_tcpClient->connectToServer("127.0.0.1");
}

void LiveStreamDialog::on_sendDanmuBtn_clicked() {
    QString text = m_danmuInput->text().trimmed();
    if (text.isEmpty())
        return;

    if (m_tcpClient && m_tcpClient->isConnected()) {
        m_tcpClient->sendDanmaku("teacher", text);
        m_danmuLog->appendPlainText(QString("[教师] %1").arg(text));
    } else {
        m_danmuLog->appendPlainText("[教师] " + text);
        m_qmlEngine->sendDanmu(QString("[教师] %1").arg(text));
    }

    m_danmuInput->clear();
}

void LiveStreamDialog::onDanmuReceived(const QString& nickname,
                                        const QString& content,
                                        const QString& color) {
    Q_UNUSED(color);
    QString displayText = QString("[%1] %2").arg(nickname, content);
    m_danmuLog->appendPlainText(displayText);
}

void LiveStreamDialog::onViewOnlineClicked() {
    if (!m_tcpClient || !m_tcpClient->isConnected()) {
        QMessageBox::warning(this, "提示", "未连接到服务器");
        return;
    }
    if (m_currentLiveId <= 0) {
        QMessageBox::warning(this, "提示", "请先开始直播");
        return;
    }
    QString streamId = QString("course_%1").arg(currentCourseId());
    m_tcpClient->requestUserList(streamId);
}

void LiveStreamDialog::onUserListReceived(const QJsonArray& users) {
    QStringList names;
    for (const QJsonValue& val : users) {
        if (val.isObject()) {
            names.append(val.toObject()["nickname"].toString());
        }
    }

    QString title = QString("在线学生名单 (%1人)").arg(names.size());
    QString content = names.isEmpty() ? "暂无在线学生" : names.join("\n");

    QMessageBox::information(this, title, content);
}

void LiveStreamDialog::onCameraBtnClicked() {
    if (!m_capture) {
        QMessageBox::warning(this, "提示", "未初始化采集设备");
        return;
    }

    m_cameraEnabled = !m_cameraEnabled;
    
    if (m_cameraEnabled) {
        ui->cameraBtn->setText("关闭摄像头");
        ui->videoWidget->setStyleSheet("background-color: black;");
        m_capture->setVideoOutput(ui->videoWidget);
        if (m_capture->captureState() == AudioVideoCapture::Idle) {
            m_capture->startCapture();
        }
    } else {
        ui->cameraBtn->setText("开启摄像头");
        m_capture->setVideoOutput(nullptr);
        ui->videoWidget->setStyleSheet("background-color: #f5f5f5;");
        QImage blankImage(ui->videoWidget->size(), QImage::Format_ARGB32);
        blankImage.fill(QColor("#f5f5f5"));
        QVideoFrameFormat format(blankImage.size(), QVideoFrameFormat::Format_ARGB8888);
        QVideoFrame blankFrame(format);
        if (blankFrame.map(QVideoFrame::WriteOnly)) {
            memcpy(blankFrame.bits(0), blankImage.constBits(), blankImage.sizeInBytes());
            blankFrame.unmap();
        }
        ui->videoWidget->videoSink()->setVideoFrame(blankFrame);
    }
}

void LiveStreamDialog::onCompositedFrame(const QVideoFrame &frame)
{
    if (!m_isLiving || !m_tcpClient || !m_tcpClient->isConnected()) {
        return;
    }

    if (!frame.isValid()) {
        return;
    }

    QImage image = frame.toImage();
    if (image.isNull()) {
        return;
    }

    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "JPEG", 60);
    buffer.close();

    m_tcpClient->pushFrame(byteArray);
}

void LiveStreamDialog::onMicBtnClicked() {
    if (!m_capture) {
        QMessageBox::warning(this, "提示", "未初始化采集设备");
        return;
    }

    bool enabled = m_capture->isMicrophoneEnabled();
    m_capture->setMicrophoneEnabled(!enabled);

    if (!enabled) {
        ui->micBtn->setText("关闭麦克风");
    } else {
        ui->micBtn->setText("开启麦克风");
    }
}

void LiveStreamDialog::closeEvent(QCloseEvent *event) {
    if (!m_isClosing) {
        onCloseClicked();
    }
    event->accept();
}