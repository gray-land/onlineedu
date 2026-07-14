#ifndef LOGIN_WINDOW_H
#define LOGIN_WINDOW_H

#include <QDialog>
#include "global_def.h"

namespace Ui {
class LoginWindow;
}

class LoginWindow : public QDialog {
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();
    UserInfo getLoginUser() const;

private slots:
    void on_btn_primary_clicked();
    void on_registerBtn_clicked();

signals:
    void loginSuccess(const UserInfo& user);

private:
    Ui::LoginWindow *ui;
    UserInfo m_loginUser;
};

#endif // LOGIN_WINDOW_H
