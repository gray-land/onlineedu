#include "profile_dialog.h"
#include "dao_user.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>

ProfileDialog::ProfileDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi();
    setWindowTitle("个人中心");
    setFixedSize(560, 500);
}

ProfileDialog::~ProfileDialog()
{
}

void ProfileDialog::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(12);

    m_tabWidget = new QTabWidget();
    m_tabWidget->setFixedHeight(400);
    mainLayout->addWidget(m_tabWidget);

    // ==================== Tab 1: 个人信息 ====================
    QWidget *infoTab = new QWidget();
    QVBoxLayout *infoLayout = new QVBoxLayout(infoTab);
    infoLayout->setContentsMargins(12, 12, 12, 12);
    infoLayout->setSpacing(10);

    QGroupBox *infoGroup = new QGroupBox("基本信息");
    QFormLayout *form = new QFormLayout(infoGroup);
    form->setSpacing(10);
    form->setContentsMargins(16, 4, 16, 16);

    m_infoName = new QLabel();
    m_infoUsername = new QLabel();
    m_infoPhone = new QLabel();
    m_infoRole = new QLabel();
    m_infoExtraLabel = new QLabel();
    m_infoExtraValue = new QLabel();
    m_infoExtra2Label = new QLabel();
    m_infoExtra2Value = new QLabel();

    m_infoName->setObjectName("label_title");
    m_infoUsername->setObjectName("label_title");
    m_infoPhone->setObjectName("label_title");
    m_infoRole->setObjectName("label_title");
    m_infoExtraValue->setObjectName("label_title");
    m_infoExtra2Value->setObjectName("label_title");

    form->addRow("姓名：", m_infoName);
    form->addRow("用户名：", m_infoUsername);
    form->addRow("手机号：", m_infoPhone);
    form->addRow("身份：", m_infoRole);
    form->addRow(m_infoExtraLabel, m_infoExtraValue);
    form->addRow(m_infoExtra2Label, m_infoExtra2Value);

    infoLayout->addWidget(infoGroup);
    infoLayout->addStretch();

    m_tabWidget->addTab(infoTab, "个人信息");

    // ==================== Tab 2: 修改密码 ====================
    QWidget *pwdTab = new QWidget();
    QVBoxLayout *pwdLayout = new QVBoxLayout(pwdTab);
    pwdLayout->setContentsMargins(12, 12, 12, 12);
    pwdLayout->setSpacing(10);

    QGroupBox *pwdGroup = new QGroupBox("修改登录密码");
    QFormLayout *pwdForm = new QFormLayout(pwdGroup);
    pwdForm->setSpacing(10);
    pwdForm->setContentsMargins(16, 4, 16, 16);

    m_oldPwdInput = new QLineEdit();
    m_oldPwdInput->setEchoMode(QLineEdit::Password);
    m_oldPwdInput->setPlaceholderText("请输入原密码");
    m_oldPwdInput->setMinimumHeight(32);

    m_newPwdInput = new QLineEdit();
    m_newPwdInput->setEchoMode(QLineEdit::Password);
    m_newPwdInput->setPlaceholderText("8-20位，字母+数字组合");
    m_newPwdInput->setMinimumHeight(32);

    m_confirmPwdInput = new QLineEdit();
    m_confirmPwdInput->setEchoMode(QLineEdit::Password);
    m_confirmPwdInput->setPlaceholderText("请再次输入新密码");
    m_confirmPwdInput->setMinimumHeight(32);

    pwdForm->addRow("原密码：", m_oldPwdInput);
    pwdForm->addRow("新密码：", m_newPwdInput);
    pwdForm->addRow("确认新密码：", m_confirmPwdInput);

    m_changePwdBtn = new QPushButton("确认修改");
    m_changePwdBtn->setObjectName("btn_primary");
    m_changePwdBtn->setMinimumHeight(32);
    m_changePwdBtn->setFixedWidth(120);

    m_pwdStatusLabel = new QLabel();
    m_pwdStatusLabel->setAlignment(Qt::AlignCenter);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    btnRow->addWidget(m_changePwdBtn);
    btnRow->addStretch();

    pwdForm->addRow("", btnRow);
    pwdForm->addRow("", m_pwdStatusLabel);

    pwdLayout->addWidget(pwdGroup);
    pwdLayout->addStretch();

    m_tabWidget->addTab(pwdTab, "修改密码");

    // ==================== Tab 3: 学习/授课记录 ====================
    QWidget *recordTab = new QWidget();
    QVBoxLayout *recordLayout = new QVBoxLayout(recordTab);
    recordLayout->setContentsMargins(12, 12, 12, 12);
    recordLayout->setSpacing(10);

    m_recordTable = new QTableWidget();
    m_recordTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_recordTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_recordTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_recordTable->verticalHeader()->setDefaultSectionSize(26);
    m_recordTable->verticalHeader()->setVisible(false);
    m_recordTable->setFixedHeight(260);
    recordLayout->addWidget(m_recordTable);

    QHBoxLayout *recordBtnRow = new QHBoxLayout();
    m_refreshRecordBtn = new QPushButton("刷新记录");
    m_refreshRecordBtn->setObjectName("btn_outline");
    m_refreshRecordBtn->setMinimumHeight(30);
    m_refreshRecordBtn->setFixedWidth(80);
    recordBtnRow->addStretch();
    recordBtnRow->addWidget(m_refreshRecordBtn);
    recordLayout->addLayout(recordBtnRow);

    m_tabWidget->addTab(recordTab, "课程记录");

    // ==================== 底部按钮区域 ====================
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    bottomLayout->addStretch();
    
    m_logoutBtn = new QPushButton("退出登录");
    m_logoutBtn->setObjectName("btn_danger");
    m_logoutBtn->setMinimumHeight(32);
    m_logoutBtn->setFixedWidth(100);
    bottomLayout->addWidget(m_logoutBtn);
    
    mainLayout->addLayout(bottomLayout);

    // ==================== 信号连接 ====================
    connect(m_changePwdBtn, &QPushButton::clicked, this, &ProfileDialog::onChangePassword);
    connect(m_refreshRecordBtn, &QPushButton::clicked, this, &ProfileDialog::loadRecords);
    connect(m_logoutBtn, &QPushButton::clicked, this, &ProfileDialog::onLogoutClicked);
}

void ProfileDialog::setUserInfo(const UserInfo &user)
{
    m_user = user;

    m_infoName->setText(user.real_name);
    m_infoUsername->setText(user.username);
    m_infoPhone->setText(user.phone.isEmpty() ? "未填写" : user.phone);

    QString roleText;
    if (user.role == UserRole::Admin) roleText = "管理员";
    else if (user.role == UserRole::Teacher) roleText = "教师";
    else roleText = "学生";
    m_infoRole->setText(roleText);

    if (user.role == UserRole::Student) {
        m_infoExtraLabel->setText("学号：");
        m_infoExtraValue->setText(user.student_id.isEmpty() ? "未填写" : user.student_id);
        m_infoExtra2Label->setText("班级：");
        m_infoExtra2Value->setText(user.class_name.isEmpty() ? "未填写" : user.class_name);
        m_infoExtraLabel->setVisible(true);
        m_infoExtraValue->setVisible(true);
        m_infoExtra2Label->setVisible(true);
        m_infoExtra2Value->setVisible(true);
    } else if (user.role == UserRole::Teacher) {
        m_infoExtraLabel->setText("工号：");
        m_infoExtraValue->setText(user.work_id.isEmpty() ? "未填写" : user.work_id);
        m_infoExtra2Label->setText("院系/科目：");
        QString deptSubj;
        if (!user.department.isEmpty()) deptSubj = user.department;
        if (!user.subject.isEmpty()) {
            if (!deptSubj.isEmpty()) deptSubj += " / ";
            deptSubj += user.subject;
        }
        m_infoExtra2Value->setText(deptSubj.isEmpty() ? "未填写" : deptSubj);
        m_infoExtraLabel->setVisible(true);
        m_infoExtraValue->setVisible(true);
        m_infoExtra2Label->setVisible(true);
        m_infoExtra2Value->setVisible(true);
    } else {
        m_infoExtraLabel->setVisible(false);
        m_infoExtraValue->setVisible(false);
        m_infoExtra2Label->setVisible(false);
        m_infoExtra2Value->setVisible(false);
    }

    loadRecords();
}

void ProfileDialog::onChangePassword()
{
    QString oldPwd = m_oldPwdInput->text();
    QString newPwd = m_newPwdInput->text();
    QString confirmPwd = m_confirmPwdInput->text();

    if (oldPwd.isEmpty() || newPwd.isEmpty() || confirmPwd.isEmpty()) {
        m_pwdStatusLabel->setObjectName("label_danger");
        m_pwdStatusLabel->setStyleSheet("color: #C97070;");
        m_pwdStatusLabel->setText("请填写所有密码字段");
        return;
    }

    if (newPwd.length() < 8 || newPwd.length() > 20) {
        m_pwdStatusLabel->setStyleSheet("color: #C97070;");
        m_pwdStatusLabel->setText("新密码长度必须为8-20位");
        return;
    }

    bool hasLetter = false, hasDigit = false;
    for (const QChar &ch : newPwd) {
        if (ch.isLetter()) hasLetter = true;
        if (ch.isDigit()) hasDigit = true;
    }
    if (!hasLetter || !hasDigit) {
        m_pwdStatusLabel->setStyleSheet("color: #C97070;");
        m_pwdStatusLabel->setText("新密码必须包含字母和数字");
        return;
    }

    if (newPwd != confirmPwd) {
        m_pwdStatusLabel->setStyleSheet("color: #C97070;");
        m_pwdStatusLabel->setText("两次输入的新密码不一致");
        return;
    }

    DaoUser dao;
    if (dao.changePassword(m_user.user_id, oldPwd, newPwd)) {
        m_pwdStatusLabel->setStyleSheet("color: #68A889; font-weight: bold;");
        m_pwdStatusLabel->setText("密码修改成功！");
        m_oldPwdInput->clear();
        m_newPwdInput->clear();
        m_confirmPwdInput->clear();
    } else {
        m_pwdStatusLabel->setStyleSheet("color: #C97070;");
        m_pwdStatusLabel->setText("原密码错误，修改失败");
    }
}

void ProfileDialog::onLogoutClicked() {
    if (QMessageBox::question(this, "退出登录",
        "确定要退出当前账号吗？") == QMessageBox::Yes) {
        emit logoutRequested();
        close();
    }
}

void ProfileDialog::loadRecords()
{
    m_recordTable->setRowCount(0);

    DaoUser dao;
    QList<CourseInfo> courses = dao.queryUserCourses(m_user.user_id);

    QStringList headers;
    if (m_user.role == UserRole::Teacher) {
        headers = {"课程ID", "课程名称", "描述", "价格", "课时", "状态"};
        m_recordTable->setColumnCount(6);
    } else {
        headers = {"课程ID", "课程名称", "描述", "价格", "课时", "状态"};
        m_recordTable->setColumnCount(6);
    }
    m_recordTable->setHorizontalHeaderLabels(headers);

    for (const CourseInfo &course : courses) {
        int row = m_recordTable->rowCount();
        m_recordTable->insertRow(row);
        m_recordTable->setItem(row, 0, new QTableWidgetItem(QString::number(course.course_id)));
        m_recordTable->setItem(row, 1, new QTableWidgetItem(course.course_name));
        m_recordTable->setItem(row, 2, new QTableWidgetItem(course.course_desc));
        m_recordTable->setItem(row, 3, new QTableWidgetItem(QString::number(course.price, 'f', 2)));
        m_recordTable->setItem(row, 4, new QTableWidgetItem(QString::number(course.total_hour)));

        QString statusText;
        switch (course.status) {
        case 0: statusText = "待审核"; break;
        case 1: statusText = "已上架"; break;
        case 2: statusText = "已驳回"; break;
        default: statusText = "未知"; break;
        }
        m_recordTable->setItem(row, 5, new QTableWidgetItem(statusText));
    }

    m_recordTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}
