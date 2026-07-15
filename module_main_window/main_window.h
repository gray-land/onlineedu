#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QDateTime>
#include <QSet>
#include "global_def.h"
#include "live_stream_dialog.h"

class TcpServer;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void setUserInfo(const UserInfo& user);

signals:
    void logoutRequested();

private slots:
    void on_createBtn_clicked();
    void on_editBtn_clicked();
    void on_deleteBtn_clicked();
    void on_approveBtn_clicked();
    void on_rejectBtn_clicked();
    void on_refreshBtn_clicked();
    void on_correctHomeworkBtn_clicked();
    void on_viewHomeworkBtn_clicked();
    void on_manageHomeworkBtn_clicked();
    void on_interactBtn_clicked();
    void on_liveClassBtn_clicked();
    void on_watchLiveBtn_clicked();
    void onPlaybackClicked();
    void onClassManageClicked();
    void onToggleDanmakuClicked();
    void on_manageTeacherBtn_clicked();
    void on_profileBtn_clicked();
    void on_adminConsoleBtn_clicked();
    void on_logoutBtn_clicked();

private slots:
    void checkNewCorrections();

private:
    void loadCourses();
    void setupTable();
    void updateButtonsVisibility();
    void openLiveStreamDialog(LiveStreamDialog::StreamMode mode,
                              const QString &source = QString(),
                              int teacherId = -1);
    void showNotificationBadge(bool hasNew);

    Ui::MainWindow *ui;
    UserInfo m_user;
    TcpServer* m_tcpServer;
    QTimer* m_notificationTimer;
    QDateTime m_lastCheckTime;
    QSet<int> m_activeLiveCourseIds;
};

#endif // MAIN_WINDOW_H