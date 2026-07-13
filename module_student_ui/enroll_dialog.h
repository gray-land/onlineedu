#ifndef ENROLL_DIALOG_H
#define ENROLL_DIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include "global_def.h"

class DaoCourseClass;

class EnrollDialog : public QDialog
{
    Q_OBJECT
public:
    explicit EnrollDialog(int studentId, QWidget* parent = nullptr);
    ~EnrollDialog();

private slots:
    void on_verifyClicked();
    void on_confirmClicked();

private:
    void setupUi();
    void showVerifyStep();
    void showConfirmStep(const CourseClassInfo& cls);

    int m_studentId;
    DaoCourseClass* m_dao;
    CourseClassInfo m_foundClass;

    // Step 1: 输入验证码
    QLabel* m_verifyTitle;
    QLineEdit* m_inviteCodeEdit;
    QPushButton* m_verifyBtn;
    QWidget* m_verifyWidget;

    // Step 2: 确认加入
    QLabel* m_infoLabel;
    QLabel* m_warnLabel;
    QPushButton* m_confirmBtn;
    QPushButton* m_cancelBtn;
    QWidget* m_confirmWidget;
};

#endif // ENROLL_DIALOG_H
