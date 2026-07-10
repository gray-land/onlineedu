#include "login_window.h"
#include "ui_login_window.h"
#include "login_verify.h"
#include <QMessageBox>

LoginWindow::LoginWindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginWindow) {
    ui->setupUi(this);
    connect(ui->loginBtn, &QPushButton::clicked, this, &LoginWindow::on_loginBtn_clicked);
}

LoginWindow::~LoginWindow() {
    delete ui;
}

UserInfo LoginWindow::getLoginUser() const {
    return m_loginUser;
}

void LoginWindow::on_loginBtn_clicked() {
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
        emit loginSuccess(userInfo);
        accept();
    } else {
        QMessageBox::warning(this, "登录失败", "用户名、密码或角色不正确");
    }
}
