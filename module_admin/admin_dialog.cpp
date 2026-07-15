#include "admin_dialog.h"
#include "ui_admin_dialog.h"
#include "db_manager.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QFormLayout>
#include <QHeaderView>

AdminDialog::AdminDialog(const UserInfo& admin, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AdminDialog)
    , m_admin(admin) {
    ui->setupUi(this);

    // Setup user table
    QStringList userHeaders = {"ID", "用户名", "姓名", "手机号", "角色", "状态"};
    ui->userTable->setHorizontalHeaderLabels(userHeaders);
    ui->userTable->horizontalHeader()->setStretchLastSection(true);
    ui->userTable->verticalHeader()->setDefaultSectionSize(28);
    ui->userTable->verticalHeader()->setVisible(false);

    // Setup course table
    QStringList courseHeaders = {"课程ID", "课程名称", "教师ID", "描述", "价格", "课时", "状态"};
    ui->courseTable->setHorizontalHeaderLabels(courseHeaders);
    ui->courseTable->horizontalHeader()->setStretchLastSection(true);
    ui->courseTable->setColumnWidth(0, 80);
    ui->courseTable->setColumnWidth(1, 180);
    ui->courseTable->setColumnWidth(2, 80);
    ui->courseTable->setColumnWidth(4, 80);
    ui->courseTable->setColumnWidth(5, 60);
    ui->courseTable->setColumnWidth(6, 70);
    ui->courseTable->verticalHeader()->setDefaultSectionSize(28);
    ui->courseTable->verticalHeader()->setVisible(false);

    // Setup danmu table
    QStringList danmuHeaders = {"弹幕ID", "课程ID", "用户", "内容", "发送时间"};
    ui->danmuTable->setHorizontalHeaderLabels(danmuHeaders);
    ui->danmuTable->horizontalHeader()->setStretchLastSection(true);
    ui->danmuTable->verticalHeader()->setDefaultSectionSize(28);
    ui->danmuTable->verticalHeader()->setVisible(false);

    // Setup sensitive word table
    QStringList sensitiveHeaders = {"ID", "敏感词", "创建时间"};
    ui->sensitiveTable->setHorizontalHeaderLabels(sensitiveHeaders);
    ui->sensitiveTable->horizontalHeader()->setStretchLastSection(true);
    ui->sensitiveTable->verticalHeader()->setDefaultSectionSize(28);
    ui->sensitiveTable->verticalHeader()->setVisible(false);

    // Setup db table
    QStringList dbHeaders = {"数据表", "记录数", "数据大小", "索引大小"};
    ui->dbTable->setHorizontalHeaderLabels(dbHeaders);
    ui->dbTable->horizontalHeader()->setStretchLastSection(true);
    ui->dbTable->verticalHeader()->setDefaultSectionSize(28);
    ui->dbTable->verticalHeader()->setVisible(false);

    // Load initial data
    loadUsers();
    loadCourses();
    loadDanmu();
    loadSensitiveWords();
    loadStats();
    loadDbInfo();

    // 弹幕列表定时刷新（每5秒自动拉取最新弹幕，实现实时监控）
    // 仅在"内容风控管理 → 弹幕管理"子Tab可见时才刷新，避免后台浪费
    m_danmuTimer = new QTimer(this);
    connect(m_danmuTimer, &QTimer::timeout, this, [this]() {
        // 检查内容风控Tab和弹幕子Tab是否都处于激活状态
        if (ui && ui->tabWidget && ui->contentSubTab) {
            int mainTab = ui->tabWidget->currentIndex();
            if (mainTab != 2) return;  // 内容风控管理是第3个Tab(index=2)
            int subTab = ui->contentSubTab->currentIndex();
            if (subTab != 0) return;   // 弹幕管理是第1个子Tab(index=0)
        }
        loadDanmu();
    });
    m_danmuTimer->start(5000);
}

AdminDialog::~AdminDialog() {
    m_closing = true;
    if (m_danmuTimer) {
        m_danmuTimer->stop();
    }
    delete ui;
}

// ==================== 4.1 账号权限管理 ====================

void AdminDialog::loadUsers() {
    if (m_closing) return;
    ui->userTable->setRowCount(0);
    QList<UserInfo> users = m_service.getAllUsers();
    for (const auto& u : users) {
        int row = ui->userTable->rowCount();
        ui->userTable->insertRow(row);
        ui->userTable->setItem(row, 0, new QTableWidgetItem(QString::number(u.user_id)));
        ui->userTable->setItem(row, 1, new QTableWidgetItem(u.username));
        ui->userTable->setItem(row, 2, new QTableWidgetItem(u.real_name));
        ui->userTable->setItem(row, 3, new QTableWidgetItem(u.phone));
        QString roleStr;
        switch (u.role) {
        case UserRole::Student: roleStr = "学生"; break;
        case UserRole::Teacher: roleStr = "教师"; break;
        case UserRole::Admin: roleStr = "管理员"; break;
        }
        ui->userTable->setItem(row, 4, new QTableWidgetItem(roleStr));
        ui->userTable->setItem(row, 5, new QTableWidgetItem(u.status == 1 ? "正常" : "禁用"));
    }
}

void AdminDialog::on_addUserBtn_clicked() {
    // Show input dialog for new user
    QDialog dialog(this);
    dialog.setWindowTitle("新增用户");
    dialog.setFixedSize(350, 280);
    QFormLayout *form = new QFormLayout(&dialog);

    QLineEdit *usernameEdit = new QLineEdit(&dialog);
    usernameEdit->setPlaceholderText("用户名");
    QLineEdit *pwdEdit = new QLineEdit(&dialog);
    pwdEdit->setPlaceholderText("密码");
    pwdEdit->setEchoMode(QLineEdit::Password);
    QLineEdit *nameEdit = new QLineEdit(&dialog);
    nameEdit->setPlaceholderText("真实姓名");
    QLineEdit *phoneEdit = new QLineEdit(&dialog);
    phoneEdit->setPlaceholderText("手机号");

    QComboBox *roleCombo = new QComboBox(&dialog);
    roleCombo->addItem("学生", static_cast<int>(UserRole::Student));
    roleCombo->addItem("教师", static_cast<int>(UserRole::Teacher));
    roleCombo->addItem("管理员", static_cast<int>(UserRole::Admin));

    form->addRow("用户名:", usernameEdit);
    form->addRow("密码:", pwdEdit);
    form->addRow("姓名:", nameEdit);
    form->addRow("手机号:", phoneEdit);
    form->addRow("角色:", roleCombo);

    QPushButton *okBtn = new QPushButton("确定", &dialog);
    QPushButton *cancelBtn = new QPushButton("取消", &dialog);
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);
    form->addRow(btnLayout);

    connect(okBtn, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString username = usernameEdit->text().trimmed();
        QString password = pwdEdit->text().trimmed();
        QString realName = nameEdit->text().trimmed();
        QString phone = phoneEdit->text().trimmed();
        UserRole role = static_cast<UserRole>(roleCombo->currentData().toInt());

        if (username.isEmpty() || password.isEmpty()) {
            QMessageBox::warning(this, "提示", "用户名和密码不能为空");
            return;
        }

        if (m_service.addUser(username, password, realName, phone, role)) {
            QMessageBox::information(this, "成功", "用户创建成功");
            loadUsers();
        } else {
            QMessageBox::warning(this, "失败", "用户创建失败，可能用户名已存在");
        }
    }
}

void AdminDialog::on_disableUserBtn_clicked() {
    int row = ui->userTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择一个用户");
        return;
    }

    QTableWidgetItem *idItem = ui->userTable->item(row, 0);
    QTableWidgetItem *statusItem = ui->userTable->item(row, 5);
    if (!idItem || !statusItem) return;

    int userId = idItem->text().toInt();
    bool isCurrentlyEnabled = (statusItem->text() == "正常");

    if (isCurrentlyEnabled) {
        if (QMessageBox::question(this, "确认禁用", "确定要禁用该用户吗？") == QMessageBox::Yes) {
            if (m_service.disableUser(userId)) {
                QMessageBox::information(this, "成功", "用户已禁用");
                loadUsers();
            } else {
                QMessageBox::warning(this, "失败", "操作失败");
            }
        }
    } else {
        if (QMessageBox::question(this, "确认启用", "确定要启用该用户吗？") == QMessageBox::Yes) {
            if (m_service.enableUser(userId)) {
                QMessageBox::information(this, "成功", "用户已启用");
                loadUsers();
            } else {
                QMessageBox::warning(this, "失败", "操作失败");
            }
        }
    }
}

void AdminDialog::on_resetPwdBtn_clicked() {
    int row = ui->userTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择一个用户");
        return;
    }

    QTableWidgetItem *idItem = ui->userTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->userTable->item(row, 2);
    if (!idItem || !nameItem) return;

    int userId = idItem->text().toInt();
    QString userName = nameItem->text();

    bool ok;
    QString newPwd = QInputDialog::getText(this, "重置密码",
        QString("为 %1 设置新密码:").arg(userName),
        QLineEdit::Password, "123456", &ok);
    if (ok && !newPwd.isEmpty()) {
        if (m_service.resetUserPassword(userId, newPwd)) {
            QMessageBox::information(this, "成功", "密码已重置");
        } else {
            QMessageBox::warning(this, "失败", "密码重置失败");
        }
    }
}

void AdminDialog::on_deleteUserBtn_clicked() {
    int row = ui->userTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择一个用户");
        return;
    }

    QTableWidgetItem *idItem = ui->userTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->userTable->item(row, 2);
    if (!idItem || !nameItem) return;

    int userId = idItem->text().toInt();
    QString userName = nameItem->text();

    if (QMessageBox::question(this, "确认删除",
        QString("确定要永久删除用户「%1」吗？\n此操作不可恢复！").arg(userName)) == QMessageBox::Yes) {
        if (m_service.deleteUser(userId)) {
            QMessageBox::information(this, "成功", "用户已删除");
            loadUsers();
        } else {
            QMessageBox::warning(this, "失败", "删除失败");
        }
    }
}

void AdminDialog::on_refreshUserBtn_clicked() {
    loadUsers();
}

// ==================== 4.2 课程全局管理 ====================

void AdminDialog::loadCourses() {
    if (m_closing) return;
    ui->courseTable->setRowCount(0);
    QList<CourseInfo> courses = m_service.getAllCourses();
    for (const auto& c : courses) {
        int row = ui->courseTable->rowCount();
        ui->courseTable->insertRow(row);
        ui->courseTable->setItem(row, 0, new QTableWidgetItem(QString::number(c.course_id)));
        ui->courseTable->setItem(row, 1, new QTableWidgetItem(c.course_name));
        ui->courseTable->setItem(row, 2, new QTableWidgetItem(QString::number(c.teacher_id)));
        ui->courseTable->setItem(row, 3, new QTableWidgetItem(c.course_desc));
        ui->courseTable->setItem(row, 4, new QTableWidgetItem(QString::number(c.price, 'f', 2)));
        ui->courseTable->setItem(row, 5, new QTableWidgetItem(QString::number(c.total_hour)));
        QString status;
        switch (c.status) {
        case 0: status = "待审核"; break;
        case 1: status = "已上架"; break;
        case 2: status = "已驳回"; break;
        default: status = "未知"; break;
        }
        ui->courseTable->setItem(row, 6, new QTableWidgetItem(status));
    }
}

void AdminDialog::on_approveCourseBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "提示", "请先选择一个课程"); return; }
    QTableWidgetItem *idItem = ui->courseTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->courseTable->item(row, 1);
    if (!idItem || !nameItem) return;

    int courseId = idItem->text().toInt();
    QString courseName = nameItem->text();

    if (QMessageBox::question(this, "确认审核",
        QString("确定要审核通过课程「%1」吗？").arg(courseName)) == QMessageBox::Yes) {
        if (m_service.approveCourse(courseId)) {
            QMessageBox::information(this, "成功", "课程审核通过");
            loadCourses();
        } else {
            QMessageBox::warning(this, "失败", "审核失败");
        }
    }
}

void AdminDialog::on_rejectCourseBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "提示", "请先选择一个课程"); return; }
    QTableWidgetItem *idItem = ui->courseTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->courseTable->item(row, 1);
    if (!idItem || !nameItem) return;

    int courseId = idItem->text().toInt();
    QString courseName = nameItem->text();

    if (QMessageBox::question(this, "确认驳回",
        QString("确定要驳回课程「%1」吗？").arg(courseName)) == QMessageBox::Yes) {
        if (m_service.rejectCourse(courseId)) {
            QMessageBox::information(this, "成功", "课程已驳回");
            loadCourses();
        } else {
            QMessageBox::warning(this, "失败", "驳回失败");
        }
    }
}

void AdminDialog::on_deleteCourseBtn_clicked() {
    int row = ui->courseTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "提示", "请先选择一个课程"); return; }
    QTableWidgetItem *idItem = ui->courseTable->item(row, 0);
    QTableWidgetItem *nameItem = ui->courseTable->item(row, 1);
    if (!idItem || !nameItem) return;

    int courseId = idItem->text().toInt();
    QString courseName = nameItem->text();

    if (QMessageBox::question(this, "确认删除",
        QString("确定要删除课程「%1」吗？").arg(courseName)) == QMessageBox::Yes) {
        if (m_service.deleteCourse(courseId)) {
            QMessageBox::information(this, "成功", "课程已删除");
            loadCourses();
        } else {
            QMessageBox::warning(this, "失败", "删除失败");
        }
    }
}

void AdminDialog::on_refreshCourseBtn_clicked() {
    loadCourses();
}

void AdminDialog::on_viewLiveBtn_clicked() {
    QList<LiveStreamInfo> lives = m_service.getAllLiveStreams();
    if (lives.isEmpty()) {
        QMessageBox::information(this, "提示", "暂无直播记录");
        return;
    }

    QString info;
    for (const auto& l : lives) {
        info += QString("直播ID: %1 | 课程ID: %2 | 状态: %3 | 开始: %4\n")
                    .arg(l.live_id)
                    .arg(l.course_id)
                    .arg(l.status == 1 ? "进行中" : "已结束")
                    .arg(l.start_time);
    }
    QMessageBox::information(this, "直播记录", info);
}

void AdminDialog::on_viewRecordBtn_clicked() {
    QList<RecordFileInfo> records = m_service.getAllRecordFiles();
    if (records.isEmpty()) {
        QMessageBox::information(this, "提示", "暂无录播资源");
        return;
    }

    QString info;
    for (const auto& r : records) {
        info += QString("录播ID: %1 | 课程ID: %2 | 大小: %3 | 时长: %4s\n")
                    .arg(r.record_id)
                    .arg(r.course_id)
                    .arg(r.file_size)
                    .arg(r.duration);
    }
    QMessageBox::information(this, "录播资源", info);
}

// ==================== 4.3 内容风控管理 ====================

void AdminDialog::loadDanmu() {
    // 防重入：如果前一次加载尚未完成，跳过本次刷新
    if (m_danmuLoading || m_closing) return;
    m_danmuLoading = true;

    // 安全检查：如果界面已销毁，直接返回
    if (!ui || !ui->danmuTable) {
        m_danmuLoading = false;
        return;
    }

    ui->danmuTable->setRowCount(0);
    // 最多加载DANMU_MAX_LOAD条，防止海量数据导致UI冻结
    QList<DanmuInfo> danmuList = m_service.getAllDanmu(DANMU_MAX_LOAD);

    // 再次检查对话框是否仍在存活状态
    if (m_closing) {
        m_danmuLoading = false;
        return;
    }

    for (const auto& d : danmuList) {
        int row = ui->danmuTable->rowCount();
        ui->danmuTable->insertRow(row);
        ui->danmuTable->setItem(row, 0, new QTableWidgetItem(QString::number(d.danmu_id)));
        ui->danmuTable->setItem(row, 1, new QTableWidgetItem(QString::number(d.course_id)));
        ui->danmuTable->setItem(row, 2, new QTableWidgetItem(d.username));
        ui->danmuTable->setItem(row, 3, new QTableWidgetItem(d.content));
        ui->danmuTable->setItem(row, 4, new QTableWidgetItem(d.send_time));
    }

    m_danmuLoading = false;
}

void AdminDialog::on_deleteDanmuBtn_clicked() {
    int row = ui->danmuTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "提示", "请先选择一条弹幕"); return; }
    QTableWidgetItem *idItem = ui->danmuTable->item(row, 0);
    QTableWidgetItem *contentItem = ui->danmuTable->item(row, 3);
    if (!idItem || !contentItem) return;

    int danmuId = idItem->text().toInt();
    QString content = contentItem->text();

    if (QMessageBox::question(this, "确认删除",
        QString("确定要删除这条违规弹幕吗？\n内容: %1").arg(content)) == QMessageBox::Yes) {
        if (m_service.deleteDanmu(danmuId)) {
            QMessageBox::information(this, "成功", "弹幕已删除");
            loadDanmu();
        } else {
            QMessageBox::warning(this, "失败", "删除失败");
        }
    }
}

void AdminDialog::on_refreshDanmuBtn_clicked() {
    loadDanmu();
}

void AdminDialog::loadSensitiveWords() {
    if (m_closing) return;
    ui->sensitiveTable->setRowCount(0);
    QList<SensitiveWordInfo> words = m_service.getAllSensitiveWords();
    for (const auto& w : words) {
        int row = ui->sensitiveTable->rowCount();
        ui->sensitiveTable->insertRow(row);
        ui->sensitiveTable->setItem(row, 0, new QTableWidgetItem(QString::number(w.word_id)));
        ui->sensitiveTable->setItem(row, 1, new QTableWidgetItem(w.word));
        ui->sensitiveTable->setItem(row, 2, new QTableWidgetItem(w.create_time));
    }
}

void AdminDialog::on_addSensitiveBtn_clicked() {
    bool ok;
    QString word = QInputDialog::getText(this, "新增敏感词",
        "请输入要屏蔽的敏感词:", QLineEdit::Normal, "", &ok);
    if (ok && !word.trimmed().isEmpty()) {
        if (m_service.addSensitiveWord(word.trimmed(), m_admin.user_id)) {
            QMessageBox::information(this, "成功", "敏感词已添加");
            loadSensitiveWords();
        } else {
            QMessageBox::warning(this, "失败", "添加失败");
        }
    }
}

void AdminDialog::on_deleteSensitiveBtn_clicked() {
    int row = ui->sensitiveTable->currentRow();
    if (row < 0) { QMessageBox::warning(this, "提示", "请先选择一个敏感词"); return; }
    QTableWidgetItem *idItem = ui->sensitiveTable->item(row, 0);
    QTableWidgetItem *wordItem = ui->sensitiveTable->item(row, 1);
    if (!idItem || !wordItem) return;

    int wordId = idItem->text().toInt();
    QString word = wordItem->text();

    if (QMessageBox::question(this, "确认删除",
        QString("确定要删除敏感词「%1」吗？").arg(word)) == QMessageBox::Yes) {
        if (m_service.removeSensitiveWord(wordId)) {
            QMessageBox::information(this, "成功", "敏感词已删除");
            loadSensitiveWords();
        } else {
            QMessageBox::warning(this, "失败", "删除失败");
        }
    }
}

void AdminDialog::on_refreshSensitiveBtn_clicked() {
    loadSensitiveWords();
}

// ==================== 4.4 全平台数据统计 ====================

void AdminDialog::loadStats() {
    if (m_closing) return;
    PlatformStats stats = m_service.getPlatformStats();

    ui->totalUsersLabel->setText(QString("总用户数: %1").arg(stats.total_users));
    ui->studentCountLabel->setText(QString("学生人数: %1").arg(stats.total_students));
    ui->teacherCountLabel->setText(QString("教师人数: %1").arg(stats.total_teachers));
    ui->adminCountLabel->setText(QString("管理员人数: %1").arg(stats.total_admins));

    ui->totalCoursesLabel->setText(QString("总课程数: %1").arg(stats.total_courses));
    ui->pendingCoursesLabel->setText(QString("待审核: %1").arg(stats.pending_courses));
    ui->approvedCoursesLabel->setText(QString("已上架: %1").arg(stats.approved_courses));
    ui->rejectedCoursesLabel->setText(QString("已驳回: %1").arg(stats.rejected_courses));

    ui->totalHomeworkLabel->setText(QString("作业总数: %1").arg(stats.total_homeworks));
    ui->totalSubmitLabel->setText(QString("提交总数: %1").arg(stats.total_submissions));
    ui->totalDanmuLabel->setText(QString("弹幕总数: %1").arg(stats.total_danmu));
    ui->totalLiveLabel->setText(QString("直播场次: %1").arg(stats.total_live_streams));
    ui->totalRecordLabel->setText(QString("录播资源: %1").arg(stats.total_record_files));
}

void AdminDialog::on_refreshStatsBtn_clicked() {
    loadStats();
    QMessageBox::information(this, "提示", "统计数据已刷新");
}

// ==================== 4.5 系统维护 ====================

void AdminDialog::loadDbInfo() {
    if (m_closing) return;
    ui->dbTable->setRowCount(0);
    QList<DbStorageInfo> dbInfo = m_service.getDbStorageInfo();
    for (const auto& d : dbInfo) {
        int row = ui->dbTable->rowCount();
        ui->dbTable->insertRow(row);
        ui->dbTable->setItem(row, 0, new QTableWidgetItem(d.table_name));
        ui->dbTable->setItem(row, 1, new QTableWidgetItem(QString::number(d.row_count)));
        ui->dbTable->setItem(row, 2, new QTableWidgetItem(d.data_size));
        ui->dbTable->setItem(row, 3, new QTableWidgetItem(d.index_size));
    }
}

void AdminDialog::on_refreshDbBtn_clicked() {
    loadDbInfo();
    QMessageBox::information(this, "提示", "数据库存储状态已刷新");
}
