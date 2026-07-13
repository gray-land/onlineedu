#include "student_mainwindow.h"
#include "ui_student_mainwindow.h"
#include "student_biz_logic.h"
#include "live_session_dialog.h"
#include "module_homework/student_homework_overview_dialog.h"
#include "module_login/profile_dialog.h"
#include "module_course_mgr/course_service.h"
#include "database/dao_course_class.h"
#include "database/dao_live_stream.h"
#include "enroll_dialog.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QPushButton>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDebug>

StudentMainWindow::StudentMainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::StudentMainWindow),
    m_bizLogic(new StudentBizLogic(this))
{
    ui->setupUi(this);

    setupCourseTable();

    ui->courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->courseTable->horizontalHeader()->setStretchLastSection(true);

    // 个人中心按钮
    connect(ui->profileBtn, &QPushButton::clicked, this, &StudentMainWindow::on_profileBtn_clicked);

    // 添加"加入课程"按钮
    QPushButton* enrollBtn = new QPushButton("加入课程", this);
    enrollBtn->setObjectName("enrollBtn");
    enrollBtn->setStyleSheet(
        "QPushButton { background: #4CAF50; color: white; border: none; padding: 5px 12px;"
        "border-radius: 3px; font-size: 12px; } QPushButton:hover { background: #45a049; }");
    connect(enrollBtn, &QPushButton::clicked, this, &StudentMainWindow::on_enrollBtn_clicked);
    ui->toolbarLayout->addWidget(enrollBtn);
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
    QStringList headers = {"课程ID", "课程名称", "教师", "状态", "已加入"};
    ui->courseTable->setColumnCount(5);
    ui->courseTable->setHorizontalHeaderLabels(headers);
    ui->courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->courseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void StudentMainWindow::loadCourses() {
    ui->courseTable->setRowCount(0);

    // 刷新已选课程ID集合
    DaoCourseClass daoClass;
    QList<int> enrolledIds = daoClass.queryEnrolledCourseIds(m_user.user_id);
    m_enrolledIds.clear();
    for (int id : enrolledIds) {
        m_enrolledIds.insert(id);
    }

    // 查询所有正在直播的课程ID
    DaoLiveStream daoLive;
    QSet<int> liveCourseIds = daoLive.queryActiveLiveCourseIds();

    // 批量查询教师姓名映射
    QHash<int, QString> teacherNames;
    {
        QSqlDatabase db = QSqlDatabase::database();
        if (db.isOpen()) {
            QSqlQuery q(db);
            q.finish();
            q.exec("SELECT user_id, real_name FROM t_user WHERE role = 2");
            while (q.next()) {
                teacherNames[q.value(0).toInt()] = q.value(1).toString();
            }
            q.finish();
        }
    }

    QList<CourseInfo> courses = m_bizLogic->fetchMyCourses();

    for (const CourseInfo& course : courses) {
        int row = ui->courseTable->rowCount();
        ui->courseTable->insertRow(row);

        ui->courseTable->setItem(row, 0,
            new QTableWidgetItem(QString::number(course.course_id)));
        ui->courseTable->setItem(row, 1,
            new QTableWidgetItem(course.course_name));
        ui->courseTable->setItem(row, 2,
            new QTableWidgetItem(teacherNames.value(course.teacher_id,
                QString::number(course.teacher_id))));

        // 状态列: 优先显示直播状态
        QString statusText;
        bool isLive = liveCourseIds.contains(course.course_id);
        if (isLive) {
            statusText = QStringLiteral("直播中");
        } else {
            switch (course.status) {
            case 0: statusText = QStringLiteral("待审核"); break;
            case 1: statusText = QStringLiteral("已上架"); break;
            case 2: statusText = QStringLiteral("已驳回"); break;
            default: statusText = QStringLiteral("未知"); break;
            }
        }
        QTableWidgetItem* statusItem = new QTableWidgetItem(statusText);
        if (isLive) {
            statusItem->setForeground(QBrush(QColor("#F44336")));  // 红色醒目
            QFont f = statusItem->font();
            f.setBold(true);
            statusItem->setFont(f);
        }
        ui->courseTable->setItem(row, 3, statusItem);

        // 是否已加入列
        bool enrolled = m_enrolledIds.contains(course.course_id);
        QTableWidgetItem* joinItem = new QTableWidgetItem(enrolled ? "已加入" : "未加入");
        if (enrolled) {
            joinItem->setForeground(QBrush(QColor("#4CAF50")));
            joinItem->setIcon(QIcon());  // keep for now
        } else {
            joinItem->setForeground(QBrush(QColor("#999")));
        }
        ui->courseTable->setItem(row, 4, joinItem);
    }
    ui->courseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void StudentMainWindow::on_logoutBtn_clicked() {
    if (QMessageBox::question(this, "退出登录",
        "确定要退出当前账号吗？") == QMessageBox::Yes) {
        m_bizLogic->disconnectLiveServer();
        emit logoutRequested();
        close();
    }
}

void StudentMainWindow::on_enterLiveBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要进入的课程");
        return;
    }

    int courseId = ui->courseTable->item(row, 0)->text().toInt();
    QString courseName = ui->courseTable->item(row, 1)->text();

    // 检查是否已加入课程
    if (!m_enrolledIds.contains(courseId)) {
        QMessageBox::warning(this, "未加入课程",
            QString("请先通过邀请码加入课程「%1」，才能进入直播。").arg(courseName));
        return;
    }

    // 检查课程直播是否已开启
    CourseService courseService;
    LiveStreamInfo currentLive = courseService.getCurrentLive(courseId);
    if (currentLive.live_id <= 0) {
        QMessageBox::information(this, "课程未开始",
            QString("课程「%1」的直播尚未开启，请等待教师开播后进入。").arg(courseName));
        return;
    }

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

void StudentMainWindow::on_homeworkManageBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择课程");
        return;
    }
    int courseId = ui->courseTable->item(row, 0)->text().toInt();
    if (!m_enrolledIds.contains(courseId)) {
        QMessageBox::warning(this, "未加入课程", "请先通过邀请码加入该课程。");
        return;
    }
    StudentHomeworkOverviewDialog dialog(this);
    dialog.setStudentId(m_user.user_id);
    dialog.exec();
}

void StudentMainWindow::on_profileBtn_clicked() {
    ProfileDialog dialog(this);
    dialog.setUserInfo(m_user);
    dialog.exec();
}

void StudentMainWindow::on_enrollBtn_clicked() {
    EnrollDialog dialog(m_user.user_id, this);
    if (dialog.exec() == QDialog::Accepted) {
        loadCourses();
    }
}
