#include "register_dialog.h"
#include "login_verify.h"
#include "dao_user.h"
#include "font_awesome.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QScrollArea>
#include <QRegularExpression>
#include <QPainter>
#include <QPixmap>
#include <QScreen>

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
{
    setFixedSize(500, 700);
    setWindowTitle("JiAplusEdu - 用户注册");
    setupCustomUi();
    centerOnScreen();
}

RegisterDialog::~RegisterDialog()
{
}

void RegisterDialog::centerOnScreen() {
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenRect = screen->availableGeometry();
    int x = (screenRect.width() - width()) / 2;
    int y = (screenRect.height() - height()) / 2;
    move(x, y);
}

void RegisterDialog::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    QPixmap background(":/images/backgroud/bg_design1.jpg");
    if (!background.isNull()) {
        QPixmap scaledBackground = background.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaledBackground);
    } else {
        painter.fillRect(rect(), QColor(240, 242, 245));
    }
    painter.fillRect(rect(), QColor(0, 0, 0, 45));
}

QPixmap RegisterDialog::loadIcon(const QString& path, const QColor& color, int size) {
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);
    
    QString iconName = path.split('/').last();
    iconName.chop(4);
    
    QString iconChar = FontAwesome::instance().icon(iconName);
    if (iconChar.isEmpty()) {
        QPainter painter(&pixmap);
        painter.setBrush(QBrush(color));
        painter.drawRect(2, 2, size-4, size-4);
        return pixmap;
    }
    
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(color);
    painter.setFont(FontAwesome::instance().font(size));
    painter.drawText(pixmap.rect(), Qt::AlignCenter, iconChar);
    
    return pixmap;
}

QWidget* RegisterDialog::createIconInput(const QString& labelText, QLineEdit*& edit, const QString& placeholder, 
                                        const QString& iconPath, QWidget* parent) {
    QWidget *widget = new QWidget(parent);
    QHBoxLayout *layout = new QHBoxLayout(widget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QLabel *iconLabel = new QLabel(widget);
    iconLabel->setPixmap(loadIcon(iconPath, QColor(108, 117, 125), 16));
    iconLabel->setFixedWidth(36);
    iconLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(iconLabel);

    edit = new QLineEdit(widget);
    edit->setPlaceholderText(placeholder);
    edit->setObjectName("form_input");
    edit->setMinimumHeight(32);
    layout->addWidget(edit);

    return widget;
}

void RegisterDialog::setupCustomUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    QWidget *cardWidget = new QWidget(this);
    cardWidget->setObjectName("register_card");
    cardWidget->setFixedWidth(460);

    QVBoxLayout *cardLayout = new QVBoxLayout(cardWidget);
    cardLayout->setContentsMargins(30, 25, 30, 25);
    cardLayout->setSpacing(14);

    QLabel *logoLabel = new QLabel(cardWidget);
    QPixmap logo(":/images/OnlineEduPlatform_login.png");
    if (!logo.isNull()) {
        logoLabel->setPixmap(logo.scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        logoLabel->setFixedSize(70, 70);
        logoLabel->setStyleSheet("background-color: #2563EB; border-radius: 14px;");
    }
    logoLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(logoLabel);

    QLabel *brandLabel = new QLabel("JiAplusEdu", cardWidget);
    brandLabel->setAlignment(Qt::AlignCenter);
    brandLabel->setObjectName("brand_label");
    cardLayout->addWidget(brandLabel);

    QLabel *titleLabel = new QLabel("用户注册", cardWidget);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setObjectName("login_title");
    cardLayout->addWidget(titleLabel);

    QHBoxLayout *roleLayout = new QHBoxLayout();
    QLabel *roleIcon = new QLabel();
    roleIcon->setPixmap(loadIcon(":/icons/info.svg", QColor(108, 117, 125), 16));
    roleLayout->addWidget(roleIcon);
    roleLayout->addWidget(new QLabel("注册身份：", cardWidget));
    m_roleCombo = new QComboBox(cardWidget);
    m_roleCombo->addItem("学生", static_cast<int>(RegisterRole::Student));
    m_roleCombo->addItem("教师", static_cast<int>(RegisterRole::Teacher));
    m_roleCombo->setObjectName("role_combo");
    m_roleCombo->setMinimumHeight(32);
    roleLayout->addWidget(m_roleCombo);
    roleLayout->addStretch();
    cardLayout->addLayout(roleLayout);

    QScrollArea *scrollArea = new QScrollArea(cardWidget);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setObjectName("register_scroll");

    QWidget *scrollContent = new QWidget();
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setSpacing(14);
    scrollLayout->setContentsMargins(0, 0, 0, 0);

    QGroupBox *commonGroup = new QGroupBox("基本信息");
    commonGroup->setObjectName("form_group");
    QFormLayout *commonForm = new QFormLayout(commonGroup);
    commonForm->setSpacing(10);
    commonForm->setContentsMargins(12, 4, 12, 12);

    m_usernameEdit = new QLineEdit();
    m_usernameEdit->setPlaceholderText("4-16位字母或数字");
    m_usernameEdit->setMaxLength(16);
    m_usernameEdit->setObjectName("form_input");
    m_usernameEdit->setMinimumHeight(32);
    commonForm->addRow(createIconInput("账号：", m_usernameEdit, "4-16位字母或数字", ":/icons/user.svg", commonGroup));

    m_passwordEdit = new QLineEdit();
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("8-20位，字母+数字组合");
    m_passwordEdit->setMaxLength(20);
    m_passwordEdit->setObjectName("form_input");
    m_passwordEdit->setMinimumHeight(32);
    commonForm->addRow(createIconInput("密码：", m_passwordEdit, "8-20位，字母+数字组合", ":/icons/lock.svg", commonGroup));

    m_confirmPasswordEdit = new QLineEdit();
    m_confirmPasswordEdit->setEchoMode(QLineEdit::Password);
    m_confirmPasswordEdit->setPlaceholderText("请再次输入密码");
    m_confirmPasswordEdit->setMaxLength(20);
    m_confirmPasswordEdit->setObjectName("form_input");
    m_confirmPasswordEdit->setMinimumHeight(32);
    commonForm->addRow(createIconInput("确认密码：", m_confirmPasswordEdit, "请再次输入密码", ":/icons/lock.svg", commonGroup));

    m_realNameEdit = new QLineEdit();
    m_realNameEdit->setPlaceholderText("请输入真实姓名");
    m_realNameEdit->setMaxLength(32);
    m_realNameEdit->setObjectName("form_input");
    m_realNameEdit->setMinimumHeight(32);
    commonForm->addRow(createIconInput("姓名：", m_realNameEdit, "请输入真实姓名", ":/icons/user-circle.svg", commonGroup));

    m_phoneEdit = new QLineEdit();
    m_phoneEdit->setPlaceholderText("11位手机号");
    m_phoneEdit->setMaxLength(11);
    m_phoneEdit->setObjectName("form_input");
    m_phoneEdit->setMinimumHeight(32);
    commonForm->addRow(createIconInput("手机号：", m_phoneEdit, "11位手机号", ":/icons/phone.svg", commonGroup));

    scrollLayout->addWidget(commonGroup);

    m_roleStack = new QStackedWidget();

    m_studentPage = new QWidget();
    QFormLayout *studentForm = new QFormLayout(m_studentPage);
    studentForm->setSpacing(8);
    studentForm->setContentsMargins(0, 0, 0, 0);
    
    m_studentIdEdit = new QLineEdit();
    m_studentIdEdit->setPlaceholderText("纯数字学号");
    m_studentIdEdit->setMaxLength(20);
    m_studentIdEdit->setObjectName("form_input");
    m_studentIdEdit->setMinimumHeight(32);
    studentForm->addRow(createIconInput("学号：", m_studentIdEdit, "纯数字学号", ":/icons/id-card.svg", m_studentPage));
    
    m_classNameEdit = new QLineEdit();
    m_classNameEdit->setPlaceholderText("如：软件工程2101班");
    m_classNameEdit->setMaxLength(64);
    m_classNameEdit->setObjectName("form_input");
    m_classNameEdit->setMinimumHeight(32);
    studentForm->addRow(createIconInput("班级：", m_classNameEdit, "如：软件工程2101班", ":/icons/home.svg", m_studentPage));
    
    m_enrollmentYearEdit = new QLineEdit();
    m_enrollmentYearEdit->setPlaceholderText("如：2021");
    m_enrollmentYearEdit->setMaxLength(4);
    m_enrollmentYearEdit->setObjectName("form_input");
    m_enrollmentYearEdit->setMinimumHeight(32);
    studentForm->addRow(createIconInput("入学年份：", m_enrollmentYearEdit, "如：2021", ":/icons/calendar.svg", m_studentPage));
    m_roleStack->addWidget(m_studentPage);

    m_teacherPage = new QWidget();
    QFormLayout *teacherForm = new QFormLayout(m_teacherPage);
    teacherForm->setSpacing(8);
    teacherForm->setContentsMargins(0, 0, 0, 0);
    
    m_workIdEdit = new QLineEdit();
    m_workIdEdit->setPlaceholderText("由管理员提供的教师工号");
    m_workIdEdit->setMaxLength(32);
    m_workIdEdit->setObjectName("form_input");
    m_workIdEdit->setMinimumHeight(32);
    teacherForm->addRow(createIconInput("教师工号：", m_workIdEdit, "由管理员提供的教师工号", ":/icons/id-card.svg", m_teacherPage));
    
    m_departmentEdit = new QLineEdit();
    m_departmentEdit->setPlaceholderText("如：计算机科学与技术学院");
    m_departmentEdit->setMaxLength(64);
    m_departmentEdit->setObjectName("form_input");
    m_departmentEdit->setMinimumHeight(32);
    teacherForm->addRow(createIconInput("所属院系：", m_departmentEdit, "如：计算机科学与技术学院", ":/icons/building.svg", m_teacherPage));
    
    m_subjectEdit = new QLineEdit();
    m_subjectEdit->setPlaceholderText("如：数据结构与算法");
    m_subjectEdit->setMaxLength(64);
    m_subjectEdit->setObjectName("form_input");
    m_subjectEdit->setMinimumHeight(32);
    teacherForm->addRow(createIconInput("授课科目：", m_subjectEdit, "如：数据结构与算法", ":/icons/book.svg", m_teacherPage));
    m_roleStack->addWidget(m_teacherPage);

    scrollLayout->addWidget(m_roleStack);

    QGroupBox *verifyGroup = new QGroupBox("验证码");
    verifyGroup->setObjectName("form_group");
    QHBoxLayout *verifyLayout = new QHBoxLayout(verifyGroup);
    verifyLayout->setContentsMargins(12, 4, 12, 12);
    verifyLayout->setSpacing(8);

    QLabel *verifyIcon = new QLabel(verifyGroup);
    verifyIcon->setPixmap(loadIcon(":/icons/circle-question.svg", QColor(108, 117, 125), 16));
    verifyIcon->setFixedWidth(36);
    verifyIcon->setAlignment(Qt::AlignCenter);
    verifyLayout->addWidget(verifyIcon);

    m_verifyCodeEdit = new QLineEdit(verifyGroup);
    m_verifyCodeEdit->setPlaceholderText("请输入验证码");
    m_verifyCodeEdit->setMaxLength(6);
    m_verifyCodeEdit->setObjectName("form_input");
    m_verifyCodeEdit->setMinimumHeight(32);
    verifyLayout->addWidget(m_verifyCodeEdit);
    
    QLabel *verifyHint = new QLabel("（测试验证码：123456）");
    verifyHint->setObjectName("hint_label");
    verifyLayout->addWidget(verifyHint);
    
    scrollLayout->addWidget(verifyGroup);

    m_agreementCheck = new QCheckBox("我已阅读并同意《用户服务协议》");
    m_agreementCheck->setObjectName("agree_checkbox");
    scrollLayout->addWidget(m_agreementCheck);

    scrollLayout->addStretch();

    scrollArea->setWidget(scrollContent);
    cardLayout->addWidget(scrollArea);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(12);
    
    m_cancelBtn = new QPushButton("取消");
    m_cancelBtn->setObjectName("btn_outline");
    m_cancelBtn->setMinimumHeight(34);
    m_cancelBtn->setFixedWidth(100);
    
    m_registerBtn = new QPushButton("立即注册");
    m_registerBtn->setObjectName("btn_primary");
    m_registerBtn->setMinimumHeight(34);
    m_registerBtn->setFixedWidth(120);
    m_registerBtn->setDefault(true);
    
    btnLayout->addStretch();
    btnLayout->addWidget(m_cancelBtn);
    btnLayout->addWidget(m_registerBtn);
    btnLayout->addStretch();
    cardLayout->addLayout(btnLayout);

    connect(m_roleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &RegisterDialog::onRoleChanged);
    connect(m_registerBtn, &QPushButton::clicked,
            this, &RegisterDialog::onRegisterClicked);
    connect(m_cancelBtn, &QPushButton::clicked,
            this, &QDialog::reject);

    m_roleStack->setCurrentIndex(0);

    QWidget *spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mainLayout->addWidget(spacer);

    QHBoxLayout *cardHLayout = new QHBoxLayout();
    cardHLayout->addStretch();
    cardHLayout->addWidget(cardWidget);
    cardHLayout->addStretch();
    mainLayout->addLayout(cardHLayout);

    QWidget *spacer2 = new QWidget(this);
    spacer2->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    mainLayout->addWidget(spacer2);
}

void RegisterDialog::onRoleChanged(int index)
{
    m_roleStack->setCurrentIndex(index);
}

void RegisterDialog::onRegisterClicked()
{
    QString error = validateFormLegality();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "表单校验失败", error);
        return;
    }

    error = validateRoleSpecific();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "身份校验失败", error);
        return;
    }

    error = validateVerification();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "验证码错误", error);
        return;
    }

    error = validateDatabaseDuplicate();
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "注册失败", error);
        return;
    }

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

QString RegisterDialog::validateFormLegality()
{
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text().trimmed();
    QString confirmPwd = m_confirmPasswordEdit->text().trimmed();
    QString realName = m_realNameEdit->text().trimmed();
    QString phone = m_phoneEdit->text().trimmed();

    if (username.isEmpty())  return "请输入账号";
    if (password.isEmpty())  return "请输入密码";
    if (confirmPwd.isEmpty()) return "请确认密码";
    if (realName.isEmpty())  return "请输入姓名";
    if (phone.isEmpty())     return "请输入手机号";

    QRegularExpression usernameRx("^[a-zA-Z0-9]{4,16}$");
    if (!usernameRx.match(username).hasMatch())
        return "账号需为4-16位字母或数字";

    if (!isValidPassword(password))
        return "密码需为8-20位，且必须同时包含字母和数字";

    if (password != confirmPwd)
        return "两次输入的密码不一致";

    if (!isValidPhone(phone))
        return "手机号必须为11位纯数字";

    if (!m_agreementCheck->isChecked())
        return "请先阅读并同意用户服务协议";

    return QString();
}

QString RegisterDialog::validateRoleSpecific()
{
    RegisterRole regRole = static_cast<RegisterRole>(
        m_roleCombo->currentData().toInt());

    if (regRole == RegisterRole::Student) {
        QString studentId = m_studentIdEdit->text().trimmed();
        if (studentId.isEmpty())
            return "请输入学号";

        QRegularExpression numRx("^[0-9]+$");
        if (!numRx.match(studentId).hasMatch())
            return "学号必须为纯数字";

        return QString();
    }

    if (regRole == RegisterRole::Teacher) {
        QString workId = m_workIdEdit->text().trimmed();
        if (workId.isEmpty())
            return "请输入教师工号";

        DaoUser dao;
        if (!dao.checkTeacherWhitelist(workId))
            return "该工号未被管理员录入教师白名单，无法注册\n请先联系管理员将您的工号加入白名单";

        TeacherWhitelistInfo wl = dao.getWhitelistInfo(workId);
        QString department = m_departmentEdit->text().trimmed();
        QString subject = m_subjectEdit->text().trimmed();

        if (department.isEmpty()) return "请输入所属院系";
        if (subject.isEmpty())    return "请输入授课科目";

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

QString RegisterDialog::validateDatabaseDuplicate()
{
    DaoUser dao;
    QString username = m_usernameEdit->text().trimmed();
    QString phone = m_phoneEdit->text().trimmed();

    if (dao.checkUsernameExists(username))
        return "该账号已被注册，请更换账号";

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

    return QString();
}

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
