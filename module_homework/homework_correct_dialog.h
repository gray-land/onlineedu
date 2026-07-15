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
    void setHomeworkId(int hwId);

private slots:
    void on_downloadBtn_clicked();
    void on_submitBtn_clicked();
    void on_closeBtn_clicked();
    void on_batchCorrectBtn_clicked();
    void on_uploadCorrectionBtn_clicked();
    void on_allBtn_clicked();
    void on_pendingBtn_clicked();
    void on_correctedBtn_clicked();
    void on_lateBtn_clicked();

private:
    void loadHomeworkList();
    void loadHomeworkListByStatus(int status);
    void loadTeacherHomeworkList();
    void loadStudentSubmissionList();
    void onTableDoubleClicked(const QModelIndex& index);
    void onTableSelectionChanged();
    void updateTabButtons(const QString& activeBtnName);
    QString getGradeModeText(int mode);

    Ui::HomeworkCorrectDialog *ui;
    int m_teaId;
    int m_hwId;
    int m_parentHwId;
    int m_currentStatus;
};

#endif // HOMEWORK_CORRECT_DIALOG_H
