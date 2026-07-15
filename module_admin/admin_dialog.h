#ifndef ADMIN_DIALOG_H
#define ADMIN_DIALOG_H

#include <QDialog>
#include <QTableWidgetItem>
#include <QTimer>
#include "global_def.h"
#include "admin_service.h"

// 弹幕管理最多加载的记录数（防止海量弹幕导致UI冻结）
#define DANMU_MAX_LOAD 500

namespace Ui {
class AdminDialog;
}

class AdminDialog : public QDialog {
    Q_OBJECT

public:
    explicit AdminDialog(const UserInfo& admin, QWidget *parent = nullptr);
    ~AdminDialog();

private slots:
    // 4.1 账号权限管理
    void on_addUserBtn_clicked();
    void on_disableUserBtn_clicked();
    void on_resetPwdBtn_clicked();
    void on_deleteUserBtn_clicked();
    void on_refreshUserBtn_clicked();

    // 4.2 课程全局管理
    void on_approveCourseBtn_clicked();
    void on_rejectCourseBtn_clicked();
    void on_deleteCourseBtn_clicked();
    void on_refreshCourseBtn_clicked();
    void on_viewLiveBtn_clicked();
    void on_viewRecordBtn_clicked();

    // 4.3 内容风控管理
    void on_deleteDanmuBtn_clicked();
    void on_refreshDanmuBtn_clicked();
    void on_addSensitiveBtn_clicked();
    void on_deleteSensitiveBtn_clicked();
    void on_refreshSensitiveBtn_clicked();

    // 4.4 数据统计
    void on_refreshStatsBtn_clicked();

    // 4.5 系统维护
    void on_refreshDbBtn_clicked();

private:
    void loadUsers();
    void loadCourses();
    void loadDanmu();
    void loadSensitiveWords();
    void loadStats();
    void loadDbInfo();

    Ui::AdminDialog *ui;
    AdminService m_service;
    UserInfo m_admin;
    QTimer *m_danmuTimer;
    bool m_closing = false;
    bool m_danmuLoading = false;
};

#endif // ADMIN_DIALOG_H
