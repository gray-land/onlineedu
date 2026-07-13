#include "dao_user.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>
#include <QCryptographicHash>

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

QList<UserInfo> DaoUser::queryAllUsers() {
    QList<UserInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT user_id, username, real_name, phone, role, status "
                  "FROM t_user ORDER BY user_id");
    if (query.exec()) {
        while (query.next()) {
            UserInfo info;
            info.user_id = query.value(0).toInt();
            info.username = query.value(1).toString();
            info.real_name = query.value(2).toString();
            info.phone = query.value(3).toString();
            info.role = static_cast<UserRole>(query.value(4).toInt());
            info.status = query.value(5).toInt();
            list.append(info);
        }
    }
    query.finish();
    return list;
}

QList<UserInfo> DaoUser::queryUsersByRole(UserRole role) {
    QList<UserInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT user_id, username, real_name, phone, role, status "
                  "FROM t_user WHERE role = ? ORDER BY user_id");
    query.addBindValue(static_cast<int>(role));
    if (query.exec()) {
        while (query.next()) {
            UserInfo info;
            info.user_id = query.value(0).toInt();
            info.username = query.value(1).toString();
            info.real_name = query.value(2).toString();
            info.phone = query.value(3).toString();
            info.role = static_cast<UserRole>(query.value(4).toInt());
            info.status = query.value(5).toInt();
            list.append(info);
        }
    }
    query.finish();
    return list;
}

bool DaoUser::updateUserStatus(int user_id, int status) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_user SET status = ? WHERE user_id = ?");
    query.addBindValue(status);
    query.addBindValue(user_id);
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoUser::resetPassword(int user_id, const QString& newPassword) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    QString hashed = QString(QCryptographicHash::hash(newPassword.toUtf8(), QCryptographicHash::Md5).toHex());
    query.prepare("UPDATE t_user SET password = ? WHERE user_id = ?");
    query.addBindValue(hashed);
    query.addBindValue(user_id);
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoUser::deleteUser(int user_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;

    db.transaction();
    QSqlQuery query(db);

    // Delete child records first to satisfy FK constraints
    query.finish();
    query.prepare("DELETE FROM t_danmu WHERE user_id = ?");
    query.addBindValue(user_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM t_student_course WHERE stu_id = ?");
    query.addBindValue(user_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM t_homework_submit WHERE stu_id = ?");
    query.addBindValue(user_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM t_operation_log WHERE user_id = ?");
    query.addBindValue(user_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM t_sensitive_word WHERE created_by = ?");
    query.addBindValue(user_id);
    query.exec();

    // Finally delete the user
    query.finish();
    query.prepare("DELETE FROM t_user WHERE user_id = ?");
    query.addBindValue(user_id);
    bool ok = query.exec();
    query.finish();

    if (ok) {
        db.commit();
    } else {
        db.rollback();
    }
    return ok;
}

int DaoUser::countUsersByRole(UserRole role) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_user WHERE role = ?");
    query.addBindValue(static_cast<int>(role));
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

int DaoUser::countAllUsers() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_user");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}
