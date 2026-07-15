#ifndef DAO_USER_H
#define DAO_USER_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoUser {
public:
    // 登录
    bool login(const QString& username, const QString& password);

    // 公共查重
    bool checkUsernameExists(const QString& username);
    bool checkPhoneExists(const QString& phone);
    bool checkStudentIdExists(const QString& studentId);
    bool checkWorkIdExists(const QString& workId);

    // 教师白名单
    bool checkTeacherWhitelist(const QString& workId);
    TeacherWhitelistInfo getWhitelistInfo(const QString& workId);

    // 注册（保持旧接口兼容，内部使用通用注册）
    bool registerUser(const QString& username, const QString& password,
                      const QString& real_name, const QString& phone,
                      UserRole role);

    // 新注册接口：学生
    RegisterResult registerStudent(const QString& username, const QString& password,
                                   const QString& real_name, const QString& phone,
                                   const QString& studentId, const QString& className,
                                   const QString& enrollmentYear);

    // 新注册接口：教师
    RegisterResult registerTeacher(const QString& username, const QString& password,
                                   const QString& real_name, const QString& phone,
                                   const QString& workId, const QString& department,
                                   const QString& subject);

    // 查询
    UserInfo queryUserInfo(int user_id);
    UserInfo queryUserInfoByUsername(const QString& username);
    QList<UserInfo> queryAllUsers();
    QList<UserInfo> queryUsersByRole(UserRole role);

    // 修改用户状态（管理员审核教师用）
    bool updateUserStatus(int user_id, int status);

    // 教师审核管理
    QList<UserInfo> queryTeachersByStatus(int status);
    bool approveTeacher(int user_id);
    bool rejectTeacher(int user_id);

    // 白名单管理
    QList<TeacherWhitelistInfo> queryAllWhitelist();
    bool addToWhitelist(const QString& workId, const QString& department,
                        const QString& subject, const QString& teacherName);
    bool removeFromWhitelist(const QString& workId);

    // 个人中心
    bool changePassword(int user_id, const QString& oldPassword, const QString& newPassword);
    QList<CourseInfo> queryUserCourses(int user_id);

    // 管理员功能
    bool resetPassword(int user_id, const QString& newPassword);
    bool deleteUser(int user_id);
    int countUsersByRole(UserRole role);
    int countAllUsers();
};

#endif // DAO_USER_H
