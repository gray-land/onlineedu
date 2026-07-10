#include <QApplication>
#include <QWidget>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QLabel>
#include "db_manager.h"
#include "login_window.h"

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

    QWidget window;
    window.setWindowTitle("在线教育平台");
    window.resize(800, 600);

    QVBoxLayout *layout = new QVBoxLayout(&window);
    QString roleText;
    if (loginUser.role == UserRole::Teacher) {
        roleText = "教师";
    } else if (loginUser.role == UserRole::Admin) {
        roleText = "管理员";
    } else {
        roleText = "学生";
    }
    QLabel *label = new QLabel(QString("欢迎, %1 (%2)").arg(loginUser.real_name).arg(roleText));
    layout->addWidget(label);

    window.show();

    int result = app.exec();

    DbManager::getInstance().closeConnection();

    return result;
}
