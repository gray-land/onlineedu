#include <QApplication>
#include <QMessageBox>
#include "db_manager.h"
#include "global_def.h"
#include "module_login/login_window.h"
#include "module_main_window/main_window.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    bool dbConnected = DbManager::getInstance().initConnection(
        "192.168.18.179", "onlineedu", "user", "1", 3306);
    if (!dbConnected) {
        QMessageBox::warning(nullptr, "数据库连接失败", 
            "无法连接到MySQL数据库，请检查：\n"
            "1. MySQL服务是否已启动\n"
            "2. MySQL Connector/ODBC是否已安装\n"
            "3. 数据库连接参数是否正确");
    }

    int result = 0;
    bool needRelogin = true;

    while (needRelogin) {
        needRelogin = false;

        LoginWindow loginWindow;
        if (loginWindow.exec() != QDialog::Accepted) {
            break;
        }

        UserInfo loginUser = loginWindow.getLoginUser();

        MainWindow mainWin;
        mainWin.setUserInfo(loginUser);
        mainWin.show();
        result = app.exec();
    }

    DbManager::getInstance().closeConnection();

    return result;
}
