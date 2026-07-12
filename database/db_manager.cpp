#include "db_manager.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

QString DbManager::escapeString(const QString& str) {
    QString escaped = str;
    escaped.replace("'", "''");
    escaped.replace("\\", "\\\\");
    return escaped;
}

bool DbManager::executeUpdateLog() {
    qDebug() << "[DB] Executing update_log.sql...";
    QSqlDatabase db = QSqlDatabase::database();
    
    QStringList alters = {
        "ALTER TABLE t_homework ADD COLUMN allow_late TINYINT DEFAULT 0",
        "ALTER TABLE t_homework ADD COLUMN grade_mode TINYINT DEFAULT 0",
        "ALTER TABLE t_homework ADD COLUMN status TINYINT DEFAULT 0",
        "ALTER TABLE t_homework ADD COLUMN is_late TINYINT DEFAULT 0",
        "ALTER TABLE t_homework ADD COLUMN score_level VARCHAR(10)",
        "ALTER TABLE t_homework ADD COLUMN correct_time DATETIME",
        "ALTER TABLE t_homework ADD COLUMN create_time DATETIME DEFAULT CURRENT_TIMESTAMP",
        "ALTER TABLE t_homework ADD COLUMN update_time DATETIME DEFAULT CURRENT_TIMESTAMP"
    };
    
    for (const QString& sql : alters) {
        QSqlQuery query(db);
        bool ok = query.exec(sql);
        if (!ok) {
            qDebug() << "[DB] ALTER failed:" << sql.left(50) << "Error:" << query.lastError().text();
        } else {
            qDebug() << "[DB] ALTER success:" << sql.left(50);
        }
        query.finish();
    }
    
    QSqlQuery checkQuery(db);
    if (checkQuery.exec("DESCRIBE t_homework")) {
        qDebug() << "[DB] t_homework table structure:";
        while (checkQuery.next()) {
            qDebug() << "[DB]   " << checkQuery.value(0).toString() << " " << checkQuery.value(1).toString();
        }
    } else {
        qDebug() << "[DB] Failed to describe t_homework:" << checkQuery.lastError().text();
    }
    checkQuery.finish();
    
    qDebug() << "[DB] update_log.sql executed";
    return true;
}

bool DbManager::execSQL(const QString& sql) {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    bool result = query.exec(sql);
    if (!result) {
        qDebug() << "[DB] SQL failed:" << sql.left(100) << "Error:" << query.lastError().text();
    }
    query.finish();
    return result;
}

QSqlQuery DbManager::execSQLWithResult(const QString& sql) {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    if (!query.exec(sql)) {
        qDebug() << "[DB] SQL failed:" << sql.left(100) << "Error:" << query.lastError().text();
    }
    return query;
}

QVariant DbManager::getLastInsertId() {
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery query(db);
    if (query.exec("SELECT LAST_INSERT_ID()")) {
        if (query.next()) {
            QVariant id = query.value(0);
            query.finish();
            return id;
        }
    }
    query.finish();
    return QVariant();
}

DbManager::DbManager() : m_connected(false) {
}

DbManager::~DbManager() {
    closeConnection();
}

DbManager& DbManager::getInstance() {
    static DbManager instance;
    return instance;
}

bool DbManager::initConnection(const QString& host, const QString& dbName,
                               const QString& user, const QString& password,
                               int port) {
    qDebug() << "Available Qt SQL drivers:" << QSqlDatabase::drivers();

    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        QSqlDatabase db = QSqlDatabase::database(QSqlDatabase::defaultConnection);
        if (db.isOpen()) {
            m_connected = true;
            return true;
        }
    }

    QStringList driverNames = {
        "MySQL ODBC 9.7 Unicode Driver",
        "MySQL ODBC 9.7 ANSI Driver",
        "MySQL ODBC 8.4 Unicode Driver",
        "MySQL ODBC 8.0 Unicode Driver",
        "MySQL ODBC 8.0 ANSI Driver",
        "MySQL ODBC 5.3 Unicode Driver",
        "MySQL ODBC 5.3 ANSI Driver",
        "MySQL ODBC 5.2 Unicode Driver",
        "MySQL ODBC 5.2 ANSI Driver",
        "MySQL ODBC 5.1 Unicode Driver",
        "MySQL ODBC 5.1 ANSI Driver",
        "MySQL ODBC 3.51 Driver",
        "MySQL",
    };

    for (const QString& driver : driverNames) {
        if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
            QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
        }

        QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
        QString dsn = QString("DRIVER={%1};SERVER=%2;DATABASE=%3;UID=%4;PWD=%5;PORT=%6;")
                          .arg(driver).arg(host).arg(dbName).arg(user).arg(password).arg(port);
        db.setDatabaseName(dsn);

        qDebug() << "Trying ODBC driver:" << driver;

        if (db.open()) {
            m_connected = true;
            qDebug() << "Database connected successfully via ODBC with driver:" << driver;
            executeUpdateLog();
            return true;
        }

        qWarning() << "Failed to connect with driver" << driver << ":" << db.lastError().text();
    }

    m_connected = false;
    qWarning() << "All ODBC drivers failed. Please install MySQL Connector/ODBC from MySQL website.";
    return false;
}

void DbManager::closeConnection() {
    if (QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        QSqlDatabase db = QSqlDatabase::database(QSqlDatabase::defaultConnection);
        db.close();
        QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
    }
    m_connected = false;
}

bool DbManager::beginTransaction() {
    QSqlDatabase db = QSqlDatabase::database();
    return db.transaction();
}

bool DbManager::commitTransaction() {
    QSqlDatabase db = QSqlDatabase::database();
    return db.commit();
}

bool DbManager::rollbackTransaction() {
    QSqlDatabase db = QSqlDatabase::database();
    return db.rollback();
}

bool DbManager::isConnected() const {
    return m_connected;
}
