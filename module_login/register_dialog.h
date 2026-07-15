#ifndef REGISTER_DIALOG_H
#define REGISTER_DIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QStackedWidget>
#include <QPixmap>
#include <QColor>
#include "global_def.h"

class RegisterDialog : public QDialog {
    Q_OBJECT

public:
    explicit RegisterDialog(QWidget *parent = nullptr);
    ~RegisterDialog();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void centerOnScreen();
    void setupCustomUi();
    QPixmap loadIcon(const QString& path, const QColor& color, int size);
    QWidget* createIconInput(const QString& labelText, QLineEdit*& edit, const QString& placeholder,
                             const QString& iconPath, QWidget* parent);

private slots:
    void onRoleChanged(int index);
    void onRegisterClicked();

private:
    QString validateFormLegality();
    QString validateRoleSpecific();
    QString validateVerification();
    QString validateDatabaseDuplicate();
    bool isValidPassword(const QString& pwd) const;
    bool isValidPhone(const QString& phone) const;

    QComboBox *m_roleCombo;
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLineEdit *m_confirmPasswordEdit;
    QLineEdit *m_realNameEdit;
    QLineEdit *m_phoneEdit;
    QLineEdit *m_verifyCodeEdit;

    QWidget *m_studentPage;
    QLineEdit *m_studentIdEdit;
    QLineEdit *m_classNameEdit;
    QLineEdit *m_enrollmentYearEdit;

    QWidget *m_teacherPage;
    QLineEdit *m_workIdEdit;
    QLineEdit *m_departmentEdit;
    QLineEdit *m_subjectEdit;

    QStackedWidget *m_roleStack;
    QCheckBox *m_agreementCheck;
    QPushButton *m_registerBtn;
    QPushButton *m_cancelBtn;
};

#endif // REGISTER_DIALOG_H
