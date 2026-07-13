#include "dao_user.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>

bool DaoUser::login(const QString& username, const QString& password) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_user WHERE username = ? AND password = ? AND status = 1");
    query.addBindValue(username);
    query.addBindValue(password);
    if (query.exec() && query.next()) {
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
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO t_user (username, password, real_name, phone, role) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(username);
    query.addBindValue(password);
    query.addBindValue(real_name);
    query.addBindValue(phone);
    query.addBindValue(static_cast<int>(role));
    return query.exec();
}

UserInfo DaoUser::queryUserInfo(int user_id) {
    UserInfo info;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return info;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT user_id, username, real_name, phone, role, status "
                  "FROM t_user WHERE user_id = ?");
    query.addBindValue(user_id);
    if (query.exec() && query.next()) {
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
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return info;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT user_id, username, real_name, phone, role, status "
                  "FROM t_user WHERE username = ?");
    query.addBindValue(username);
    if (query.exec() && query.next()) {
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
