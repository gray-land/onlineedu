#ifndef STUDENT_HOMEWORK_DETAIL_DIALOG_H
#define STUDENT_HOMEWORK_DETAIL_DIALOG_H

#include <QDialog>
#include <QTimer>
#include <QListWidgetItem>
#include "global_def.h"

namespace Ui {
class StudentHomeworkDetailDialog;
}

enum class HomeworkViewMode {
    NewSubmit,
    Resubmit,
    ViewCorrected
};

class StudentHomeworkDetailDialog : public QDialog {
    Q_OBJECT

public:
    explicit StudentHomeworkDetailDialog(QWidget *parent = nullptr);
    ~StudentHomeworkDetailDialog();

    void setHomeworkInfo(const HomeworkInfo& hw, int stuId);
    void setSubmissionInfo(const HomeworkSubmitInfo& submission);
    void setViewMode(HomeworkViewMode mode);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private slots:
    void on_submitBtn_clicked();
    void on_resubmitBtn_clicked();
    void on_addFileBtn_clicked();
    void on_removeFileBtn_clicked();
    void on_downloadFileBtn_clicked();
    void on_downloadCorrectionFileBtn_clicked();
    void on_fileList_itemDoubleClicked(QListWidgetItem *item);
    void on_textEdit_textChanged();
    void updateCountdown();
    void on_retrySubmitBtn_clicked();
    void on_versionCombo_currentIndexChanged(int index);

private:
    void loadTeacherAttachments();
    void loadSubmissionFiles();
    void loadCorrectionFiles();
    void loadLocalDraft();
    void saveLocalDraft();
    void checkDeadlineStatus();
    void updateSubmitButtonState();
    bool submitHomework(bool isResubmit);
    void showSubmissionResult(bool success);
    QString formatFileSize(qint64 size);
    bool isValidFile(const QString& filePath);
    QString getFileType(const QString& extension);
    void loadVersionHistory();
    void applyVersion(const HomeworkSubmitInfo& version);
    QDateTime parseDeadline(const QString& deadlineStr);

    Ui::StudentHomeworkDetailDialog *ui;
    HomeworkInfo m_homework;
    HomeworkSubmitInfo m_submission;
    int m_stuId;
    bool m_hasSubmitted;
    bool m_isLate;
    bool m_reminderShown;
    QTimer* m_countdownTimer;
    QStringList m_pendingFiles;
    QString m_localCacheKey;
    HomeworkViewMode m_viewMode;
    QList<HomeworkSubmitInfo> m_versionHistory;
};

#endif // STUDENT_HOMEWORK_DETAIL_DIALOG_H