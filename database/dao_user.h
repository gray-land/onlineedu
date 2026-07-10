#ifndef DAO_USER_H
#define DAO_USER_H

#include "global_def.h"
#include <QString>

class DaoUser {
public:
    bool login(const QString& username, const QString& password);
    bool registerUser(const QString& username, const QString& password,
                      const QString& real_name, const QString& phone,
                      UserRole role);
    UserInfo queryUserInfo(int user_id);
    UserInfo queryUserInfoByUsername(const QString& username);
};

#endif // DAO_USER_H
