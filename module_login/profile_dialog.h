#ifndef PROFILE_DIALOG_H
#define PROFILE_DIALOG_H

#include <QDialog>
#include <QTabWidget>
#include <QTableWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include "global_def.h"

class ProfileDialog : public QDialog {
    Q_OBJECT

public:
    explicit ProfileDialog(QWidget *parent = nullptr);
    ~ProfileDialog();

    void setUserInfo(const UserInfo &user);

signals:
    void logoutRequested();

private slots:
    void onChangePassword();
    void loadRecords();
    void onLogoutClicked();

private:
    void setupUi();

    // ==== Tab 1: 个人信息 ====
    QLabel *m_infoName;
    QLabel *m_infoUsername;
    QLabel *m_infoPhone;
    QLabel *m_infoRole;
    QLabel *m_infoExtraLabel;    // "学号" 或 "工号"
    QLabel *m_infoExtraValue;
    QLabel *m_infoExtra2Label;
    QLabel *m_infoExtra2Value;

    // ==== Tab 2: 修改密码 ====
    QLineEdit *m_oldPwdInput;
    QLineEdit *m_newPwdInput;
    QLineEdit *m_confirmPwdInput;
    QPushButton *m_changePwdBtn;
    QLabel *m_pwdStatusLabel;

    // ==== Tab 3: 学习/授课记录 ====
    QTableWidget *m_recordTable;
    QPushButton *m_refreshRecordBtn;

    QTabWidget *m_tabWidget;
    QPushButton *m_logoutBtn;
    UserInfo m_user;
};

#endif // PROFILE_DIALOG_H
