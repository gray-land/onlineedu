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
    m_bizLogic->leaveCurrentRoom();
}

void LiveSessionDialog::closeEvent(QCloseEvent* event) {
    m_bizLogic->leaveCurrentRoom();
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

    // ── Center: QML whiteboard (left) + live player (right) ──
    QWidget* centerWidget = new QWidget(this);
    QHBoxLayout* centerLayout = new QHBoxLayout(centerWidget);
    centerLayout->setContentsMargins(0, 0, 0, 0);

    // Left: QML whiteboard + danmu area
    QWidget* qmlContainer = new QWidget(centerWidget);
    QVBoxLayout* qmlLayout = new QVBoxLayout(qmlContainer);
    qmlLayout->setContentsMargins(0, 0, 0, 0);
    m_qmlEngine = new QmlEngineWrap(qmlContainer);
    m_qmlEngine->loadWhiteboardWithDanmu();
    qmlLayout->addWidget(m_qmlEngine);
    centerLayout->addWidget(qmlContainer, 3);

    // Right: live player
    QWidget* liveContainer = new QWidget(centerWidget);
    QVBoxLayout* liveLayout = new QVBoxLayout(liveContainer);
    liveLayout->setContentsMargins(0, 0, 0, 0);
    
    m_playerTitleLabel = new QLabel(QString("直播中 - %1").arg(m_courseName), liveContainer);
    m_playerTitleLabel->setAlignment(Qt::AlignCenter);
    m_playerTitleLabel->setStyleSheet(
        "font-size: 14px; color: white; background-color: #333333; padding: 5px;");
    
    m_videoFrameLabel = new QLabel(liveContainer);
    m_videoFrameLabel->setAlignment(Qt::AlignCenter);
    m_videoFrameLabel->setStyleSheet("background-color: black;");
    m_videoFrameLabel->setScaledContents(true);
    
    liveLayout->addWidget(m_playerTitleLabel);
    liveLayout->addWidget(m_videoFrameLabel, 1);
    centerLayout->addWidget(liveContainer, 2);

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
    
    // Stream frame from server
    connect(client, &TcpClient::streamFrameReceived,
            this, &LiveSessionDialog::onStreamFrameReceived);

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

    // Enter key in danmu input
    connect(m_danmuInput, &QLineEdit::returnPressed,
            this, &LiveSessionDialog::on_sendDanmuBtn_clicked);
}

void LiveSessionDialog::enterLiveRoom() {
    m_danmuLog->appendPlainText("[网络] 正在连接服务器...");
    m_bizLogic->connectLiveServer();

    QTimer::singleShot(1000, this, [this]() {
        if (m_bizLogic->isLiveConnected()) {
            QString nickname = m_user.real_name.isEmpty() ? m_user.username : m_user.real_name;
            m_bizLogic->enterLiveStream(m_courseId, nickname);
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

void LiveSessionDialog::onStreamFrameReceived(const QByteArray& frameData) {
    if (m_videoFrameLabel) {
        QImage image;
        image.loadFromData(frameData, "JPEG");
        if (!image.isNull()) {
            m_videoFrameLabel->setPixmap(QPixmap::fromImage(image));
        }
    }
}

void LiveSessionDialog::onDanmuReceived(const QString& nickname,
                                         const QString& content,
                                         const QString& color) {
    Q_UNUSED(color)
    m_danmuLog->appendPlainText(QString("[%1] %2").arg(nickname, content));
}
