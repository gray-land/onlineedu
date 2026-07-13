#ifndef STUDENT_MAINWINDOW_H
#define STUDENT_MAINWINDOW_H

#include <QMainWindow>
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
    void on_submitHomeworkBtn_clicked();
    void on_viewHomeworkBtn_clicked();

private:
    void loadCourses();
    void setupCourseTable();

    Ui::StudentMainWindow *ui;
    UserInfo m_user;
    StudentBizLogic* m_bizLogic;
};

#endif // STUDENT_MAINWINDOW_H
