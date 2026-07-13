#ifndef COURSE_CREATE_DIALOG_H
#define COURSE_CREATE_DIALOG_H

#include <QDialog>

namespace Ui {
class CourseCreateDialog;
}

class CourseCreateDialog : public QDialog {
    Q_OBJECT

public:
    explicit CourseCreateDialog(QWidget *parent = nullptr);
    ~CourseCreateDialog();
    void setTeacherId(int teacherId);

private slots:
    void on_submitBtn_clicked();
    void on_cancelBtn_clicked();

private:
    Ui::CourseCreateDialog *ui;
    int m_teacherId;
};

#endif // COURSE_CREATE_DIALOG_H
