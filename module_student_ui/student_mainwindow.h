#ifndef STUDENT_MAINWINDOW_H
#define STUDENT_MAINWINDOW_H

#include <QMainWindow>
#include <QSet>
#include "global_def.h"

class StudentBizLogic;

namespace Ui {
class StudentMainWindow;
}

class StudentMainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit StudentMainWindow(QWidget *parent = nullptr);
    ~StudentMainWindow();

    void setUserInfo(const UserInfo& user);

signals:
    void logoutRequested();

private slots:
    void on_logoutBtn_clicked();
    void on_enterLiveBtn_clicked();
    void on_watchReplayBtn_clicked();
    void on_refreshCourseBtn_clicked();
    void on_homeworkManageBtn_clicked();
    void on_profileBtn_clicked();
    void on_enrollBtn_clicked();

private:
    void loadCourses();
    void setupCourseTable();

    Ui::StudentMainWindow *ui;
    UserInfo m_user;
    StudentBizLogic* m_bizLogic;
    QSet<int> m_enrolledIds;  // 已选课程ID集合
};

#endif // STUDENT_MAINWINDOW_H
