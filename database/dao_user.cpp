#include "dao_user.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoUser::login(const QString& username, const QString& password) {
    QString user = DbManager::escapeString(username);
    QString pass = DbManager::escapeString(password);
    
    QString sql = QString("SELECT COUNT(*) FROM t_user WHERE username = '%1' AND password = '%2' AND status = 1")
                      .arg(user).arg(pass);
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        bool result = query.value(0).toInt() > 0;
        query.finish();
        return result;
    }
    query.finish();
    return false;
}

bool DaoUser::registerUser(const QString& username, const QString& password,
                           const QString& real_name, const QString& phone,
                           UserRole role) {
    QString user = DbManager::escapeString(username);
    QString pass = DbManager::escapeString(password);
    QString name = DbManager::escapeString(real_name);
    QString phoneNum = DbManager::escapeString(phone);
    
    QString sql = QString("INSERT INTO t_user (username, password, real_name, phone, role) "
                          "VALUES ('%1', '%2', '%3', '%4', %5)")
                      .arg(user)
                      .arg(pass)
                      .arg(name)
                      .arg(phoneNum)
                      .arg(static_cast<int>(role));
    return DbManager::execSQL(sql);
}

UserInfo DaoUser::queryUserInfo(int user_id) {
    UserInfo info;
    QString sql = QString("SELECT user_id, username, real_name, phone, role, status "
                          "FROM t_user WHERE user_id = %1").arg(user_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        info.user_id = query.value(0).toInt();
        info.username = query.value(1).toString();
        info.real_name = query.value(2).toString();
        info.phone = query.value(3).toString();
        info.role = static_cast<UserRole>(query.value(4).toInt());
        info.status = query.value(5).toInt();
    }
    query.finish();
    return info;
}

UserInfo DaoUser::queryUserInfoByUsername(const QString& username) {
    UserInfo info;
    QString user = DbManager::escapeString(username);
    QString sql = QString("SELECT user_id, username, real_name, phone, role, status "
                          "FROM t_user WHERE username = '%1'").arg(user);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        info.user_id = query.value(0).toInt();
        info.username = query.value(1).toString();
        info.real_name = query.value(2).toString();
        info.phone = query.value(3).toString();
        info.role = static_cast<UserRole>(query.value(4).toInt());
        info.status = query.value(5).toInt();
    }
    query.finish();
    return info;
}
