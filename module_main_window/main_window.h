#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include "global_def.h"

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

private slots:
    void on_createBtn_clicked();
    void on_editBtn_clicked();
    void on_deleteBtn_clicked();
    void on_approveBtn_clicked();
    void on_rejectBtn_clicked();
    void on_refreshBtn_clicked();
    void on_submitHomeworkBtn_clicked();
    void on_correctHomeworkBtn_clicked();
    void on_viewHomeworkBtn_clicked();
    void on_interactBtn_clicked();

private:
    void loadCourses();
    void setupTable();
    void updateButtonsVisibility();

    Ui::MainWindow *ui;
    UserInfo m_user;
    TcpServer* m_tcpServer;
};

#endif // MAIN_WINDOW_H
