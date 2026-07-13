#ifndef LOGIN_VERIFY_H
#define LOGIN_VERIFY_H

#include "global_def.h"
#include <QString>

class LoginVerify {
public:
    static QString toMd5(const QString& str);
    static bool verify(const QString& username, const QString& password, UserRole role, UserInfo& userInfo);
};

#endif // LOGIN_VERIFY_H
