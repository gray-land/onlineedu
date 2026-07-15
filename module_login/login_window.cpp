#include "login_window.h"
#include "login_verify.h"
#include "register_dialog.h"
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

LoginWindow::LoginWindow(QWidget *parent) :
    QDialog(parent),
    ui(nullptr) {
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
    QPixmap background(":/images/backgroud/设计背景图1.jpg");
    if (!background.isNull()) {
        QPixmap scaledBackground = background.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaledBackground);
    } else {
        painter.fillRect(rect(), QColor(240, 242, 245));
    }
    painter.fillRect(rect(), QColor(0, 0, 0, 45));
    QDialog::paintEvent(event);
}

void LoginWindow::setupCustomUi() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    QWidget *contentWidget = new QWidget(this);
    contentWidget->setStyleSheet("background: transparent;");
    QVBoxLayout *contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    QWidget *cardWidget = new QWidget(contentWidget);
    cardWidget->setObjectName("login_card");
    cardWidget->setFixedWidth(480);

    QVBoxLayout *cardLayout = new QVBoxLayout(cardWidget);
    cardLayout->setContentsMargins(50, 50, 50, 50);
    cardLayout->setSpacing(28);

    QLabel *brandLabel = new QLabel("JiAplusEdu", cardWidget);
    brandLabel->setAlignment(Qt::AlignCenter);
    brandLabel->setObjectName("brand_label");
    cardLayout->addWidget(brandLabel);

    QLabel *titleLabel = new QLabel("平台登录", cardWidget);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setObjectName("login_title");
    cardLayout->addWidget(titleLabel);

    QComboBox *roleCombo = new QComboBox(cardWidget);
    roleCombo->addItem("学生");
    roleCombo->addItem("教师");
    roleCombo->addItem("管理员");
    roleCombo->setObjectName("role_combo");
    roleCombo->setMinimumHeight(44);
    cardLayout->addWidget(roleCombo);
    m_roleCombo = roleCombo;

    QLineEdit *usernameEdit = new QLineEdit(cardWidget);
    usernameEdit->setPlaceholderText("请输入账号");
    usernameEdit->setObjectName("username_edit");
    usernameEdit->setMinimumHeight(44);
    cardLayout->addWidget(usernameEdit);
    m_usernameEdit = usernameEdit;

    QWidget *passwordWidget = new QWidget(cardWidget);
    QHBoxLayout *passwordLayout = new QHBoxLayout(passwordWidget);
    passwordLayout->setContentsMargins(0, 0, 0, 0);
    passwordLayout->setSpacing(0);

    QLineEdit *passwordEdit = new QLineEdit(passwordWidget);
    passwordEdit->setPlaceholderText("请输入密码");
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setObjectName("password_edit");
    passwordEdit->setMinimumHeight(44);
    passwordEdit->setStyleSheet("QLineEdit { border-top-right-radius: 0; border-bottom-right-radius: 0; }");
    passwordLayout->addWidget(passwordEdit);
    m_passwordEdit = passwordEdit;

    QPushButton *togglePwdBtn = new QPushButton("👁", passwordWidget);
    togglePwdBtn->setObjectName("toggle_pwd_btn");
    togglePwdBtn->setFixedWidth(52);
    togglePwdBtn->setMinimumHeight(44);
    togglePwdBtn->setCursor(Qt::PointingHandCursor);
    connect(togglePwdBtn, &QPushButton::clicked, this, [this]() {
        if (m_passwordEdit->echoMode() == QLineEdit::Password) {
            m_passwordEdit->setEchoMode(QLineEdit::Normal);
        } else {
            m_passwordEdit->setEchoMode(QLineEdit::Password);
        }
    });
    passwordLayout->addWidget(togglePwdBtn);
    cardLayout->addWidget(passwordWidget);

    QHBoxLayout *checkboxLayout = new QHBoxLayout();
    checkboxLayout->setContentsMargins(0, 0, 0, 0);
    checkboxLayout->setSpacing(0);

    QCheckBox *rememberBox = new QCheckBox("记住账号", cardWidget);
    rememberBox->setObjectName("remember_checkbox");
    checkboxLayout->addWidget(rememberBox);
    checkboxLayout->addStretch();
    cardLayout->addLayout(checkboxLayout);

    QPushButton *loginBtn = new QPushButton("登 录", cardWidget);
    loginBtn->setObjectName("btn_primary");
    loginBtn->setMinimumHeight(44);
    loginBtn->setDefault(true);
    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    cardLayout->addWidget(loginBtn);

    QPushButton *registerBtn = new QPushButton("注册新账号", cardWidget);
    registerBtn->setObjectName("btn_outline");
    registerBtn->setMinimumHeight(40);
    connect(registerBtn, &QPushButton::clicked, this, &LoginWindow::onRegisterBtnClicked);
    cardLayout->addWidget(registerBtn);

    QWidget *topSpacer = new QWidget(contentWidget);
    topSpacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    contentLayout->addWidget(topSpacer);

    QHBoxLayout *cardHLayout = new QHBoxLayout();
    cardHLayout->addStretch();
    cardHLayout->addWidget(cardWidget);
    cardHLayout->addStretch();
    contentLayout->addLayout(cardHLayout);

    QWidget *bottomSpacer = new QWidget(contentWidget);
    bottomSpacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    contentLayout->addWidget(bottomSpacer);

    mainLayout->addWidget(contentWidget);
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
    UserRole role;
    if (roleIndex == 0) {
        role = UserRole::Student;
    } else if (roleIndex == 1) {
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
