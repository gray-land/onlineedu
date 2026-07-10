#include "db_manager.h"
#include <QSqlDatabase>
#include <QSqlError>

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
    QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName(host);
    db.setDatabaseName(dbName);
    db.setUserName(user);
    db.setPassword(password);
    db.setPort(port);

    if (db.open()) {
        m_connected = true;
        return true;
    }
    m_connected = false;
    return false;
}

void DbManager::closeConnection() {
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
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
