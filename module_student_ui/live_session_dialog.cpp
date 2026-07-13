#include "live_session_dialog.h"
#include "student_biz_logic.h"
#include "module_interact_qml/qml_engine_wrap.h"
#include "module_network/tcp_client.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QCloseEvent>
#include <QTimer>
#include <QDebug>

LiveSessionDialog::LiveSessionDialog(StudentBizLogic* bizLogic,
                                      int courseId,
                                      const QString& courseName,
                                      const UserInfo& user,
                                      QWidget *parent)
    : QDialog(parent)
    , m_bizLogic(bizLogic)
    , m_qmlEngine(nullptr)
    , m_courseId(courseId)
    , m_courseName(courseName)
    , m_user(user)
{
    setWindowTitle(QString("直播 - %1").arg(courseName));
    setMinimumSize(900, 600);
    resize(1000, 700);

    setupUi();
    setupConnections();
    enterLiveRoom();
}

LiveSessionDialog::~LiveSessionDialog() {
    m_bizLogic->disconnectLiveServer();
}

void LiveSessionDialog::closeEvent(QCloseEvent* event) {
    m_bizLogic->disconnectLiveServer();
    QDialog::closeEvent(event);
}

void LiveSessionDialog::setupUi() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // ── Header: course title ──
    QHBoxLayout* headerLayout = new QHBoxLayout();
    QLabel* titleLabel = new QLabel(QString("直播中 - %1").arg(m_courseName), this);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    mainLayout->addLayout(headerLayout);

    // ── Center: QML danmu area (top) + live player (bottom) ──
    QWidget* centerWidget = new QWidget(this);
    QVBoxLayout* centerLayout = new QVBoxLayout(centerWidget);
    centerLayout->setContentsMargins(0, 0, 0, 0);

    // Top: QML danmu area (no whiteboard)
    QWidget* danmuContainer = new QWidget(centerWidget);
    QVBoxLayout* danmuLayout = new QVBoxLayout(danmuContainer);
    danmuLayout->setContentsMargins(0, 0, 0, 0);
    m_qmlEngine = new QmlEngineWrap(danmuContainer);
    m_qmlEngine->loadDanmuArea();
    danmuLayout->addWidget(m_qmlEngine);
    centerLayout->addWidget(danmuContainer, 2);

    // Bottom: live player placeholder
    QWidget* liveContainer = new QWidget(centerWidget);
    QVBoxLayout* liveLayout = new QVBoxLayout(liveContainer);
    m_playerTitleLabel = new QLabel("直播画面", liveContainer);
    m_playerTitleLabel->setAlignment(Qt::AlignCenter);
    m_playerTitleLabel->setStyleSheet(
        "font-size: 14px; color: gray; background-color: #f0f0f0;");
    liveLayout->addWidget(m_playerTitleLabel);
    centerLayout->addWidget(liveContainer, 3);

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

    // 设置用户ID，以便服务端保存弹幕时记录发送者
    client->setUserId(m_user.user_id);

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

    // Pass TcpClient to QML engine for danmu rendering
    m_qmlEngine->setTcpClient(client);

    // Send danmu button
    connect(m_sendDanmuBtn, &QPushButton::clicked,
            this, &LiveSessionDialog::on_sendDanmuBtn_clicked);

    // Connect / Disconnect buttons
    connect(m_connectServerBtn, &QPushButton::clicked,
            this, &LiveSessionDialog::on_connectServerBtn_clicked);
    connect(m_disconnectServerBtn, &QPushButton::clicked,
            this, &LiveSessionDialog::on_disconnectServerBtn_clicked);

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
            m_playerTitleLabel->setText(
                QString("直播中 - 课程 %1").arg(m_courseName));
        } else {
            m_danmuLog->appendPlainText("[网络] 连接服务器失败，请检查服务端是否启动");
        }
    });
}

// ======================== Danmu ========================

void LiveSessionDialog::on_sendDanmuBtn_clicked() {
    QString text = m_danmuInput->text().trimmed();
    if (text.isEmpty())
        return;

    m_bizLogic->sendDanmu(text);

    // Display danmu locally in QML area (even if network is unavailable)
    m_qmlEngine->sendDanmu(text);

    QString displayName = m_user.real_name.isEmpty()
                              ? m_user.username
                              : m_user.real_name;
    m_danmuLog->appendPlainText(QString("[%1] %2").arg(displayName, text));
    m_danmuInput->clear();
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
}
