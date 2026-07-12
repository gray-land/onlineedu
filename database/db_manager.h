#ifndef DB_MANAGER_H
#define DB_MANAGER_H

#include "db_config.h"

#include <QString>
#include <QSqlQuery>
#include <QVariant>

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

    static QString escapeString(const QString& str);
    static bool execSQL(const QString& sql);
    static QSqlQuery execSQLWithResult(const QString& sql);
    static QVariant getLastInsertId();
    static bool executeUpdateLog();

private:
    DbManager();
    ~DbManager();
    DbManager(const DbManager&) = delete;
    DbManager& operator=(const DbManager&) = delete;

    bool m_connected;
};

#endif // DB_MANAGER_H
