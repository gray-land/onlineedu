#ifndef HOMEWORK_MANAGE_DIALOG_H
#define HOMEWORK_MANAGE_DIALOG_H

#include <QDialog>

namespace Ui {
class HomeworkManageDialog;
}

class HomeworkManageDialog : public QDialog {
    Q_OBJECT

public:
    explicit HomeworkManageDialog(QWidget *parent = nullptr);
    ~HomeworkManageDialog();
    void setTeacherId(int teaId);

private slots:
    void on_createBtn_clicked();
    void on_publishBtn_clicked();
    void on_editBtn_clicked();
    void on_addFileBtn_clicked();
    void on_withdrawBtn_clicked();
    void on_viewDetailBtn_clicked();
    void on_correctBtn_clicked();
    void on_exportListBtn_clicked();
    void on_batchRemindBtn_clicked();
    void on_allBtn_clicked();
    void on_publishedBtn_clicked();
    void on_withdrawnBtn_clicked();
    void on_refreshBtn_clicked();

private:
    void loadHomeworkList();
    void loadHomeworkListByStatus(int status);
    QString getStatusText(int status);
    QString getGradeModeText(int mode);
    QString getAllowLateText(int allow);

    Ui::HomeworkManageDialog *ui;
    int m_teaId;
    int m_currentStatus;
};

#endif // HOMEWORK_MANAGE_DIALOG_H