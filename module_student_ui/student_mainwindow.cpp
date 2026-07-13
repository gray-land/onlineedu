#include "student_mainwindow.h"
#include "ui_student_mainwindow.h"
#include "student_biz_logic.h"
#include "tcp_client.h"
#include "qml_engine_wrap.h"
#include "homework_submit_dialog.h"
#include "homework_view_dialog.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QDebug>

StudentMainWindow::StudentMainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::StudentMainWindow),
    m_bizLogic(new StudentBizLogic(this)),
    m_qmlEngine(nullptr)
{
    ui->setupUi(this);

    // 设置中心区域布局比例（白板:直播 = 3:2）
    ui->centerLayout->setStretch(0, 3);
    ui->centerLayout->setStretch(1, 2);

    // ④ 初始化 QML 引擎并嵌入白板+弹幕
    m_qmlEngine = new QmlEngineWrap(this);
    ui->qmlContainerLayout->addWidget(m_qmlEngine);
    m_qmlEngine->loadWhiteboardWithDanmu();

    // 绑定网络客户端到 QML（用于弹幕收发）
    TcpClient* client = m_bizLogic->tcpClient();
    m_qmlEngine->setTcpClient(client);

    // 设置课程表格
    setupCourseTable();

    // 信号连接
    setupConnections();

    // 弹幕输入框回车发送
    connect(ui->danmuInput, &QLineEdit::returnPressed,
            this, &StudentMainWindow::on_sendDanmuBtn_clicked);
}

StudentMainWindow::~StudentMainWindow() {
    m_bizLogic->disconnectLiveServer();
    delete ui;
}

void StudentMainWindow::setUserInfo(const UserInfo& user) {
    m_user = user;
    ui->welcomeLabel->setText(QString("欢迎, %1 (学生)").arg(user.real_name));
    loadCourses();
}

void StudentMainWindow::setupCourseTable() {
    QStringList headers = {"课程ID", "课程名称", "教师", "状态"};
    ui->courseTable->setHorizontalHeaderLabels(headers);
    ui->courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->courseTable->horizontalHeader()->setStretchLastSection(true);
}

void StudentMainWindow::setupConnections() {
    TcpClient* client = m_bizLogic->tcpClient();

    // TCP 网络信号
    connect(client, &TcpClient::connected,
            this, &StudentMainWindow::onNetworkConnected);
    connect(client, &TcpClient::disconnected,
            this, &StudentMainWindow::onNetworkDisconnected);
    connect(client, &TcpClient::connectionError,
            this, &StudentMainWindow::onNetworkError);

    // 弹幕接收（来自服务端）
    connect(client, &TcpClient::danmakuReceived,
            this, &StudentMainWindow::onDanmuReceived);

    // 业务逻辑信号
    connect(m_bizLogic, &StudentBizLogic::liveConnected, this, [this]() {
        ui->danmuLog->appendPlainText("[系统] 直播间已就绪");
        ui->connectServerBtn->setEnabled(false);
        ui->disconnectServerBtn->setEnabled(true);
    });
    connect(m_bizLogic, &StudentBizLogic::liveDisconnected, this, [this]() {
        ui->danmuLog->appendPlainText("[系统] 已离开直播间");
        ui->connectServerBtn->setEnabled(true);
        ui->disconnectServerBtn->setEnabled(false);
    });
    connect(m_bizLogic, &StudentBizLogic::liveError, this, [this](const QString& msg) {
        ui->danmuLog->appendPlainText("[错误] " + msg);
    });
}

// ======================== 课程列表 ========================

void StudentMainWindow::loadCourses() {
    ui->courseTable->setRowCount(0);
    QList<CourseInfo> courses = m_bizLogic->fetchMyCourses();

    for (const CourseInfo& course : courses) {
        int row = ui->courseTable->rowCount();
        ui->courseTable->insertRow(row);

        ui->courseTable->setItem(row, 0, new QTableWidgetItem(QString::number(course.course_id)));
        ui->courseTable->setItem(row, 1, new QTableWidgetItem(course.course_name));
        ui->courseTable->setItem(row, 2, new QTableWidgetItem(QString::number(course.teacher_id)));

        QString statusText;
        switch (course.status) {
        case 0: statusText = "待审核"; break;
        case 1: statusText = "已上架"; break;
        case 2: statusText = "已驳回"; break;
        default: statusText = "未知"; break;
        }
        ui->courseTable->setItem(row, 3, new QTableWidgetItem(statusText));
    }
}

// ======================== ① 顶部状态栏 ========================

void StudentMainWindow::on_logoutBtn_clicked() {
    if (QMessageBox::question(this, "退出登录",
        "确定要退出当前账号吗？") == QMessageBox::Yes) {
        m_bizLogic->disconnectLiveServer();
        emit logoutRequested();
        close();
    }
}

// ======================== ② 课程操作 ========================

void StudentMainWindow::on_enterLiveBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要进入的课程");
        return;
    }
    int courseId = ui->courseTable->item(row, 0)->text().toInt();

    // 未连接时自动连接
    if (!m_bizLogic->isLiveConnected()) {
        ui->danmuLog->appendPlainText("[网络] 正在连接服务器...");
        m_bizLogic->connectLiveServer();
        // 连接后延迟进入直播间（等待连接建立）
        QTimer::singleShot(1000, this, [this, courseId]() {
            if (m_bizLogic->isLiveConnected()) {
                m_bizLogic->enterLiveStream(courseId);
                ui->danmuLog->appendPlainText(
                    QString("[系统] 已进入课程 %1 的直播间").arg(courseId));
                ui->playerTitleLabel->setText(
                    QString("直播中 - 课程 %1").arg(courseId));
            } else {
                ui->danmuLog->appendPlainText("[网络] 连接服务器失败，请检查服务端是否启动");
            }
        });
        return;
    }

    m_bizLogic->enterLiveStream(courseId);
    ui->danmuLog->appendPlainText(
        QString("[系统] 已进入课程 %1 的直播间").arg(courseId));
    ui->playerTitleLabel->setText(
        QString("直播中 - 课程 %1").arg(courseId));
}

void StudentMainWindow::on_watchReplayBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要回看的课程");
        return;
    }
    int courseId = ui->courseTable->item(row, 0)->text().toInt();
    m_bizLogic->watchReplay(courseId);
    QMessageBox::information(this, "提示", "录播回看功能正在开发中，敬请期待");
}

void StudentMainWindow::on_refreshCourseBtn_clicked() {
    loadCourses();
}

// ======================== ③ 作业入口 ========================

void StudentMainWindow::on_submitHomeworkBtn_clicked() {
    HomeworkSubmitDialog dialog(this);
    dialog.setStudentId(m_user.user_id);
    dialog.exec();
}

void StudentMainWindow::on_viewHomeworkBtn_clicked() {
    HomeworkViewDialog dialog(this);
    dialog.setStudentId(m_user.user_id);
    dialog.exec();
}

// ======================== ⑤ 弹幕 ========================

void StudentMainWindow::on_sendDanmuBtn_clicked() {
    QString text = ui->danmuInput->text().trimmed();
    if (text.isEmpty()) {
        return;
    }
    m_bizLogic->sendDanmu(text);

    if (m_bizLogic->isLiveConnected()) {
        QString displayName = m_user.real_name.isEmpty() ? m_user.username : m_user.real_name;
        ui->danmuLog->appendPlainText(QString("[%1] %2").arg(displayName, text));
    } else {
        ui->danmuLog->appendPlainText(QString("[我] %1").arg(text));
    }
    ui->danmuInput->clear();
}

// ======================== 网络连接控制 ========================

void StudentMainWindow::on_connectServerBtn_clicked() {
    ui->danmuLog->appendPlainText("[网络] 正在连接服务器...");
    m_bizLogic->connectLiveServer();
}

void StudentMainWindow::on_disconnectServerBtn_clicked() {
    m_bizLogic->disconnectLiveServer();
}

// ======================== 网络状态 ========================

void StudentMainWindow::onNetworkConnected() {
    ui->networkStatusLabel->setText("● 已连接");
    ui->networkStatusLabel->setStyleSheet("color: green; font-size: 12px;");
    ui->danmuLog->appendPlainText("[网络] 已连接到服务器");
    ui->connectServerBtn->setEnabled(false);
    ui->disconnectServerBtn->setEnabled(true);
}

void StudentMainWindow::onNetworkDisconnected() {
    ui->networkStatusLabel->setText("● 未连接");
    ui->networkStatusLabel->setStyleSheet("color: gray; font-size: 12px;");
    ui->danmuLog->appendPlainText("[网络] 已断开连接");
    ui->connectServerBtn->setEnabled(true);
    ui->disconnectServerBtn->setEnabled(false);
}

void StudentMainWindow::onNetworkError(const QString& error) {
    ui->networkStatusLabel->setText("● 连接错误");
    ui->networkStatusLabel->setStyleSheet("color: red; font-size: 12px;");
    ui->danmuLog->appendPlainText("[网络] 连接错误: " + error);
    ui->connectServerBtn->setEnabled(true);
    ui->disconnectServerBtn->setEnabled(false);
}

void StudentMainWindow::onDanmuReceived(const QString& nickname, const QString& content, const QString& color) {
    Q_UNUSED(color)
    ui->danmuLog->appendPlainText(QString("[%1] %2").arg(nickname, content));
}
#include "student_mainwindow.h"
#include "ui_student_mainwindow.h"
#include "student_biz_logic.h"
#include "tcp_client.h"
#include "qml_engine_wrap.h"
#include "homework_submit_dialog.h"

