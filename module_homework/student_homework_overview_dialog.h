#ifndef STUDENT_HOMEWORK_OVERVIEW_DIALOG_H
#define STUDENT_HOMEWORK_OVERVIEW_DIALOG_H

#include <QDialog>
#include <QTimer>
#include <QDateTime>
#include <QTableWidget>
#include "global_def.h"
#include "student_homework_detail_dialog.h"

namespace Ui {
class StudentHomeworkOverviewDialog;
}

class StudentHomeworkOverviewDialog : public QDialog {
    Q_OBJECT

public:
    explicit StudentHomeworkOverviewDialog(QWidget *parent = nullptr);
    ~StudentHomeworkOverviewDialog();
    void setStudentId(int stuId);

private slots:
    void on_refreshBtn_clicked();
    void on_closeBtn_clicked();
    void on_submitBtn_clicked();
    void on_resubmitBtn_clicked();
    void on_viewDetailBtn_clicked();
    void on_viewSubmittedDetailBtn_clicked();
    void on_resubmitSubmittedBtn_clicked();
    void on_viewCorrectedDetailBtn_clicked();
    void on_pendingTable_cellDoubleClicked(int row, int column);
    void on_submittedTable_cellDoubleClicked(int row, int column);
    void on_correctedTable_cellDoubleClicked(int row, int column);
    void on_tabWidget_currentChanged(int index);
    void updateCountdown();

private:
    void loadPendingHomework();
    void loadSubmittedHomework();
    void loadCorrectedHomework();
    QDateTime parseDeadline(const QString& deadlineStr);
    QString calculateCountdown(const QString& deadlineStr);
    void checkDeadlineWarning();
    HomeworkInfo getHomeworkFromTable(QTableWidget* table, int row);
    void showHomeworkDetail(int hwId, int parentHwId, HomeworkViewMode mode);

    Ui::StudentHomeworkOverviewDialog *ui;
    int m_stuId;
    QTimer* m_timer;
    QList<HomeworkInfo> m_pendingList;
    QList<HomeworkSubmitInfo> m_submittedList;
    QList<HomeworkSubmitInfo> m_correctedList;
};

#endif // STUDENT_HOMEWORK_OVERVIEW_DIALOG_H