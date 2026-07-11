#ifndef DB_MANAGER_H
#define DB_MANAGER_H

#include "db_config.h"

#include <QString>

class DbManager {
public:
    static DbManager& getInstance();
    bool initConnection(const QString& host, const QString& dbName,
                        const QString& user, const QString& password,
                        int port = 3306);
    void closeConnection();
    bool beginTransaction();
    bool commitTransaction();
    bool rollbackTransaction();
    bool isConnected() const;

private:
    DbManager();
    ~DbManager();
    DbManager(const DbManager&) = delete;
    DbManager& operator=(const DbManager&) = delete;

    bool m_connected;
};

#endif // DB_MANAGER_H
