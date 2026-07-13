#include "login_verify.h"
#include <QCryptographicHash>
#include <QMessageBox>
#include "dao_user.h"

QString LoginVerify::toMd5(const QString& str) {
    QByteArray data = QCryptographicHash::hash(str.toUtf8(), QCryptographicHash::Md5);
    return data.toHex();
}

bool LoginVerify::verify(const QString& username, const QString& password, UserRole role, UserInfo& userInfo) {
    QString md5Password = toMd5(password);
    DaoUser dao;
    
    if (!dao.login(username, md5Password)) {
        QMessageBox::information(nullptr, "登录调试", "用户名或密码错误");
        return false;
    }
    
    userInfo = dao.queryUserInfoByUsername(username);
    
    if (userInfo.user_id == 0) {
        QMessageBox::information(nullptr, "登录调试", "用户信息查询失败");
        return false;
    }
    
    QString roleStr = role == UserRole::Student ? "学生(0)" : (role == UserRole::Teacher ? "教师(2)" : "管理员(1)");
    QString dbRoleStr = userInfo.role == UserRole::Student ? "学生(0)" : (userInfo.role == UserRole::Teacher ? "教师(2)" : "管理员(1)");
    
    QMessageBox::information(nullptr, "登录调试", 
        QString("输入角色: %1\n数据库角色: %2\n匹配结果: %3")
        .arg(roleStr).arg(dbRoleStr).arg(userInfo.role == role ? "成功" : "失败"));
    
    if (userInfo.role != role) {
        return false;
    }
    
    return true;
}
