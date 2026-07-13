#include "student_mainwindow.h"
#include "ui_student_mainwindow.h"
#include "student_biz_logic.h"
#include "live_session_dialog.h"
#include "homework_submit_dialog.h"
#include "homework_view_dialog.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QDebug>

StudentMainWindow::StudentMainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::StudentMainWindow),
    m_bizLogic(new StudentBizLogic(this))
{
    ui->setupUi(this);

    setupCourseTable();

    // 弹幕输入框回车发送
    ui->courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->courseTable->horizontalHeader()->setStretchLastSection(true);
}

StudentMainWindow::~StudentMainWindow() {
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
}

// ======================== 课程列表 ========================

void StudentMainWindow::loadCourses() {
    ui->courseTable->setRowCount(0);
    QList<CourseInfo> courses = m_bizLogic->fetchMyCourses();

    for (const CourseInfo& course : courses) {
        int row = ui->courseTable->rowCount();
        ui->courseTable->insertRow(row);

        ui->courseTable->setItem(row, 0,
            new QTableWidgetItem(QString::number(course.course_id)));
        ui->courseTable->setItem(row, 1,
            new QTableWidgetItem(course.course_name));
        ui->courseTable->setItem(row, 2,
            new QTableWidgetItem(QString::number(course.teacher_id)));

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

// ======================== ① 退出登录 ========================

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
    QString courseName = ui->courseTable->item(row, 1)->text();

    LiveSessionDialog* dialog = new LiveSessionDialog(
        m_bizLogic, courseId, courseName, m_user, this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->show();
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
