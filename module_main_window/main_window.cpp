#include "main_window.h"
#include "ui_main_window.h"
#include "course_service.h"
#include "course_create_dialog.h"
#include "dao_course.h"
#include "dao_homework.h"
#include "db_manager.h"
#include "homework_submit_dialog.h"
#include "homework_correct_dialog.h"
#include "homework_view_dialog.h"
#include "homework_manage_dialog.h"
#include "student_homework_overview_dialog.h"
#include "tcp_server.h"
#include "live_stream_dialog.h"
#include "teacher_manage_dialog.h"
#include "profile_dialog.h"
#include "class_manage_dialog.h"
#include "../module_admin/admin_dialog.h"

#include "dao_live_stream.h"
#include "replay_dialog.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QPushButton>
#include <QFileDialog>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_tcpServer(nullptr),
    m_notificationTimer(nullptr) {
    ui->setupUi(this);
    setupTable();

    m_tcpServer = new TcpServer(this);
    if (m_tcpServer->start()) {
        qDebug() << "[MainWindow] TCP server started successfully";
    } else {
        qDebug() << "[MainWindow] TCP server failed to start";
    }

    m_notificationTimer = new QTimer(this);
    connect(m_notificationTimer, &QTimer::timeout, this, &MainWindow::checkNewCorrections);

    // 管理员专属：添加"教师管理"按钮
    QPushButton *manageTeacherBtn = new QPushButton("教师管理", this);
    manageTeacherBtn->setObjectName("manageTeacherBtn");
    connect(manageTeacherBtn, &QPushButton::clicked,
            this, &MainWindow::on_manageTeacherBtn_clicked);
    ui->adminBtnLayout->addWidget(manageTeacherBtn);

    // 管理员专属：管理控制台按钮
    QPushButton *adminConsoleBtn = new QPushButton("管理控制台", this);
    adminConsoleBtn->setObjectName("adminConsoleBtn");
    connect(adminConsoleBtn, &QPushButton::clicked,
            this, &MainWindow::on_adminConsoleBtn_clicked);
    ui->adminBtnLayout->addWidget(adminConsoleBtn);

    // 个人中心按钮（所有角色可见）
    QPushButton *profileBtn = new QPushButton("个人中心", this);
    profileBtn->setObjectName("profileBtn");
    connect(profileBtn, &QPushButton::clicked,
            this, &MainWindow::on_profileBtn_clicked);
    ui->horizontalLayout->addWidget(profileBtn);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setUserInfo(const UserInfo& user) {
    m_user = user;
    QString roleText;
    if (user.role == UserRole::Teacher) {
        roleText = "教师";
    } else if (user.role == UserRole::Admin) {
        roleText = "管理员";
    } else {
        roleText = "学生";
    }
    ui->welcomeLabel->setText(QString("欢迎, %1 (%2)").arg(user.real_name).arg(roleText));
    updateButtonsVisibility();
    loadCourses();

    if (m_user.role == UserRole::Student) {
        m_lastCheckTime = QDateTime::currentDateTime();
        m_notificationTimer->start(60000);
        checkNewCorrections();
    } else {
        m_notificationTimer->stop();
    }
}

void MainWindow::setupTable() {
    QStringList headers = {"课程ID", "课程名称", "教师ID", "描述", "价格", "课时", "状态", "操作"};
    ui->courseTable->setHorizontalHeaderLabels(headers);
    ui->courseTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->courseTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->courseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->courseTable->verticalHeader()->setDefaultSectionSize(30);
    ui->courseTable->verticalHeader()->setVisible(false);
}

void MainWindow::updateButtonsVisibility() {
    bool isTeacher = (m_user.role == UserRole::Teacher);
    bool isAdmin = (m_user.role == UserRole::Admin);
    bool isStudent = (m_user.role == UserRole::Student);

    ui->teacherLabel->setVisible(isTeacher);
    ui->createBtn->setVisible(isTeacher);
    ui->editBtn->setVisible(isTeacher);
    ui->deleteBtn->setVisible(isTeacher);
    ui->correctHomeworkBtn->setVisible(isTeacher);
    ui->manageHomeworkBtn->setVisible(isTeacher);

    ui->adminLabel->setVisible(isAdmin);
    ui->approveBtn->setVisible(isAdmin);
    ui->rejectBtn->setVisible(isAdmin);
    QPushButton *manageTeacherBtn = findChild<QPushButton*>("manageTeacherBtn");
    if (manageTeacherBtn) manageTeacherBtn->setVisible(isAdmin);
    QPushButton *adminConsoleBtn = findChild<QPushButton*>("adminConsoleBtn");
    if (adminConsoleBtn) adminConsoleBtn->setVisible(isAdmin);

    ui->studentLabel->setVisible(isStudent);
    ui->viewHomeworkBtn->setVisible(isStudent);

    ui->liveClassBtn->setVisible(isTeacher);

    ui->logoutBtn->setVisible(isStudent);
}

void MainWindow::loadCourses() {
    ui->courseTable->setRowCount(0);
    CourseService service;
    QList<CourseInfo> courses;

    // 查询所有正在直播的课程ID (用于显示弹幕开关)
    DaoLiveStream daoLive;
    m_activeLiveCourseIds = daoLive.queryActiveLiveCourseIds();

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

    if (m_user.role == UserRole::Teacher) {
        courses = service.getTeacherCourseList(m_user.user_id);
    } else if (m_user.role == UserRole::Student) {
        courses = service.getStuCourseList();
    } else if (m_user.role == UserRole::Admin) {
        DaoCourse dao;
        courses = dao.queryCourseList();
    }

    for (const CourseInfo& course : courses) {
        int row = ui->courseTable->rowCount();
        ui->courseTable->insertRow(row);

        ui->courseTable->setItem(row, 0, new QTableWidgetItem(QString::number(course.course_id)));
        ui->courseTable->setItem(row, 1, new QTableWidgetItem(course.course_name));
        ui->courseTable->setItem(row, 2, new QTableWidgetItem(
            teacherNames.value(course.teacher_id,
                QString::number(course.teacher_id))));
        ui->courseTable->setItem(row, 3, new QTableWidgetItem(course.course_desc));
        ui->courseTable->setItem(row, 4, new QTableWidgetItem(QString::number(course.price, 'f', 2)));
        ui->courseTable->setItem(row, 5, new QTableWidgetItem(QString::number(course.total_hour)));

        bool isLive = m_activeLiveCourseIds.contains(course.course_id);
        QString statusText;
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
            statusItem->setForeground(QBrush(QColor("#F44336")));
            QFont f = statusItem->font();
            f.setBold(true);
            statusItem->setFont(f);
        }
        ui->courseTable->setItem(row, 6, statusItem);

        QPushButton *playbackBtn = new QPushButton("回放录播", ui->courseTable);
        playbackBtn->setProperty("courseId", course.course_id);
        playbackBtn->setFixedSize(60, 22);
        playbackBtn->setFont(QFont("Microsoft YaHei", 10));
        connect(playbackBtn, &QPushButton::clicked,
                this, &MainWindow::onPlaybackClicked);
        ui->courseTable->setCellWidget(row, 7, playbackBtn);

        // 教师专属列
        if (m_user.role == UserRole::Teacher) {
            // 列8: 管理班级
            if (ui->courseTable->columnCount() <= 8) {
                ui->courseTable->setColumnCount(9);
                ui->courseTable->setHorizontalHeaderItem(8, new QTableWidgetItem("班级"));
            }
            QPushButton *classBtn = new QPushButton("管理班级", ui->courseTable);
            classBtn->setProperty("courseId", course.course_id);
            classBtn->setFixedSize(60, 22);
            classBtn->setFont(QFont("Microsoft YaHei", 10));
            connect(classBtn, &QPushButton::clicked,
                    this, &MainWindow::onClassManageClicked);
            ui->courseTable->setCellWidget(row, 8, classBtn);

            // 列9: 弹幕开关 (仅当课程正在直播时显示)
            if (isLive) {
                if (ui->courseTable->columnCount() <= 9) {
                    ui->courseTable->setColumnCount(10);
                    ui->courseTable->setHorizontalHeaderItem(9, new QTableWidgetItem("弹幕"));
                }
                bool danmakuOn = daoLive.isDanmakuEnabled(course.course_id);
                QPushButton *danmuBtn = new QPushButton(
                    danmakuOn ? "弹幕开" : "弹幕关", ui->courseTable);
                danmuBtn->setProperty("courseId", course.course_id);
                danmuBtn->setFixedSize(50, 22);
                danmuBtn->setStyleSheet(danmakuOn
                    ? "QPushButton { background: #68A889; color: white; border: none;"
                      "padding: 2px 4px; border-radius: 3px; font-size: 10px; }"
                      "QPushButton:hover { background: #78B899; }"
                    : "QPushButton { background: #E6A23C; color: white; border: none;"
                      "padding: 2px 4px; border-radius: 3px; font-size: 10px; }"
                      "QPushButton:hover { background: #F0B04C; }");
                connect(danmuBtn, &QPushButton::clicked,
                        this, &MainWindow::onToggleDanmakuClicked);
                ui->courseTable->setCellWidget(row, 9, danmuBtn);
            }
        }
    }
    ui->courseTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::on_createBtn_clicked() {
    CourseCreateDialog dialog(this);
    dialog.setTeacherId(m_user.user_id);
    if (dialog.exec() == QDialog::Accepted) {
        loadCourses();
    }
}

void MainWindow::on_editBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要修改的课程");
        return;
    }

    QTableWidgetItem *idItem = ui->courseTable->item(row, 0);
    if (!idItem) {
        QMessageBox::warning(this, "提示", "无法获取课程ID");
        return;
    }

    int courseId = idItem->text().toInt();
    CourseService service;
    CourseInfo course = service.getCourseById(courseId);

    if (course.course_id == 0) {
        QMessageBox::warning(this, "提示", "课程不存在");
        return;
    }

    CourseCreateDialog dialog(this);
    dialog.setTeacherId(m_user.user_id);
    if (dialog.exec() == QDialog::Accepted) {
        loadCourses();
    }
}

void MainWindow::on_deleteBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的课程");
        return;
    }

    QTableWidgetItem *idItem = ui->courseTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->courseTable->item(row, 1);
    if (!idItem || !nameItem) {
        QMessageBox::warning(this, "提示", "无法获取课程信息");
        return;
    }

    int courseId = idItem->text().toInt();
    QString courseName = nameItem->text();

    if (QMessageBox::question(this, "确认删除",
        QString("确定要删除课程「%1」吗？").arg(courseName)) == QMessageBox::Yes) {
        CourseService service;
        if (service.deleteCourse(courseId)) {
            QMessageBox::information(this, "成功", "课程删除成功");
            loadCourses();
        } else {
            QMessageBox::warning(this, "失败", "课程删除失败");
        }
    }
}

void MainWindow::on_approveBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要审核的课程");
        return;
    }

    QTableWidgetItem *idItem = ui->courseTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->courseTable->item(row, 1);
    if (!idItem || !nameItem) {
        QMessageBox::warning(this, "提示", "无法获取课程信息");
        return;
    }

    int courseId = idItem->text().toInt();
    QString courseName = nameItem->text();

    if (QMessageBox::question(this, "确认审核",
        QString("确定要审核通过课程「%1」吗？").arg(courseName)) == QMessageBox::Yes) {
        CourseService service;
        if (service.approveCourse(courseId)) {
            QMessageBox::information(this, "成功", "课程审核通过");
            loadCourses();
        } else {
            QMessageBox::warning(this, "失败", "审核失败");
        }
    }
}

void MainWindow::on_rejectBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要驳回的课程");
        return;
    }

    QTableWidgetItem *idItem = ui->courseTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->courseTable->item(row, 1);
    if (!idItem || !nameItem) {
        QMessageBox::warning(this, "提示", "无法获取课程信息");
        return;
    }

    int courseId = idItem->text().toInt();
    QString courseName = nameItem->text();

    if (QMessageBox::question(this, "确认驳回",
        QString("确定要驳回课程「%1」吗？").arg(courseName)) == QMessageBox::Yes) {
        CourseService service;
        if (service.rejectCourse(courseId)) {
            QMessageBox::information(this, "成功", "课程已驳回");
            loadCourses();
        } else {
            QMessageBox::warning(this, "失败", "驳回失败");
        }
    }
}

void MainWindow::on_refreshBtn_clicked() {
    loadCourses();
}

void MainWindow::on_correctHomeworkBtn_clicked() {
    HomeworkCorrectDialog dialog(this);
    dialog.setTeacherId(m_user.user_id);
    dialog.exec();
}

void MainWindow::on_manageHomeworkBtn_clicked() {
    HomeworkManageDialog dialog(this);
    dialog.setTeacherId(m_user.user_id);
    dialog.exec();
}

void MainWindow::on_viewHomeworkBtn_clicked() {
    StudentHomeworkOverviewDialog dialog(this);
    dialog.setStudentId(m_user.user_id);
    dialog.exec();
}

void MainWindow::on_liveClassBtn_clicked() {
    if (m_user.role != UserRole::Teacher) {
        QMessageBox::warning(this, "无权限", "只有教师可以开启直播课堂");
        return;
    }
    openLiveStreamDialog(LiveStreamDialog::TeacherLiveMode, QString(), m_user.user_id);
}

void MainWindow::on_watchLiveBtn_clicked() {
    QString streamUrl = "http://example.com/live/stream.m3u8";
    openLiveStreamDialog(LiveStreamDialog::StudentWatchMode, streamUrl);
}

void MainWindow::onPlaybackClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) {
        return;
    }

    int courseId = btn->property("courseId").toInt();

    CourseService service;
    QList<RecordFileInfo> records = service.getCourseRecords(courseId);

    if (records.isEmpty()) {
        QMessageBox::information(this, "提示", "该课程暂无录播文件");
        return;
    }

    QStringList fileNames;
    QStringList filePaths;
    for (const RecordFileInfo &record : records) {
        QFileInfo fileInfo(record.file_path);
        QString displayName = QString("%1 (%2)").arg(fileInfo.fileName()).arg(record.create_time);
        fileNames.append(displayName);
        filePaths.append(record.file_path);
    }

    bool ok;
    QString selected = QInputDialog::getItem(this, "选择录播文件",
        QString("课程录播列表"), fileNames, 0, false, &ok);

    if (!ok || selected.isEmpty()) {
        return;
    }

    int index = fileNames.indexOf(selected);
    if (index >= 0 && index < records.size()) {
        CourseInfo course = service.getCourseById(courseId);
        ReplayDialog dialog(courseId, course.course_name, records[index], m_user, this);
        dialog.exec();
    }
}

void MainWindow::onClassManageClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int courseId = btn->property("courseId").toInt();

    // 从表格获取课程名
    QString courseName;
    for (int r = 0; r < ui->courseTable->rowCount(); r++) {
        if (ui->courseTable->item(r, 0) &&
            ui->courseTable->item(r, 0)->text().toInt() == courseId) {
            courseName = ui->courseTable->item(r, 1)->text();
            break;
        }
    }

    ClassManageDialog dialog(courseId, courseName, m_user.user_id, this);
    dialog.exec();
    loadCourses();
}

void MainWindow::onToggleDanmakuClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int courseId = btn->property("courseId").toInt();
    DaoLiveStream daoLive;

    bool currentState = daoLive.isDanmakuEnabled(courseId);
    bool newState = !currentState;

    if (daoLive.setDanmakuEnabled(courseId, newState)) {
        btn->setText(newState ? "弹幕开" : "弹幕关");
        btn->setStyleSheet(newState
            ? "QPushButton { background: #68A889; color: white; border: none;"
              "padding: 2px 4px; border-radius: 3px; font-size: 10px; }"
              "QPushButton:hover { background: #78B899; }"
            : "QPushButton { background: #E6A23C; color: white; border: none;"
              "padding: 2px 4px; border-radius: 3px; font-size: 10px; }"
              "QPushButton:hover { background: #F0B04C; }");
    } else {
        QMessageBox::warning(this, "切换失败", "弹幕开关切换失败，请确保课程正在直播");
    }
}

void MainWindow::openLiveStreamDialog(LiveStreamDialog::StreamMode mode,
                                      const QString &source, int teacherId) {
    LiveStreamDialog dialog(m_user.role, mode, teacherId, source, this);
    dialog.exec();
    loadCourses();  // 直播结束后刷新课程表（显示直播状态/弹幕开关等）
}

void MainWindow::checkNewCorrections() {
    if (m_user.role != UserRole::Student) {
        return;
    }

    int pendingCount = 0;
    QString pendingSql = QString("SELECT COUNT(*) FROM t_homework h "
                                 "JOIN t_course c ON h.course_id = c.course_id "
                                 "JOIN t_student_course sc ON c.course_id = sc.course_id AND sc.stu_id = %1 "
                                 "LEFT JOIN t_homework_submit s ON h.hw_id = s.homework_id AND s.stu_id = %1 "
                                 "WHERE h.is_cancel = 0 AND s.submit_id IS NULL")
                            .arg(m_user.user_id);
    QSqlQuery pendingQuery = DbManager::execSQLWithResult(pendingSql);
    if (pendingQuery.next()) {
        pendingCount = pendingQuery.value(0).toInt();
    }
    pendingQuery.finish();

    int correctedCount = 0;
    QString correctedSql = QString("SELECT COUNT(*) FROM t_homework_submit s "
                                   "WHERE s.stu_id = %1 AND s.status = 2 "
                                   "AND s.correct_time > '%2'")
                              .arg(m_user.user_id)
                              .arg(m_lastCheckTime.toString("yyyy-MM-dd HH:mm:ss"));
    QSqlQuery correctedQuery = DbManager::execSQLWithResult(correctedSql);
    if (correctedQuery.next()) {
        correctedCount = correctedQuery.value(0).toInt();
    }
    correctedQuery.finish();

    showNotificationBadge(pendingCount > 0 || correctedCount > 0);
    if (correctedCount > 0) {
        m_lastCheckTime = QDateTime::currentDateTime();
    }
}

void MainWindow::on_manageTeacherBtn_clicked() {
    TeacherManageDialog dialog(this);
    dialog.exec();
}

void MainWindow::on_adminConsoleBtn_clicked() {
    if (m_user.role != UserRole::Admin) {
        QMessageBox::warning(this, "无权限", "只有管理员可以访问管理控制台");
        return;
    }
    AdminDialog dialog(m_user, this);
    dialog.exec();
}

void MainWindow::on_profileBtn_clicked() {
    ProfileDialog dialog(this);
    dialog.setUserInfo(m_user);
    connect(&dialog, &ProfileDialog::logoutRequested, this, &MainWindow::logoutRequested);
    dialog.exec();
}



void MainWindow::showNotificationBadge(bool hasNew) {
    if (hasNew) {
        ui->viewHomeworkBtn->setStyleSheet(
            "QPushButton { background-color: #68A889; color: white; font-weight: bold; border-radius: 6px; padding: 6px 16px; }"
            "QPushButton:hover { background-color: #78B899; }"
        );
    } else {
        ui->viewHomeworkBtn->setStyleSheet("");
    }
}

void MainWindow::on_logoutBtn_clicked() {
    if (QMessageBox::question(this, "退出登录",
        "确定要退出当前账号吗？") == QMessageBox::Yes) {
        emit logoutRequested();
        close();
    }
}