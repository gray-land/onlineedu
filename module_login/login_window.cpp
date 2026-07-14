#include "login_window.h"
#include "ui_login_window.h"
#include "login_verify.h"
#include "register_dialog.h"
#include <QMessageBox>
#include <QPushButton>

LoginWindow::LoginWindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginWindow) {
    ui->setupUi(this);

    // 管理员禁止自主注册，但登录保留管理员入口
    // roleCombo 中原有的"学生""教师""管理员"三项不变

    // 添加注册按钮
    QPushButton *registerBtn = new QPushButton("注册新账号", this);
    registerBtn->setObjectName("btn_outline");
    connect(registerBtn, &QPushButton::clicked,
            this, &LoginWindow::on_registerBtn_clicked);
    // 将注册按钮添加到布局中
    ui->verticalLayout->addWidget(registerBtn);

    // 调整窗口大小
    setFixedSize(350, 310);
}

LoginWindow::~LoginWindow() {
    delete ui;
}

UserInfo LoginWindow::getLoginUser() const {
    return m_loginUser;
}

void LoginWindow::on_btn_primary_clicked() {
    QString username = ui->usernameEdit->text().trimmed();
    QString password = ui->passwordEdit->text().trimmed();

    if (username.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入用户名");
        return;
    }

    if (password.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入密码");
        return;
    }

    int roleIndex = ui->roleCombo->currentIndex();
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

        // 教师待审核状态提示
        if (userInfo.role == UserRole::Teacher && userInfo.status == 0) {
            QMessageBox::information(this, "登录提示",
                "您的教师账号正在等待管理员审核。\n"
                "审核通过前，部分功能将受到限制。\n"
                "审核通过后可正常使用全部功能：\n"
                "开播、建课程、建作业、批改作业等。");
        }

        emit loginSuccess(userInfo);
        accept();
    } else {
        QMessageBox::warning(this, "登录失败", "用户名、密码或角色不正确");
    }
}

void LoginWindow::on_registerBtn_clicked() {
    RegisterDialog regDialog(this);
    if (regDialog.exec() == QDialog::Accepted) {
        QMessageBox::information(this, "提示",
            "注册成功！请使用新注册的账号登录。");
    }
}
