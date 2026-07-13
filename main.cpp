#include <QApplication>
#include <QMessageBox>
#include "db_manager.h"
#include "login_window.h"
#include "main_window.h"
#include "student_mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    bool dbConnected = DbManager::getInstance().initConnection(
        "localhost", "onlineedu", "root", "Zhou!0421", 3306);

    if (!dbConnected) {
        QMessageBox::warning(nullptr, "数据库连接失败",
            "无法连接到MySQL数据库，请检查：\n"
            "1. MySQL服务是否已启动\n"
            "2. MySQL Connector/ODBC是否已安装\n"
            "3. 数据库连接参数是否正确");
    }

    while (true) {
        LoginWindow loginWindow;
        if (loginWindow.exec() != QDialog::Accepted) {
            break;  // 用户取消登录，退出程序
        }

        UserInfo loginUser = loginWindow.getLoginUser();
        bool isLogout = false;

        if (loginUser.role == UserRole::Student) {
            StudentMainWindow studentWindow;
            studentWindow.setUserInfo(loginUser);
            QObject::connect(&studentWindow, &StudentMainWindow::logoutRequested, [&]() {
                isLogout = true;
                QApplication::quit();
            });
            studentWindow.show();
            app.exec();
        } else {
            MainWindow mainWindow;
            mainWindow.setUserInfo(loginUser);
            mainWindow.show();
            app.exec();
        }

        if (!isLogout) {
            break;  // 非退出登录（关闭窗口），直接退出程序
        }
        // isLogout == true → 继续循环，重新弹出登录窗口
    }

    DbManager::getInstance().closeConnection();
    return 0;
}
#include <QApplication>
#include <QMessageBox>
#include "db_manager.h"
#include "login_window.h"
#include "main_window.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    bool dbConnected = DbManager::getInstance().initConnection(
        "localhost", "onlineedu", "root", "Zhou!0421", 3306);
    if (!dbConnected) {
        QMessageBox::warning(nullptr, "数据库连接失败", 
            "无法连接到MySQL数据库，请检查：\n"
            "1. MySQL服务是否已启动\n"
            "2. MySQL Connector/ODBC是否已安装\n"
            "3. 数据库连接参数是否正确");
    }

    LoginWindow loginWindow;
    if (loginWindow.exec() != QDialog::Accepted) {
        DbManager::getInstance().closeConnection();
        return 0;
    }

    UserInfo loginUser = loginWindow.getLoginUser();

    MainWindow mainWindow;
    mainWindow.setUserInfo(loginUser);
    mainWindow.show();

    int result = app.exec();

    DbManager::getInstance().closeConnection();

    return result;
}
