#include "live_session_dialog.h"
#include "student_biz_logic.h"
#include "module_interact_qml/qml_engine_wrap.h"
#include "module_network/tcp_client.h"
#include "module_course_mgr/course_service.h"
#include "database/dao_live_stream.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QCloseEvent>
#include <QKeyEvent>
#include <QVideoWidget>
#include <QGridLayout>
#include <QTimer>
#include <QRandomGenerator>
#include <QDebug>
#include <QQuickItem>
#include <QtConcurrent/QtConcurrent>
#include <QApplication>

LiveSessionDialog::LiveSessionDialog(StudentBizLogic* bizLogic,
                                      int courseId,
                                      const QString& courseName,
                                      const UserInfo& user,
                                      QWidget *parent)
    : QDialog(parent)
    , m_bizLogic(bizLogic)
    , m_qmlWhiteboard(nullptr)
    , m_qmlDanmu(nullptr)
    , m_streamPlayer(nullptr)
    , m_courseId(courseId)
    , m_courseName(courseName)
    , m_user(user)
    , m_isFullscreen(false)
    , m_danmuEnabled(true)
{
    setWindowTitle(QString("直播 - %1").arg(courseName));
    setMinimumSize(900, 600);
    resize(1200, 750);

    // 从数据库获取直播推流地址
    CourseService service;
    LiveStreamInfo live = service.getCurrentLive(courseId);
    m_streamUrl = live.stream_url;

    setupUi();
    setupConnections();

    // 定时轮询教师弹幕开关状态 (每3秒)
    QTimer* danmakuPollTimer = new QTimer(this);
    connect(danmakuPollTimer, &QTimer::timeout, this, [this]() {
        DaoLiveStream daoLive;
        bool teacherEnabled = daoLive.isDanmakuEnabled(m_courseId);
        if (!teacherEnabled && m_danmuEnabled) {
            // 教师关闭了弹幕 → 强制关闭
            m_danmuEnabled = false;
            m_toggleDanmuBtn->setText("弹幕:关(师)");
            m_toggleDanmuBtn->setStyleSheet(
                "QPushButton { background: #FF5722; color: white; border: none;"
                "padding: 4px 8px; border-radius: 3px; font-size: 12px; }");
            m_toggleDanmuBtn->setEnabled(false);
            if (m_qmlDanmu) {
                QQuickWidget* qw = m_qmlDanmu->findChild<QQuickWidget*>();
                if (qw && qw->rootObject()) {
                    qw->rootObject()->setProperty("danmuVisible", false);
                    QMetaObject::invokeMethod(qw->rootObject(), "clearDanmu");
                }
            }
            m_danmuLog->appendPlainText("[系统] 教师已关闭全班弹幕");
        } else if (teacherEnabled && !m_danmuEnabled
                   && m_toggleDanmuBtn->text() == "弹幕:关(师)") {
            // 教师重新开启弹幕 → 恢复学生本地设置
            m_danmuEnabled = true;
            m_toggleDanmuBtn->setText("弹幕:开");
            m_toggleDanmuBtn->setEnabled(true);
            m_toggleDanmuBtn->setStyleSheet(
                "QPushButton { background: #4CAF50; color: white; border: none;"
                "padding: 4px 8px; border-radius: 3px; font-size: 12px; }"
                "QPushButton:hover { background: #45a049; }");
            if (m_qmlDanmu) {
                QQuickWidget* qw = m_qmlDanmu->findChild<QQuickWidget*>();
                if (qw && qw->rootObject()) {
                    qw->rootObject()->setProperty("danmuVisible", true);
                }
            }
            m_danmuLog->appendPlainText("[系统] 教师已开启全班弹幕");
        }
    });
    danmakuPollTimer->start(3000);

    enterLiveRoom();

    // 启动视频播放
    if (!m_streamUrl.isEmpty()) {
        startVideoPlayer(m_streamUrl);
    }
}

LiveSessionDialog::~LiveSessionDialog() {
    // 先断开所有信号防止回调触发重启
    if (m_streamPlayer) {
        m_streamPlayer->disconnect();
    }
    // 停止播放器（m_stoppedByUser 防止自动重启）
    if (m_streamPlayer) {
        m_streamPlayer->stop();
    }
    // TCP 断开可以在析构中直接调用（对象即将销毁）
    m_bizLogic->disconnectLiveServer();
}

void LiveSessionDialog::closeEvent(QCloseEvent* event) {
    if (m_isCleaningUp) {
        event->accept();
        return;
    }
    m_isCleaningUp = true;

    // 立即隐藏窗口，视觉上立即关闭
    hide();

    // 禁用所有 UI 交互
    setEnabled(false);

    // 断开 StreamPlayer 所有信号，防止 StoppedState 触发自动重启
    if (m_streamPlayer) {
        m_streamPlayer->disconnect();
    }

    // 停止视频播放（异步安全，信号已断开）
    if (m_streamPlayer) {
        m_streamPlayer->stop();
    }

    // TCP 断开放到线程池避免阻塞 UI
    StudentBizLogic* bizLogic = m_bizLogic;
    QtConcurrent::run([bizLogic]() {
        if (bizLogic) {
            bizLogic->disconnectLiveServer();
        }
    });

    event->accept();
}

bool LiveSessionDialog::event(QEvent* event) {
    if (event->type() == QEvent::WindowStateChange) {
        m_isFullscreen = (windowState() & Qt::WindowFullScreen);
        updateFullscreenButton();
    }
    return QDialog::event(event);
}

void LiveSessionDialog::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape && m_isFullscreen) {
        onToggleFullscreen();
        return;
    }
    if (event->key() == Qt::Key_F11 || (event->key() == Qt::Key_F && event->modifiers() & Qt::ControlModifier)) {
        onToggleFullscreen();
        return;
    }
    QDialog::keyPressEvent(event);
}

void LiveSessionDialog::updateFullscreenButton() {
    m_fullscreenBtn->setText(m_isFullscreen ? "退出全屏" : "全屏");
}

void LiveSessionDialog::setupUi() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 4, 4, 4);

    // ── Header: course title + fullscreen toggle ──
    QHBoxLayout* headerLayout = new QHBoxLayout();
    QLabel* titleLabel = new QLabel(QString("直播中 - %1").arg(m_courseName), this);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();

    // 弹幕开关
    m_toggleDanmuBtn = new QPushButton("弹幕: 开", this);
    m_toggleDanmuBtn->setFixedWidth(80);
    m_toggleDanmuBtn->setStyleSheet(
        "QPushButton { background: #4CAF50; color: white; border: none; padding: 4px 8px;"
        "border-radius: 3px; font-size: 12px; }"
        "QPushButton:hover { background: #45a049; }");
    headerLayout->addWidget(m_toggleDanmuBtn);

    // 全屏按钮
    m_fullscreenBtn = new QPushButton("全屏", this);
    m_fullscreenBtn->setFixedWidth(80);
    m_fullscreenBtn->setStyleSheet(
        "QPushButton { background: #2196F3; color: white; border: none; padding: 4px 8px;"
        "border-radius: 3px; font-size: 12px; }"
        "QPushButton:hover { background: #0b7dda; }");
    headerLayout->addWidget(m_fullscreenBtn);

    mainLayout->addLayout(headerLayout);

    // ── Center: QML whiteboard (left) + video player + danmu overlay (right) ──
    QWidget* centerWidget = new QWidget(this);
    QHBoxLayout* centerLayout = new QHBoxLayout(centerWidget);
    centerLayout->setContentsMargins(0, 0, 0, 0);

    // Left: QML whiteboard
    QWidget* whiteboardContainer = new QWidget(centerWidget);
    QVBoxLayout* wbLayout = new QVBoxLayout(whiteboardContainer);
    wbLayout->setContentsMargins(0, 0, 0, 0);
    m_qmlWhiteboard = new QmlEngineWrap(whiteboardContainer);
    m_qmlWhiteboard->loadWhiteboardWithDanmu();
    wbLayout->addWidget(m_qmlWhiteboard);
    centerLayout->addWidget(whiteboardContainer, 3);

    // Right: video player + danmu overlay
    QWidget* videoContainer = new QWidget(centerWidget);
    QVBoxLayout* videoOuterLayout = new QVBoxLayout(videoContainer);
    videoOuterLayout->setContentsMargins(0, 0, 0, 0);

    // Use QGridLayout to overlay danmu on top of video (both at 0,0)
    QWidget* playerFrame = new QWidget(videoContainer);
    playerFrame->setStyleSheet("background-color: black;");
    QGridLayout* playerGrid = new QGridLayout(playerFrame);
    playerGrid->setContentsMargins(0, 0, 0, 0);
    playerGrid->setSpacing(0);

    // Layer 0: QVideoWidget
    m_videoWidget = new QVideoWidget();
    m_videoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    playerGrid->addWidget(m_videoWidget, 0, 0);

    // Layer 1: Danmu overlay QML (transparent, on top)
    QWidget* danmuOverlayContainer = new QWidget();
    danmuOverlayContainer->setAttribute(Qt::WA_TransparentForMouseEvents);
    danmuOverlayContainer->setStyleSheet("background-color: transparent;");
    QVBoxLayout* danmuOverlayLayout = new QVBoxLayout(danmuOverlayContainer);
    danmuOverlayLayout->setContentsMargins(0, 0, 0, 0);

    m_qmlDanmu = new QmlEngineWrap(danmuOverlayContainer);
    m_qmlDanmu->setStyleSheet("background-color: transparent;");
    m_qmlDanmu->loadDanmuOverlay();
    danmuOverlayLayout->addWidget(m_qmlDanmu);

    playerGrid->addWidget(danmuOverlayContainer, 0, 0);
    danmuOverlayContainer->raise();  // Ensure danmu is on top

    // Status label
    m_videoStatusLabel = new QLabel("正在连接直播流...", playerFrame);
    m_videoStatusLabel->setAlignment(Qt::AlignCenter);
    m_videoStatusLabel->setStyleSheet(
        "color: white; background-color: rgba(0,0,0,128); font-size: 13px; padding: 4px;");
    playerGrid->addWidget(m_videoStatusLabel, 1, 0);

    videoOuterLayout->addWidget(playerFrame);
    centerLayout->addWidget(videoContainer, 2);

    mainLayout->addWidget(centerWidget, 1);

    // ── Control bar: network + danmu ──
    QHBoxLayout* controlLayout = new QHBoxLayout();

    m_connectServerBtn = new QPushButton("连接服务", this);
    m_disconnectServerBtn = new QPushButton("断开连接", this);
    m_disconnectServerBtn->setEnabled(false);
    m_networkStatusLabel = new QLabel("● 未连接", this);
    m_networkStatusLabel->setStyleSheet("color: gray; font-size: 12px;");
    m_danmuInput = new QLineEdit(this);
    m_danmuInput->setPlaceholderText("输入弹幕内容，回车发送...");
    m_sendDanmuBtn = new QPushButton("发送弹幕", this);

    controlLayout->addWidget(m_connectServerBtn);
    controlLayout->addWidget(m_disconnectServerBtn);
    controlLayout->addWidget(m_networkStatusLabel);
    controlLayout->addWidget(m_danmuInput, 1);
    controlLayout->addWidget(m_sendDanmuBtn);
    mainLayout->addLayout(controlLayout);

    // ── Log output ──
    m_danmuLog = new QPlainTextEdit(this);
    m_danmuLog->setReadOnly(true);
    m_danmuLog->setMaximumHeight(80);
    mainLayout->addWidget(m_danmuLog);

    setLayout(mainLayout);
}

void LiveSessionDialog::setupConnections() {
    TcpClient* client = m_bizLogic->tcpClient();

    // Fullscreen & danmu toggle
    connect(m_fullscreenBtn, &QPushButton::clicked,
            this, &LiveSessionDialog::onToggleFullscreen);
    connect(m_toggleDanmuBtn, &QPushButton::clicked,
            this, &LiveSessionDialog::onToggleDanmu);

    // TCP network signals
    connect(client, &TcpClient::connected,
            this, &LiveSessionDialog::onNetworkConnected);
    connect(client, &TcpClient::disconnected,
            this, &LiveSessionDialog::onNetworkDisconnected);
    connect(client, &TcpClient::connectionError,
            this, &LiveSessionDialog::onNetworkError);

    // Danmu from server
    connect(client, &TcpClient::danmakuReceived,
            this, &LiveSessionDialog::onDanmuReceived);

    // Biz logic signals
    connect(m_bizLogic, &StudentBizLogic::liveConnected, this, [this]() {
        m_danmuLog->appendPlainText("[系统] 直播间已就绪");
        m_connectServerBtn->setEnabled(false);
        m_disconnectServerBtn->setEnabled(true);
    });
    connect(m_bizLogic, &StudentBizLogic::liveDisconnected, this, [this]() {
        m_danmuLog->appendPlainText("[系统] 已离开直播间");
        m_connectServerBtn->setEnabled(true);
        m_disconnectServerBtn->setEnabled(false);
    });
    connect(m_bizLogic, &StudentBizLogic::liveError, this,
            [this](const QString& msg) {
        m_danmuLog->appendPlainText("[错误] " + msg);
    });

    // Pass TcpClient to whiteboard QML engine for danmu rendering
    m_qmlWhiteboard->setTcpClient(client);

    // Enter key in danmu input
    connect(m_danmuInput, &QLineEdit::returnPressed,
            this, &LiveSessionDialog::on_sendDanmuBtn_clicked);
}

void LiveSessionDialog::enterLiveRoom() {
    m_danmuLog->appendPlainText("[网络] 正在连接服务器...");
    m_bizLogic->connectLiveServer();

    QTimer::singleShot(1000, this, [this]() {
        if (m_bizLogic->isLiveConnected()) {
            m_bizLogic->enterLiveStream(m_courseId);
            m_danmuLog->appendPlainText(
                QString("[系统] 已进入课程 %1 的直播间").arg(m_courseName));
        } else {
            m_danmuLog->appendPlainText("[网络] 连接服务器失败，请检查服务端是否启动");
        }
    });
}

void LiveSessionDialog::startVideoPlayer(const QString& streamUrl) {
    if (streamUrl.isEmpty()) {
        m_videoStatusLabel->setText("直播地址为空");
        return;
    }

    m_streamPlayer = new StreamPlayer(this);
    m_streamPlayer->setVideoOutput(m_videoWidget);

    connect(m_streamPlayer, &StreamPlayer::started, this, [this]() {
        m_videoStatusLabel->setText(QString("直播中 - %1").arg(m_courseName));
        m_videoStatusLabel->hide();
    });
    connect(m_streamPlayer, &StreamPlayer::buffering, this, [this](int progress) {
        Q_UNUSED(progress)
        m_videoStatusLabel->setText("缓冲中...");
        m_videoStatusLabel->show();
    });
    connect(m_streamPlayer, &StreamPlayer::errorOccurred, this, [this](const QString& error) {
        m_videoStatusLabel->setText("播放错误: " + error);
        m_videoStatusLabel->show();
        m_danmuLog->appendPlainText("[播放] " + error);
    });
    connect(m_streamPlayer, &StreamPlayer::streamStarted, this, [this]() {
        m_videoStatusLabel->hide();
    });

    m_danmuLog->appendPlainText("[播放] 正在连接直播流...");

    // Mock: 本地文件用 playLocalFile，网络流用 playNetworkStream
    if (streamUrl.startsWith("file://")) {
        QString localPath = streamUrl.mid(8); // Remove "file:///"
#ifdef Q_OS_WIN
        if (localPath.startsWith('/')) localPath = localPath.mid(1);
#endif
        m_streamPlayer->playLocalFile(localPath);
    } else {
        m_streamPlayer->playNetworkStream(streamUrl);
    }

    // Mock danmu timer: 模拟弹幕效果（不依赖TCP服务器）
    QTimer* mockDanmuTimer = new QTimer(this);
    QStringList mockMessages = {
        "欢迎进入直播间！", "讲得真好！", "666", "老师辛苦了",
        "这个知识点很重要", "懂了懂了", "打卡", "来了来了",
        "有回放吗？", "好清晰", "听不懂", "牛啊",
        "哈哈哈", "学到了", "mark一下", "有人吗？",
        "前排围观", "老师在哪里？", "正在看", ""
    };
    QStringList mockNames = {"小明", "小红", "同学A", "码农", "学霸", "路人甲", "匿名"};
    connect(mockDanmuTimer, &QTimer::timeout, this, [this, mockMessages, mockNames]() mutable {
        if (!m_danmuEnabled) return;
        QString msg = mockMessages[QRandomGenerator::global()->bounded(mockMessages.size())];
        QString name = mockNames[QRandomGenerator::global()->bounded(mockNames.size())];
        addDanmuOverlay(msg, name);
        m_danmuLog->appendPlainText(QString("[%1] %2").arg(name, msg));
    });
    mockDanmuTimer->start(2500); // 每2.5秒一条弹幕
}

// ======================== Fullscreen ========================

void LiveSessionDialog::onToggleFullscreen() {
    if (m_isFullscreen) {
        setWindowState(windowState() & ~Qt::WindowFullScreen);
        m_isFullscreen = false;
    } else {
        setWindowState(windowState() | Qt::WindowFullScreen);
        m_isFullscreen = true;
    }
    updateFullscreenButton();
}

// ======================== Danmu Toggle ========================

void LiveSessionDialog::onToggleDanmu() {
    m_danmuEnabled = !m_danmuEnabled;
    if (m_danmuEnabled) {
        m_toggleDanmuBtn->setText("弹幕: 开");
        m_toggleDanmuBtn->setStyleSheet(
            "QPushButton { background: #4CAF50; color: white; border: none; padding: 4px 8px;"
            "border-radius: 3px; font-size: 12px; }"
            "QPushButton:hover { background: #45a049; }");
        if (m_qmlDanmu) {
            QQuickItem* root = m_qmlDanmu->findChild<QQuickWidget*>()->rootObject();
            if (root) {
                root->setProperty("danmuVisible", true);
            }
        }
    } else {
        m_toggleDanmuBtn->setText("弹幕: 关");
        m_toggleDanmuBtn->setStyleSheet(
            "QPushButton { background: #9E9E9E; color: white; border: none; padding: 4px 8px;"
            "border-radius: 3px; font-size: 12px; }");
        if (m_qmlDanmu) {
            QQuickItem* root = m_qmlDanmu->findChild<QQuickWidget*>()->rootObject();
            if (root) {
                root->setProperty("danmuVisible", false);
                QMetaObject::invokeMethod(root, "clearDanmu");
            }
        }
    }
}

// ======================== Danmu ========================

void LiveSessionDialog::on_sendDanmuBtn_clicked() {
    QString text = m_danmuInput->text().trimmed();
    if (text.isEmpty())
        return;

    m_bizLogic->sendDanmu(text);

    QString displayName = m_user.real_name.isEmpty()
                              ? m_user.username
                              : m_user.real_name;
    m_danmuLog->appendPlainText(QString("[%1] %2").arg(displayName, text));

    // 同时显示在视频弹幕叠加层
    addDanmuOverlay(text, displayName);

    m_danmuInput->clear();
}

void LiveSessionDialog::addDanmuOverlay(const QString& text, const QString& nickname) {
    if (!m_danmuEnabled || !m_qmlDanmu) return;

    QQuickWidget* quickWidget = m_qmlDanmu->findChild<QQuickWidget*>();
    if (!quickWidget) return;

    QQuickItem* root = quickWidget->rootObject();
    if (root) {
        QMetaObject::invokeMethod(root, "addDanmu",
                                  Q_ARG(QVariant, text),
                                  Q_ARG(QVariant, nickname));
    } else {
        // Retry when QML is ready
        connect(quickWidget, &QQuickWidget::statusChanged, this,
                [this, text, nickname](QQuickWidget::Status status) {
            if (status == QQuickWidget::Ready) {
                QQuickItem* r = m_qmlDanmu->findChild<QQuickWidget*>()->rootObject();
                if (r) {
                    QMetaObject::invokeMethod(r, "addDanmu",
                                              Q_ARG(QVariant, text),
                                              Q_ARG(QVariant, nickname));
                }
            }
        }, Qt::SingleShotConnection);
    }
}

void LiveSessionDialog::on_connectServerBtn_clicked() {
    m_danmuLog->appendPlainText("[网络] 正在连接服务器...");
    m_bizLogic->connectLiveServer();
}

void LiveSessionDialog::on_disconnectServerBtn_clicked() {
    m_bizLogic->disconnectLiveServer();
}

// ======================== Network status ========================

void LiveSessionDialog::onNetworkConnected() {
    m_networkStatusLabel->setText("● 已连接");
    m_networkStatusLabel->setStyleSheet("color: green; font-size: 12px;");
    m_danmuLog->appendPlainText("[网络] 已连接到服务器");
    m_connectServerBtn->setEnabled(false);
    m_disconnectServerBtn->setEnabled(true);
}

void LiveSessionDialog::onNetworkDisconnected() {
    m_networkStatusLabel->setText("● 未连接");
    m_networkStatusLabel->setStyleSheet("color: gray; font-size: 12px;");
    m_danmuLog->appendPlainText("[网络] 已断开连接");
    m_connectServerBtn->setEnabled(true);
    m_disconnectServerBtn->setEnabled(false);
}

void LiveSessionDialog::onNetworkError(const QString& error) {
    m_networkStatusLabel->setText("● 连接错误");
    m_networkStatusLabel->setStyleSheet("color: red; font-size: 12px;");
    m_danmuLog->appendPlainText("[网络] 连接错误: " + error);
    m_connectServerBtn->setEnabled(true);
    m_disconnectServerBtn->setEnabled(false);
}

void LiveSessionDialog::onDanmuReceived(const QString& nickname,
                                         const QString& content,
                                         const QString& color) {
    Q_UNUSED(color)
    m_danmuLog->appendPlainText(QString("[%1] %2").arg(nickname, content));
    // 同时显示在视频弹幕叠加层
    addDanmuOverlay(content, nickname);
}
