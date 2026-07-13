#ifndef TEACHER_MANAGE_DIALOG_H
#define TEACHER_MANAGE_DIALOG_H

#include <QDialog>
#include <QTabWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include "global_def.h"

class TeacherManageDialog : public QDialog {
    Q_OBJECT

public:
    explicit TeacherManageDialog(QWidget *parent = nullptr);
    ~TeacherManageDialog();

private slots:
    // 教师审核 tab
    void loadPendingTeachers();
    void onApproveTeacher();
    void onRejectTeacher();

    // 白名单 tab
    void loadWhitelist();
    void onAddWhitelist();
    void onDeleteWhitelist();

private:
    void setupUi();
    void applyStyles();

    QTabWidget *m_tabWidget;

    // ==== 教师审核 tab ====
    QTableWidget *m_pendingTable;
    QPushButton *m_approveBtn;
    QPushButton *m_rejectBtn;
    QPushButton *m_refreshPendingBtn;

    // ==== 白名单 tab ====
    QTableWidget *m_whitelistTable;
    QPushButton *m_addWhitelistBtn;
    QPushButton *m_deleteWhitelistBtn;
    QPushButton *m_refreshWhitelistBtn;
    // 添加白名单表单
    QLineEdit *m_workIdInput;
    QLineEdit *m_deptInput;
    QLineEdit *m_subjectInput;
    QLineEdit *m_nameInput;
};

#endif // TEACHER_MANAGE_DIALOG_H
