#ifndef DAO_USER_H
#define DAO_USER_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoUser {
public:
    bool login(const QString& username, const QString& password);
    bool registerUser(const QString& username, const QString& password,
                      const QString& real_name, const QString& phone,
                      UserRole role);
    UserInfo queryUserInfo(int user_id);
    UserInfo queryUserInfoByUsername(const QString& username);

    // Admin: user management
    QList<UserInfo> queryAllUsers();
    QList<UserInfo> queryUsersByRole(UserRole role);
    bool updateUserStatus(int user_id, int status);
    bool resetPassword(int user_id, const QString& newPassword);
    bool deleteUser(int user_id);
    int countUsersByRole(UserRole role);
    int countAllUsers();
};

#endif // DAO_USER_H
