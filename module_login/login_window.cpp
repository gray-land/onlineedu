#include "login_window.h"
#include "login_verify.h"
#include "register_dialog.h"
#include "font_awesome.h"
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QPainter>
#include <QPixmap>
#include <QScreen>
#include <QPalette>
#include <QBrush>

LoginWindow::LoginWindow(QWidget *parent) :
    QDialog(parent),
    ui(nullptr) {
    FontAwesome::instance().init();
    setFixedSize(960, 640);
    setWindowTitle("JiAplusEdu - 在线教育平台");
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
    setupCustomUi();
    centerOnScreen();
}

LoginWindow::~LoginWindow() {
}

void LoginWindow::centerOnScreen() {
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenRect = screen->availableGeometry();
    int x = (screenRect.width() - width()) / 2;
    int y = (screenRect.height() - height()) / 2;
    move(x, y);
}

void LoginWindow::paintEvent(QPaintEvent *event) {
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
    QDialog::paintEvent(event);
}

QPixmap LoginWindow::loadIcon(const QString& path, const QColor& color, int size) {
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);
    
    QString iconName = path.split('/').last();
    iconName.chop(4);
    
    QString iconChar = FontAwesome::instance().icon(iconName);
    if (!iconChar.isEmpty()) {
        QPainter painter(&pixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(color);
        painter.setFont(FontAwesome::instance().font(size));
        painter.drawText(pixmap.rect(), Qt::AlignCenter, iconChar);
        return pixmap;
    }
    
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(color));
    painter.setPen(Qt::NoPen);
    
    if (iconName == "user") {
        painter.drawEllipse(4, 4, size-8, size-8);
        painter.drawRect(size/2-2, size/2+4, 4, size/2-8);
    } else if (iconName == "lock") {
        painter.drawRect(4, 8, size-8, size-12);
        painter.drawEllipse(4, 4, size-8, 8);
    } else if (iconName == "eye") {
        painter.drawEllipse(2, 4, size-4, size-8);
        painter.drawEllipse(size/2-4, size/2-3, 8, 6);
    } else if (iconName == "eye-slash") {
        painter.drawLine(2, 2, size-2, size-2);
        painter.drawLine(size-2, 2, 2, size-2);
    } else {
        painter.drawRect(2, 2, size-4, size-4);
    }
    
    return pixmap;
}

void LoginWindow::setupCustomUi() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 背景之上的半透明遮罩层由 paintEvent 绘制

    // 外层容器：将卡片垂直居中
    QVBoxLayout *centerLayout = new QVBoxLayout();
    centerLayout->setContentsMargins(0, 0, 0, 0);
    centerLayout->setSpacing(0);
    centerLayout->addStretch();

    // 卡片式包装器
    QWidget *cardWidget = new QWidget(this);
    cardWidget->setObjectName("login_card");
    cardWidget->setFixedWidth(400);

    QVBoxLayout *cardLayout = new QVBoxLayout(cardWidget);
    cardLayout->setContentsMargins(36, 32, 36, 32);
    cardLayout->setSpacing(14);

    // ── Logo ──
    QLabel *logoLabel = new QLabel(cardWidget);
    QPixmap logo(":/images/OnlineEduPlatform_login.png");
    if (!logo.isNull()) {
        logoLabel->setPixmap(logo.scaled(72, 72, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        logoLabel->setFixedSize(72, 72);
        logoLabel->setStyleSheet("background-color: #2563EB; border-radius: 14px;");
    }
    logoLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(logoLabel);

    // ── 品牌标题 ──
    QLabel *brandLabel = new QLabel("JiAplusEdu", cardWidget);
    brandLabel->setAlignment(Qt::AlignCenter);
    brandLabel->setObjectName("brand_label");
    cardLayout->addWidget(brandLabel);

    // ── 副标题 ──
    QLabel *titleLabel = new QLabel("平台登录", cardWidget);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setObjectName("login_title");
    cardLayout->addWidget(titleLabel);

    // 新增样式代码
    titleLabel->setStyleSheet(R"(
    QLabel#login_title{
        font-size:22px;
        font-weight:bold;
        color:#2c3e50;
        }
     )");

    cardLayout->addWidget(titleLabel);

    cardLayout->addSpacing(4);

    // ── 身份选择 ──
    m_roleCombo = new QComboBox(cardWidget);
    m_roleCombo->addItem("请选择登录身份：学生/教师/管理员");
    m_roleCombo->addItem("学生");
    m_roleCombo->addItem("教师");
    m_roleCombo->addItem("管理员");
    m_roleCombo->setItemData(0, QBrush(QColor("#9CA3AF")), Qt::ForegroundRole);
    m_roleCombo->setCurrentIndex(0);
    m_roleCombo->setObjectName("role_combo");
    m_roleCombo->setMinimumHeight(34);
    cardLayout->addWidget(m_roleCombo);

    // ── 账号输入（外侧图标） ──
    QWidget *usernameWidget = new QWidget(cardWidget);
    QHBoxLayout *usernameLayout = new QHBoxLayout(usernameWidget);
    usernameLayout->setContentsMargins(0, 0, 0, 0);
    usernameLayout->setSpacing(0);

    QLabel *userIcon = new QLabel(usernameWidget);
    userIcon->setPixmap(loadIcon(":/icons/user.svg", QColor("#6C757D"), 18));
    userIcon->setFixedWidth(38);
    userIcon->setAlignment(Qt::AlignCenter);
    usernameLayout->addWidget(userIcon);

    m_usernameEdit = new QLineEdit(usernameWidget);
    m_usernameEdit->setPlaceholderText("请输入账号");
    m_usernameEdit->setObjectName("username_edit");
    m_usernameEdit->setMinimumHeight(36);
    usernameLayout->addWidget(m_usernameEdit);
    cardLayout->addWidget(usernameWidget);

    // ── 密码输入（外侧锁图标 + QAction眼睛内嵌右侧） ──
    QWidget *passwordWidget = new QWidget(cardWidget);
    QHBoxLayout *passwordLayout = new QHBoxLayout(passwordWidget);
    passwordLayout->setContentsMargins(0, 0, 0, 0);
    passwordLayout->setSpacing(0);

    QLabel *pwdIcon = new QLabel(passwordWidget);
    pwdIcon->setPixmap(loadIcon(":/icons/lock.svg", QColor("#6C757D"), 18));
    pwdIcon->setFixedWidth(38);
    pwdIcon->setAlignment(Qt::AlignCenter);
    passwordLayout->addWidget(pwdIcon);

    m_passwordEdit = new QLineEdit(passwordWidget);
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setObjectName("password_edit");
    m_passwordEdit->setMinimumHeight(36);

    // 右侧眼睛图标（QAction 内嵌在输入框尾部，无需独立方框）
    QPixmap eyeIcon = loadIcon(":/icons/eye.svg", QColor("#6C757D"), 18);
    m_togglePwdAction = m_passwordEdit->addAction(QIcon(eyeIcon), QLineEdit::TrailingPosition);
    connect(m_togglePwdAction, &QAction::triggered, this, [this]() {
        if (m_passwordEdit->echoMode() == QLineEdit::Password) {
            m_passwordEdit->setEchoMode(QLineEdit::Normal);
            QPixmap eyeSlash = loadIcon(":/icons/eye-slash.svg", QColor("#6C757D"), 18);
            m_togglePwdAction->setIcon(QIcon(eyeSlash));
        } else {
            m_passwordEdit->setEchoMode(QLineEdit::Password);
            QPixmap eye = loadIcon(":/icons/eye.svg", QColor("#6C757D"), 18);
            m_togglePwdAction->setIcon(QIcon(eye));
        }
    });

    // 右侧内边距预留眼睛图标的点击空间
    m_passwordEdit->setStyleSheet(
        "QLineEdit#password_edit { padding-right: 32px; }");

    passwordLayout->addWidget(m_passwordEdit);
    cardLayout->addWidget(passwordWidget);

    // ── 记住账号 + 登录按钮行 ──
    QHBoxLayout *rememberLayout = new QHBoxLayout();
    rememberLayout->setContentsMargins(0, 0, 0, 0);
    rememberLayout->setSpacing(0);

    QCheckBox *rememberBox = new QCheckBox("记住账号", cardWidget);
    rememberBox->setObjectName("remember_checkbox");
    rememberLayout->addWidget(rememberBox);
    rememberLayout->addStretch();
    cardLayout->addLayout(rememberLayout);

    // ── 登录按钮 ──
    QPushButton *loginBtn = new QPushButton("登 录", cardWidget);
    loginBtn->setObjectName("btn_primary");
    loginBtn->setMinimumHeight(40);
    loginBtn->setDefault(true);
    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    cardLayout->addWidget(loginBtn);

    // ── 注册按钮 ──
    QPushButton *registerBtn = new QPushButton("注册新账号", cardWidget);
    registerBtn->setObjectName("btn_outline");
    registerBtn->setMinimumHeight(34);
    connect(registerBtn, &QPushButton::clicked, this, &LoginWindow::onRegisterBtnClicked);
    cardLayout->addWidget(registerBtn);

    // ── 将卡片加入居中布局（水平+垂直均居中） ──
    QHBoxLayout *hCenterLayout = new QHBoxLayout();
    hCenterLayout->setContentsMargins(0, 0, 0, 0);
    hCenterLayout->setSpacing(0);
    hCenterLayout->addStretch();
    hCenterLayout->addWidget(cardWidget);
    hCenterLayout->addStretch();

    centerLayout->addLayout(hCenterLayout);
    centerLayout->addStretch();

    mainLayout->addLayout(centerLayout);
}

UserInfo LoginWindow::getLoginUser() const {
    return m_loginUser;
}

void LoginWindow::onLoginClicked() {
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text().trimmed();

    if (username.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入用户名");
        return;
    }

    if (password.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入密码");
        return;
    }

    int roleIndex = m_roleCombo->currentIndex();
    if (roleIndex == 0) {
        QMessageBox::warning(this, "提示", "请选择登录身份");
        return;
    }

    UserRole role;
    if (roleIndex == 1) {
        role = UserRole::Student;
    } else if (roleIndex == 2) {
        role = UserRole::Teacher;
    } else {
        role = UserRole::Admin;
    }

    UserInfo userInfo;
    bool success = LoginVerify::verify(username, password, role, userInfo);

    if (success) {
        m_loginUser = userInfo;

        if (userInfo.role == UserRole::Teacher && userInfo.status == 0) {
            QMessageBox::information(this, "登录提示",
                "您的教师账号正在等待管理员审核。\n"
                "审核通过前，部分功能将受到限制。");
        }

        emit loginSuccess(userInfo);
        accept();
    } else {
        QMessageBox::warning(this, "登录失败", "用户名、密码或角色不正确");
    }
}

void LoginWindow::onRegisterBtnClicked() {
    RegisterDialog regDialog(this);
    if (regDialog.exec() == QDialog::Accepted) {
        QMessageBox::information(this, "提示",
            "注册成功！请使用新注册的账号登录。");
    }
}
