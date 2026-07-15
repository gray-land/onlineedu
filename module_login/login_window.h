#ifndef LOGIN_WINDOW_H
#define LOGIN_WINDOW_H

#include <QDialog>
#include <QPoint>
#include <QLineEdit>
#include <QComboBox>
#include <QAction>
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

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void centerOnScreen();
    void setupCustomUi();
    QPixmap loadIcon(const QString& path, const QColor& color, int size);

private slots:
    void onLoginClicked();
    void onRegisterBtnClicked();

signals:
    void loginSuccess(const UserInfo& user);

private:
    Ui::LoginWindow *ui;
    UserInfo m_loginUser;
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QComboBox *m_roleCombo;
    QAction *m_togglePwdAction;
};

#endif // LOGIN_WINDOW_H
