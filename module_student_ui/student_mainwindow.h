#ifndef STUDENT_MAINWINDOW_H
#define STUDENT_MAINWINDOW_H

#include <QMainWindow>
#include <QSet>
#include <QTimer>
#include <QMap>
#include <QLabel>
#include "global_def.h"

class StudentBizLogic;
class LiveSessionDialog;
class ReplayDialog;
struct LiveStreamInfo;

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
    void on_enterLiveBtn_clicked();
    void on_watchReplayBtn_clicked();
    void on_refreshCourseBtn_clicked();
    void on_homeworkManageBtn_clicked();
    void on_profileBtn_clicked();
    void on_enrollBtn_clicked();
    void on_logoutBtn_clicked();
    void onCardClicked(int courseId);
    void refreshLiveStatus();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    void loadCourseCards();
    QWidget* createCourseCard(const CourseInfo& course, bool enrolled);
    void updateCardStatus(int courseId, const LiveStreamInfo* live, bool hasHistory);

    Ui::StudentMainWindow *ui;
    UserInfo m_user;
    StudentBizLogic* m_bizLogic;
    QSet<int> m_enrolledIds;
    QTimer* m_liveStatusTimer;
    QList<CourseInfo> m_courses;
    QMap<int, QWidget*> m_courseCards;
    QMap<int, QLabel*> m_statusLabels;
    QMap<int, QLabel*> m_onlineLabels;
    QMap<int, QLabel*> m_timeLabels;
    QMap<int, QWidget*> m_liveIndicators;
    QMap<int, LiveSessionDialog*> m_openSessions;
};

#endif // STUDENT_MAINWINDOW_H