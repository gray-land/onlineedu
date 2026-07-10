#include "login_verify.h"
#include <QCryptographicHash>
#include "dao_user.h"

QString LoginVerify::toMd5(const QString& str) {
    QByteArray data = QCryptographicHash::hash(str.toUtf8(), QCryptographicHash::Md5);
    return data.toHex();
}

bool LoginVerify::verify(const QString& username, const QString& password, UserRole role, UserInfo& userInfo) {
    QString md5Password = toMd5(password);
    DaoUser dao;
    
    if (!dao.login(username, md5Password)) {
        return false;
    }
    
    userInfo = dao.queryUserInfoByUsername(username);
    
    if (userInfo.user_id == 0) {
        return false;
    }
    
    if (userInfo.role != role) {
        return false;
    }
    
    return true;
}
