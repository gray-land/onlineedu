#ifndef HOMEWORK_VIEW_DIALOG_H
#define HOMEWORK_VIEW_DIALOG_H

#include <QDialog>

namespace Ui {
class HomeworkViewDialog;
}

class HomeworkViewDialog : public QDialog {
    Q_OBJECT

public:
    explicit HomeworkViewDialog(QWidget *parent = nullptr);
    ~HomeworkViewDialog();
    void setStudentId(int stuId);

private slots:
    void on_closeBtn_clicked();

private:
    void loadHomeworkList();

    Ui::HomeworkViewDialog *ui;
    int m_stuId;
};

#endif // HOMEWORK_VIEW_DIALOG_H