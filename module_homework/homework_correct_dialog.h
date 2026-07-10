#ifndef HOMEWORK_CORRECT_DIALOG_H
#define HOMEWORK_CORRECT_DIALOG_H

#include <QDialog>

namespace Ui {
class HomeworkCorrectDialog;
}

class HomeworkCorrectDialog : public QDialog {
    Q_OBJECT

public:
    explicit HomeworkCorrectDialog(QWidget *parent = nullptr);
    ~HomeworkCorrectDialog();
    void setTeacherId(int teaId);

private slots:
    void on_openFileBtn_clicked();
    void on_submitBtn_clicked();
    void on_closeBtn_clicked();

private:
    void loadHomeworkList();

    Ui::HomeworkCorrectDialog *ui;
    int m_teaId;
};

#endif // HOMEWORK_CORRECT_DIALOG_H
