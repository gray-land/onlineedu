#include "register_dialog.h"
#include "login_verify.h"
#include "dao_user.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QScrollArea>
#include <QRegularExpression>

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi();
    applyStyles();
    setWindowTitle("在线教育平台 - 用户注册");
    setFixedSize(420, 580);
}

RegisterDialog::~RegisterDialog()
{
}

void RegisterDialog::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);

    // 标题
    QLabel *titleLabel = new QLabel("用户注册");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; margin-bottom: 5px;");
    mainLayout->addWidget(titleLabel);

    // ======== 角色选择 ========
    QHBoxLayout *roleLayout = new QHBoxLayout();
    roleLayout->addWidget(new QLabel("注册身份："));
    m_roleCombo = new QComboBox();
    m_roleCombo->addItem("学生", static_cast<int>(RegisterRole::Student));
    m_roleCombo->addItem("教师", static_cast<int>(RegisterRole::Teacher));
    roleLayout->addWidget(m_roleCombo);
    roleLayout->addStretch();
    mainLayout->addLayout(roleLayout);

    // ======== 滚动区域（包含所有表单） ========
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget *scrollContent = new QWidget();
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setSpacing(6);

    // ======== 公共信息组 ========
    QGroupBox *commonGroup = new QGroupBox("基本信息");
    QFormLayout *commonForm = new QFormLayout(commonGroup);

    m_usernameEdit = new QLineEdit();
    m_usernameEdit->setPlaceholderText("4-16位字母或数字");
    m_usernameEdit->setMaxLength(16);
    commonForm->addRow("账号：", m_usernameEdit);

    m_passwordEdit = new QLineEdit();
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("8-20位，字母+数字组合");
    m_passwordEdit->setMaxLength(20);
    commonForm->addRow("密码：", m_passwordEdit);

    m_confirmPasswordEdit = new QLineEdit();
    m_confirmPasswordEdit->setEchoMode(QLineEdit::Password);
    m_confirmPasswordEdit->setPlaceholderText("请再次输入密码");
    m_confirmPasswordEdit->setMaxLength(20);
    commonForm->addRow("确认密码：", m_confirmPasswordEdit);

    m_realNameEdit = new QLineEdit();
    m_realNameEdit->setPlaceholderText("请输入真实姓名");
    m_realNameEdit->setMaxLength(32);
    commonForm->addRow("姓名：", m_realNameEdit);

    m_phoneEdit = new QLineEdit();
    m_phoneEdit->setPlaceholderText("11位手机号");
    m_phoneEdit->setMaxLength(11);
    commonForm->addRow("手机号：", m_phoneEdit);

    scrollLayout->addWidget(commonGroup);

    // ======== 角色专属区域（QStackedWidget） ========
    m_roleStack = new QStackedWidget();

    // 学生页面
    m_studentPage = new QWidget();
    QFormLayout *studentForm = new QFormLayout(m_studentPage);
    m_studentIdEdit = new QLineEdit();
    m_studentIdEdit->setPlaceholderText("纯数字学号");
    m_studentIdEdit->setMaxLength(20);
    studentForm->addRow("学号：", m_studentIdEdit);
    m_classNameEdit = new QLineEdit();
    m_classNameEdit->setPlaceholderText("如：软件工程2101班");
    m_classNameEdit->setMaxLength(64);
    studentForm->addRow("班级：", m_classNameEdit);
    m_enrollmentYearEdit = new QLineEdit();
    m_enrollmentYearEdit->setPlaceholderText("如：2021");
    m_enrollmentYearEdit->setMaxLength(4);
    studentForm->addRow("入学年份：", m_enrollmentYearEdit);
    m_roleStack->addWidget(m_studentPage);

    // 教师页面
    m_teacherPage = new QWidget();
    QFormLayout *teacherForm = new QFormLayout(m_teacherPage);
    m_workIdEdit = new QLineEdit();
    m_workIdEdit->setPlaceholderText("由管理员提供的教师工号");
    m_workIdEdit->setMaxLength(32);
    teacherForm->addRow("教师工号：", m_workIdEdit);
    m_departmentEdit = new QLineEdit();
    m_departmentEdit->setPlaceholderText("如：计算机科学与技术学院");
    m_departmentEdit->setMaxLength(64);
    teacherForm->addRow("所属院系：", m_departmentEdit);
    m_subjectEdit = new QLineEdit();
    m_subjectEdit->setPlaceholderText("如：数据结构与算法");
    m_subjectEdit->setMaxLength(64);
    teacherForm->addRow("授课科目：", m_subjectEdit);
    m_roleStack->addWidget(m_teacherPage);

    scrollLayout->addWidget(m_roleStack);

    // ======== 验证码组 ========
    QGroupBox *verifyGroup = new QGroupBox("验证码");
    QHBoxLayout *verifyLayout = new QHBoxLayout(verifyGroup);
    m_verifyCodeEdit = new QLineEdit();
    m_verifyCodeEdit->setPlaceholderText("请输入验证码");
    m_verifyCodeEdit->setMaxLength(6);
    QLabel *verifyHint = new QLabel("（测试验证码：123456）");
    verifyHint->setStyleSheet("color: gray; font-size: 11px;");
    verifyLayout->addWidget(m_verifyCodeEdit);
    verifyLayout->addWidget(verifyHint);
    scrollLayout->addWidget(verifyGroup);

    // ======== 用户协议 ========
    m_agreementCheck = new QCheckBox("我已阅读并同意《用户服务协议》");
    scrollLayout->addWidget(m_agreementCheck);

    scrollLayout->addStretch();

    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea);

    // ======== 按钮区 ========
    QHBoxLayout *btnLayout = new QHBoxLayout();
    m_cancelBtn = new QPushButton("取消");
    m_registerBtn = new QPushButton("立即注册");
    m_registerBtn->setDefault(true);
    btnLayout->addStretch();
    btnLayout->addWidget(m_cancelBtn);
    btnLayout->addWidget(m_registerBtn);
    mainLayout->addLayout(btnLayout);

    // ======== 连接信号 ========
    connect(m_roleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &RegisterDialog::onRoleChanged);
    connect(m_registerBtn, &QPushButton::clicked,
            this, &RegisterDialog::onRegisterClicked);
    connect(m_cancelBtn, &QPushButton::clicked,
            this, &QDialog::reject);

    // 初始化：默认显示学生页面
    m_roleStack->setCurrentIndex(0);
}

void RegisterDialog::applyStyles()
{
    setStyleSheet(
        "QGroupBox { font-weight: bold; border: 1px solid #ddd; border-radius: 4px; "
        "margin-top: 8px; padding-top: 12px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; }"
        "QLineEdit { padding: 5px 8px; border: 1px solid #ccc; border-radius: 3px; }"
        "QLineEdit:focus { border-color: #4A90D9; }"
        "QPushButton { padding: 6px 20px; border: 1px solid #ccc; border-radius: 3px; "
        "background: #f5f5f5; }"
        "QPushButton#registerBtn { background: #4A90D9; color: white; border: none; }"
        "QPushButton#registerBtn:hover { background: #357ABD; }"
        "QPushButton#registerBtn:pressed { background: #2A5F9E; }"
    );
    m_registerBtn->setObjectName("registerBtn");
}

void RegisterDialog::onRoleChanged(int index)
{
    m_roleStack->setCurrentIndex(index);
}

// ==================== 注册按钮点击 ====================

void RegisterDialog::onRegisterClicked()
{
    // ====== 按优先级顺序执行校验 ======

    // 1. 表单合法性校验
    QString error = validateFormLegality();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "表单校验失败", error);
        return;
    }

    // 2. 身份专属校验
    error = validateRoleSpecific();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "身份校验失败", error);
        return;
    }

    // 3. 验证码校验（最后）
    error = validateVerification();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "验证码错误", error);
        return;
    }

    // 4. 数据库查重
    error = validateDatabaseDuplicate();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "注册失败", error);
        return;
    }

    // ====== 执行注册 ======
    RegisterRole regRole = static_cast<RegisterRole>(
        m_roleCombo->currentData().toInt());
    DaoUser dao;

    QString username = m_usernameEdit->text().trimmed();
    QString password = LoginVerify::toMd5(m_passwordEdit->text().trimmed());
    QString realName = m_realNameEdit->text().trimmed();
    QString phone = m_phoneEdit->text().trimmed();

    RegisterResult result;

    if (regRole == RegisterRole::Student) {
        result = dao.registerStudent(
            username, password, realName, phone,
            m_studentIdEdit->text().trimmed(),
            m_classNameEdit->text().trimmed(),
            m_enrollmentYearEdit->text().trimmed());
    } else {
        result = dao.registerTeacher(
            username, password, realName, phone,
            m_workIdEdit->text().trimmed(),
            m_departmentEdit->text().trimmed(),
            m_subjectEdit->text().trimmed());
    }

    if (result.success) {
        QMessageBox::information(this, "注册成功",
            result.message + "！\n\n即将返回登录界面。");
        accept();
    } else {
        QMessageBox::warning(this, "注册失败", result.message);
    }
}

// ==================== 1. 表单合法性校验 ====================

QString RegisterDialog::validateFormLegality()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text().trimmed();
    QString confirmPwd = m_confirmPasswordEdit->text().trimmed();
    QString realName = m_realNameEdit->text().trimmed();
    QString phone = m_phoneEdit->text().trimmed();

    // 空值检查
    if (username.isEmpty())  return "请输入账号";
    if (password.isEmpty())  return "请输入密码";
    if (confirmPwd.isEmpty()) return "请确认密码";
    if (realName.isEmpty())  return "请输入姓名";
    if (phone.isEmpty())     return "请输入手机号";

    // 账号格式：4-16位字母或数字
    QRegularExpression usernameRx("^[a-zA-Z0-9]{4,16}$");
    if (!usernameRx.match(username).hasMatch())
        return "账号需为4-16位字母或数字";

    // 密码格式：8-20位，字母+数字
    if (!isValidPassword(password))
        return "密码需为8-20位，且必须同时包含字母和数字";

    // 两次密码一致
    if (password != confirmPwd)
        return "两次输入的密码不一致";

    // 手机号：11位纯数字
    if (!isValidPhone(phone))
        return "手机号必须为11位纯数字";

    // 用户协议
    if (!m_agreementCheck->isChecked())
        return "请先阅读并同意用户服务协议";

    return QString(); // 通过
}

// ==================== 2. 身份专属校验 ====================

QString RegisterDialog::validateRoleSpecific()
{
    RegisterRole regRole = static_cast<RegisterRole>(
        m_roleCombo->currentData().toInt());

    if (regRole == RegisterRole::Student) {
        QString studentId = m_studentIdEdit->text().trimmed();
        if (studentId.isEmpty())
            return "请输入学号";

        // 学号格式：纯数字
        QRegularExpression numRx("^[0-9]+$");
        if (!numRx.match(studentId).hasMatch())
            return "学号必须为纯数字";

        // 学生无白名单，自由注册
        return QString();
    }

    if (regRole == RegisterRole::Teacher) {
        QString workId = m_workIdEdit->text().trimmed();
        if (workId.isEmpty())
            return "请输入教师工号";

        // 教师白名单校验（最高优先级，在验证码之前）
        DaoUser dao;
        if (!dao.checkTeacherWhitelist(workId))
            return "该工号未被管理员录入教师白名单，无法注册\n请先联系管理员将您的工号加入白名单";

        // 白名单通过 → 校验信息一致性
        TeacherWhitelistInfo wl = dao.getWhitelistInfo(workId);
        QString department = m_departmentEdit->text().trimmed();
        QString subject = m_subjectEdit->text().trimmed();

        if (department.isEmpty()) return "请输入所属院系";
        if (subject.isEmpty())    return "请输入授课科目";

        // 以白名单数据为准自动填充
        if (!wl.department.isEmpty() && department != wl.department) {
            m_departmentEdit->setText(wl.department);
        }
        if (!wl.subject.isEmpty() && subject != wl.subject) {
            m_subjectEdit->setText(wl.subject);
        }

        return QString();
    }

    return "未知注册角色";
}

// ==================== 3. 验证码校验 ====================

QString RegisterDialog::validateVerification()
{
    QString code = m_verifyCodeEdit->text().trimmed();
    if (code.isEmpty())
        return "请输入验证码";

    const QString VALID_CODE = "123456";
    if (code != VALID_CODE)
        return "验证码错误，请重新输入";

    return QString();
}

// ==================== 4. 数据库查重 ====================

QString RegisterDialog::validateDatabaseDuplicate()
{
    DaoUser dao;
    QString username = m_usernameEdit->text().trimmed();
    QString phone = m_phoneEdit->text().trimmed();

    // 账号唯一
    if (dao.checkUsernameExists(username))
        return "该账号已被注册，请更换账号";

    // 手机号唯一
    if (dao.checkPhoneExists(phone))
        return "该手机号已被注册，一个手机号只能注册一个账号";

    RegisterRole regRole = static_cast<RegisterRole>(
        m_roleCombo->currentData().toInt());

    if (regRole == RegisterRole::Student) {
        QString studentId = m_studentIdEdit->text().trimmed();
        if (dao.checkStudentIdExists(studentId))
            return "该学号已被注册，请检查后重新输入";
    }

    if (regRole == RegisterRole::Teacher) {
        QString workId = m_workIdEdit->text().trimmed();
        if (dao.checkWorkIdExists(workId))
            return "该教师工号已被注册，请检查后重新输入";
    }

    return QString(); // 通过
}

// ==================== 辅助校验 ====================

bool RegisterDialog::isValidPassword(const QString& pwd) const
{
    if (pwd.length() < 8 || pwd.length() > 20)
        return false;

    bool hasLetter = false, hasDigit = false;
    for (const QChar& ch : pwd) {
        if (ch.isLetter()) hasLetter = true;
        if (ch.isDigit())  hasDigit = true;
    }
    return hasLetter && hasDigit;
}

bool RegisterDialog::isValidPhone(const QString& phone) const
{
    if (phone.length() != 11)
        return false;
    QRegularExpression numRx("^[0-9]{11}$");
    return numRx.match(phone).hasMatch();
}
