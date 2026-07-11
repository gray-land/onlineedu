bool dbConnected = DbManager::getInstance().initConnection(
        "192.168.18.179", "onlineedu", "user", "1", 3306);
    if (!dbConnected) {
        QMessageBox::warning(nullptr, "数据库连接失败",
            "无法连接到MySQL数据库，请检查：\n"
            "1. MySQL服务是否已启动\n"
            "2. MySQL Connector/ODBC是否已安装\n"
            "3. 数据库连接参数是否正确");
    }