#include "interact_dialog.h"
#include "ui_interact_dialog.h"
#include "tcp_client.h"
#include <QMessageBox>
#include <QDebug>

InteractDialog::InteractDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::InteractDialog),
    m_qmlEngine(nullptr),
    m_tcpClient(nullptr) {
    ui->setupUi(this);

    m_qmlEngine = new QmlEngineWrap(this);
    ui->qmlContainer->layout()->addWidget(m_qmlEngine);

    m_tcpClient = new TcpClient(this);
    m_qmlEngine->setTcpClient(m_tcpClient);

    connect(m_qmlEngine, &QmlEngineWrap::danmuReceived,
            this, &InteractDialog::on_danmuReceived);

    connect(m_tcpClient, &TcpClient::connected, this, [this]() {
        ui->danmuLog->appendPlainText("[网络] 已连接到服务器");
        ui->connectBtn->setEnabled(false);
        ui->disconnectBtn->setEnabled(true);
        m_tcpClient->joinRoom("room1", "user");
    });
    connect(m_tcpClient, &TcpClient::disconnected, this, [this]() {
        ui->danmuLog->appendPlainText("[网络] 已断开连接");
        ui->connectBtn->setEnabled(true);
        ui->disconnectBtn->setEnabled(false);
    });
    connect(m_tcpClient, &TcpClient::connectionError, this, [this](const QString& error) {
        ui->danmuLog->appendPlainText("[网络] 连接失败: " + error);
        ui->connectBtn->setEnabled(true);
        ui->disconnectBtn->setEnabled(false);
    });

    ui->danmuLog->appendPlainText("[网络] 当前为本地模式，点击连接服务器开启网络功能");

    m_qmlEngine->loadWhiteboardWithDanmu();
}

InteractDialog::~InteractDialog() {
    if (m_tcpClient) {
        m_tcpClient->disconnectFromServer();
    }
    delete m_qmlEngine;
    delete ui;
}

void InteractDialog::on_sendDanmuBtn_clicked() {
    QString text = ui->danmuInput->text().trimmed();
    if (text.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入弹幕内容");
        return;
    }
    m_qmlEngine->sendDanmu(text);
    ui->danmuInput->clear();
}

void InteractDialog::on_danmuReceived(const QString& text) {
    ui->danmuLog->appendPlainText(text);
}

void InteractDialog::on_connectBtn_clicked() {
    ui->connectBtn->setEnabled(false);
    ui->danmuLog->appendPlainText("[网络] 正在连接服务器...");
    m_tcpClient->connectToServer();
}

void InteractDialog::on_disconnectBtn_clicked() {
    m_tcpClient->disconnectFromServer();
}