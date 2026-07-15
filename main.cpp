#include <QApplication>
#include <QMessageBox>
#include <QDebug>
#include <QFile>
#include <QVideoFrame>
#include "db_manager.h"
#include "db_config.h"
#include "global_def.h"
#include "style_manager.h"
#include "simple_http_server.h"
#include "module_login/login_window.h"
#include "module_main_window/main_window.h"
#include "module_main_window/teacher_mainwindow.h"
#include "module_student_ui/student_mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    qDebug() << "[Main] QApplication created";
    
    qRegisterMetaType<QVideoFrame>("QVideoFrame");

    QFile styleFile(":/style/global_style.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString style = QString::fromUtf8(styleFile.readAll());
        app.setStyleSheet(style);
        qDebug() << "[Main] Global style loaded from resource";
    } else {
        qDebug() << "[Main] Failed to load global style from resource";
        app.setStyleSheet(
            "QHeaderView::section { text-align: center; }"
            "QTableWidget::item { text-align: center; }");
    }

    qDebug() << "[Main] Initializing database connection...";
    bool dbConnected = DbManager::getInstance().initConnection(
        DB_HOST, DB_NAME, DB_USER, DB_PWD, DB_PORT);
    qDebug() << "[Main] Database connection result:" << dbConnected;
    if (!dbConnected) {
        QMessageBox::warning(nullptr, "数据库连接失败",
            "无法连接到MySQL数据库，请检查：\n"
            "1. MySQL服务是否已启动\n"
            "2. MySQL Connector/ODBC是否已安装\n"
            "3. 数据库连接参数是否正确");
    }

    int result = 0;
    bool needRelogin = true;

    qDebug() << "[Main] Starting file server...";
    SimpleHttpServer fileServer;
    if (!fileServer.start(8080)) {
        qWarning() << "[Main] File server failed to start, recordings will use local paths only";
    } else {
        qDebug() << "[Main] File server running at" << fileServer.baseUrl();
    }

    qDebug() << "[Main] Entering login loop...";
    while (needRelogin) {
        qDebug() << "[Main] Creating LoginWindow...";
        needRelogin = false;

        LoginWindow loginWindow;
        qDebug() << "[Main] LoginWindow created, calling exec()...";
        if (loginWindow.exec() != QDialog::Accepted) {
            qDebug() << "[Main] Login dialog rejected, exiting...";
            break;
        }

        UserInfo loginUser = loginWindow.getLoginUser();
        qDebug() << "[Main] Login successful - user_id:" << loginUser.user_id 
                 << "username:" << loginUser.username 
                 << "role:" << static_cast<int>(loginUser.role)
                 << "isStudent:" << (loginUser.role == UserRole::Student);

        if (loginUser.role == UserRole::Student) {
            qDebug() << "[Main] Opening StudentMainWindow...";
            QMessageBox::information(nullptr, "登录成功", 
                QString("欢迎, %1!\n角色: 学生\n即将打开学生端界面").arg(loginUser.real_name));
            StudentMainWindow studentWindow;
            studentWindow.setUserInfo(loginUser);
            QObject::connect(&studentWindow, &StudentMainWindow::logoutRequested, [&]() {
                needRelogin = true;
                QApplication::quit();
            });
            studentWindow.show();
            qDebug() << "[Main] StudentMainWindow shown successfully";
            result = app.exec();
        } else if (loginUser.role == UserRole::Teacher) {
            qDebug() << "[Main] Opening TeacherMainWindow...";
            QMessageBox::information(nullptr, "登录成功", 
                QString("欢迎, %1!\n角色: 教师\n即将打开教师端界面").arg(loginUser.real_name));
            TeacherMainWindow teacherWindow;
            teacherWindow.setUserInfo(loginUser);
            QObject::connect(&teacherWindow, &TeacherMainWindow::logoutRequested, [&]() {
                needRelogin = true;
                QApplication::quit();
            });
            teacherWindow.show();
            qDebug() << "[Main] TeacherMainWindow shown successfully";
            result = app.exec();
        } else {
            qDebug() << "[Main] Opening MainWindow (teacher/admin)...";
            QMessageBox::information(nullptr, "登录成功", 
                QString("欢迎, %1!\n角色: %2\n即将打开教师/管理员端界面").arg(loginUser.real_name)
                .arg(loginUser.role == UserRole::Teacher ? "教师" : "管理员"));
            MainWindow mainWin;
            mainWin.setUserInfo(loginUser);
            QObject::connect(&mainWin, &MainWindow::logoutRequested, [&]() {
                needRelogin = true;
                QApplication::quit();
            });
            mainWin.show();
            result = app.exec();
        }
    }

    DbManager::getInstance().closeConnection();
    return result;
}