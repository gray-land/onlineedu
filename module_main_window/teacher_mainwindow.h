#ifndef TEACHER_MAINWINDOW_H
#define TEACHER_MAINWINDOW_H

#include <QMainWindow>
#include <QSet>
#include <QTimer>
#include <QDateTime>
#include "global_def.h"
#include "live_stream_dialog.h"

class TcpServer;
class QScrollArea;
class QGridLayout;
class QToolButton;

class TeacherMainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit TeacherMainWindow(QWidget *parent = nullptr);
    ~TeacherMainWindow();
    void setUserInfo(const UserInfo& user);

signals:
    void logoutRequested();

private slots:
    void onNewCourse();
    void onEditCourse();
    void onDeleteCourse();
    void onManageHomework();
    void onStartLive();
    void onPlaybackClicked();
    void onClassManageClicked();
    void onProfileClicked();
    void onRefreshCourses();

private:
    void setupUi();
    void setupStatusBar();
    void setupNavBar();
    void setupCourseArea();
    void loadCourses();
    QWidget* createCourseCard(const CourseInfo& course, int studentCount);
    int getStudentCount(int courseId);
    void openLiveStreamDialog(LiveStreamDialog::StreamMode mode,
                              const QString &source = QString(),
                              int teacherId = -1);

    UserInfo m_user;
    TcpServer* m_tcpServer;
    QTimer* m_notificationTimer;

    // UI 元素
    QWidget *m_statusBar;
    QWidget *m_navBar;
    QScrollArea *m_scrollArea;
    QGridLayout *m_cardGrid;
    QList<CourseInfo> m_courses;
    QSet<int> m_activeLiveCourseIds;
};

#endif // TEACHER_MAINWINDOW_H
