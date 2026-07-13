#ifndef STUDENT_MAINWINDOW_H
#define STUDENT_MAINWINDOW_H

#include <QMainWindow>
#include "global_def.h"

class QmlEngineWrap;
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
    // ① 顶部状态栏
    void on_logoutBtn_clicked();

    // ② 课程列表
    void on_enterLiveBtn_clicked();
    void on_watchReplayBtn_clicked();
    void on_refreshCourseBtn_clicked();

    // ③ 作业入口
    void on_submitHomeworkBtn_clicked();
    void on_viewHomeworkBtn_clicked();

    // ⑤ 弹幕
    void on_sendDanmuBtn_clicked();
    void on_connectServerBtn_clicked();
    void on_disconnectServerBtn_clicked();

    // 网络状态
    void onNetworkConnected();
    void onNetworkDisconnected();
    void onNetworkError(const QString& error);
    void onDanmuReceived(const QString& nickname, const QString& content, const QString& color);

private:
    void loadCourses();
    void setupCourseTable();
    void setupConnections();

    Ui::StudentMainWindow *ui;
    UserInfo m_user;
    StudentBizLogic* m_bizLogic;
    QmlEngineWrap*   m_qmlEngine;
};

#endif // STUDENT_MAINWINDOW_H
#ifndef STUDENT_MAINWINDOW_H
#define STUDENT_MAINWINDOW_H

#include <QMainWindow>
#include "global_def.h"

class TcpClient;
class QmlEngineWrap;
class StudentBizLogic;

namespace Ui {
class StudentMainWindow;
}

// ======================== 学生端主界面 ========================
// 界面分区：
// ①顶部状态栏：登录学生账号 + 退出登录
// ②课程列表区：所选全部课程，可进入直播间/回看录播
// ③作业入口：查看待提交作业、打开提交弹窗
// ④中心区域：直播播放器 + QML白板同步画面
// ⑤弹幕输入框：输入文字发送弹幕

class StudentMainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit StudentMainWindow(QWidget *parent = nullptr);
    ~StudentMainWindow();

    void setUserInfo(const UserInfo& user);

signals:
    void logoutRequested();   // 退出登录信号，由 main.cpp 监听

private slots:
    // 顶部状态栏
    void on_logoutBtn_clicked();

    // 课程列表区
    void on_enterLiveBtn_clicked();     // 进入直播间
    void on_watchReplayBtn_clicked();   // 回看录播
    void on_refreshCourseBtn_clicked(); // 刷新课程

    // 作业入口
    void on_submitHomeworkBtn_clicked();
    void on_viewHomeworkBtn_clicked();

    // 弹幕
    void on_sendDanmuBtn_clicked();

    // 网络状态
    void onNetworkConnected();
    void onNetworkDisconnected();
    void onNetworkError(const QString& error);
    void onDanmuReceived(const QString& nickname, const QString& content, const QString& color);

private:
    void loadCourses();
    void setupCourseTable();
    void setupConnections();

    Ui::StudentMainWindow *ui;
    UserInfo m_user;
    StudentBizLogic* m_bizLogic;
    QmlEngineWrap*   m_qmlEngine;
    TcpClient*       m_tcpClient;
};

#endif // STUDENT_MAINWINDOW_H
