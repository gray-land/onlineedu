#ifndef CLASS_MANAGE_DIALOG_H
#define CLASS_MANAGE_DIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QList>
#include "global_def.h"

class DaoCourseClass;

class ClassManageDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ClassManageDialog(int courseId, const QString& courseName, int teacherId, QWidget* parent = nullptr);
    ~ClassManageDialog();

private slots:
    void on_addClassClicked();
    void on_deleteClassClicked();
    void on_viewStudentsClicked();
    void loadClasses();

private:
    void setupUi();

    int m_courseId;
    int m_teacherId;
    QString m_courseName;
    DaoCourseClass* m_dao;
    QTableWidget* m_table;
    QLineEdit* m_classNameEdit;
    QPushButton* m_addBtn;
    QPushButton* m_deleteBtn;
    QPushButton* m_viewBtn;
};

#endif // CLASS_MANAGE_DIALOG_H
