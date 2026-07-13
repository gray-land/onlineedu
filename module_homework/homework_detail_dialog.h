#ifndef HOMEWORK_DETAIL_DIALOG_H
#define HOMEWORK_DETAIL_DIALOG_H

#include <QDialog>
#include <QTableWidgetItem>

namespace Ui {
class HomeworkDetailDialog;
}

class HomeworkDetailDialog : public QDialog {
    Q_OBJECT

public:
    explicit HomeworkDetailDialog(QWidget *parent = nullptr);
    ~HomeworkDetailDialog();
    void setTeacherId(int teaId);
    void setHomeworkId(int hwId);

private slots:
    void on_viewFileBtn_clicked();
    void on_downloadBtn_clicked();
    void on_downloadAllBtn_clicked();
    void on_downloadAllStudentsBtn_clicked();
    void on_closeBtn_clicked();
    void onStudentSelected(QTableWidgetItem* item);

private:
    void loadHomeworkInfo();
    void loadStudentSubmitList();
    void loadFileList();
    void loadStudentFileList();

    Ui::HomeworkDetailDialog *ui;
    int m_teaId;
    int m_hwId;
    int m_currentStuId;
};

#endif // HOMEWORK_DETAIL_DIALOG_H