#include <QApplication>
#include <QWidget>
#include <QMessageBox>
#include "db_manager.h"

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

    QWidget window;
    window.setWindowTitle("OnlineEduPlatform");
    window.resize(800, 600);
    window.show();

    int result = app.exec();

    DbManager::getInstance().closeConnection();

    return result;
}
