#ifndef HOMEWORK_CREATE_DIALOG_H
#define HOMEWORK_CREATE_DIALOG_H

#include <QDialog>

namespace Ui {
class HomeworkCreateDialog;
}

class HomeworkCreateDialog : public QDialog {
    Q_OBJECT

public:
    explicit HomeworkCreateDialog(QWidget *parent = nullptr);
    ~HomeworkCreateDialog();
    void setTeacherId(int teaId);
    void setCourseId(int courseId);
    void setCourseName(const QString& courseName);
    void setEditMode(int hwId);

private slots:
    void on_browseBtn_clicked();
    void on_removeFileBtn_clicked();
    void on_submitBtn_clicked();
    void on_cancelBtn_clicked();
    void on_publishBtn_clicked();

private:
    void loadCourseList();
    void loadHomeworkData();

    Ui::HomeworkCreateDialog *ui;
    int m_teaId;
    int m_courseId;
    int m_hwId;
    bool m_isEditMode;
    QStringList m_selectedFiles;
    QStringList m_existingFiles;
};

#endif // HOMEWORK_CREATE_DIALOG_H