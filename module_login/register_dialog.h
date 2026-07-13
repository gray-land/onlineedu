#ifndef REGISTER_DIALOG_H
#define REGISTER_DIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QStackedWidget>
#include "global_def.h"

class RegisterDialog : public QDialog {
    Q_OBJECT

public:
    explicit RegisterDialog(QWidget *parent = nullptr);
    ~RegisterDialog();

private slots:
    void onRoleChanged(int index);
    void onRegisterClicked();

private:
    void setupUi();
    void applyStyles();

    // 校验方法（按优先级顺序）
    QString validateFormLegality();        // 1. 表单合法性校验
    QString validateRoleSpecific();         // 2. 身份专属校验
    QString validateVerification();         // 3. 验证码校验
    QString validateDatabaseDuplicate();    // 4. 数据库查重

    // 辅助校验
    bool isValidPassword(const QString& pwd) const;
    bool isValidPhone(const QString& phone) const;

    // 角色
    QComboBox *m_roleCombo;

    // 公共字段
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLineEdit *m_confirmPasswordEdit;
    QLineEdit *m_realNameEdit;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_verifyCodeEdit;

    // 学生专属字段
    QWidget *m_studentPage;
    QLineEdit *m_studentIdEdit;
    QLineEdit *m_classNameEdit;
    QLineEdit *m_enrollmentYearEdit;

    // 教师专属字段
    QWidget *m_teacherPage;
    QLineEdit *m_workIdEdit;
    QLineEdit *m_departmentEdit;
    QLineEdit *m_subjectEdit;

    // 角色页面切换
    QStackedWidget *m_roleStack;

    // 协议与按钮
    QCheckBox *m_agreementCheck;
    QPushButton *m_registerBtn;
    QPushButton *m_cancelBtn;
};

#endif // REGISTER_DIALOG_H
