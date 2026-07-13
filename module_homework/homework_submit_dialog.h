#ifndef HOMEWORK_SUBMIT_DIALOG_H
#define HOMEWORK_SUBMIT_DIALOG_H

#include <QDialog>

namespace Ui {
class HomeworkSubmitDialog;
}

class HomeworkSubmitDialog : public QDialog {
    Q_OBJECT

public:
    explicit HomeworkSubmitDialog(QWidget *parent = nullptr);
    ~HomeworkSubmitDialog();
    void setStudentId(int stuId);
    void setHomeworkId(int hwId);

private slots:
    void on_browseBtn_clicked();
    void on_submitBtn_clicked();
    void on_cancelBtn_clicked();

private:
    Ui::HomeworkSubmitDialog *ui;
    int m_stuId;
    int m_hwId;
};

#endif // HOMEWORK_SUBMIT_DIALOG_H
