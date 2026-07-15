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

// ==================== 公共查重 ====================

bool DaoUser::checkUsernameExists(const QString& username) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_user WHERE username = ?");
    query.addBindValue(username);
    if (query.exec() && query.next()) {
        bool exists = query.value(0).toInt() > 0;
        query.finish();
        return exists;
    }
    query.finish();
    return false;
}

bool DaoUser::checkPhoneExists(const QString& phone) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_user WHERE phone = ?");
    query.addBindValue(phone);
    if (query.exec() && query.next()) {
        bool exists = query.value(0).toInt() > 0;
        query.finish();
        return exists;
    }
    query.finish();
    return false;
}

bool DaoUser::checkStudentIdExists(const QString& studentId) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_user WHERE student_id = ?");
    query.addBindValue(studentId);
    if (query.exec() && query.next()) {
        bool exists = query.value(0).toInt() > 0;
        query.finish();
        return exists;
    }
    query.finish();
    return false;
}

bool DaoUser::checkWorkIdExists(const QString& workId) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_user WHERE work_id = ?");
    query.addBindValue(workId);
    if (query.exec() && query.next()) {
        bool exists = query.value(0).toInt() > 0;
        query.finish();
        return exists;
    }
    query.finish();
    return false;
}

// ==================== 教师白名单 ====================

bool DaoUser::checkTeacherWhitelist(const QString& workId) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM teacher_whitelist WHERE work_id = ?");
    query.addBindValue(workId);
    if (query.exec() && query.next()) {
        bool exists = query.value(0).toInt() > 0;
        query.finish();
        return exists;
    }
    query.finish();
    return false;
}

TeacherWhitelistInfo DaoUser::getWhitelistInfo(const QString& workId) {
    TeacherWhitelistInfo info;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return info;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT id, work_id, department, subject, teacher_name, create_time "
                  "FROM teacher_whitelist WHERE work_id = ?");
    query.addBindValue(workId);
    if (query.exec() && query.next()) {
        info.id = query.value(0).toInt();
        info.work_id = query.value(1).toString();
        info.department = query.value(2).toString();
        info.subject = query.value(3).toString();
        info.teacher_name = query.value(4).toString();
        info.create_time = query.value(5).toString();
    }
    query.finish();
    return info;
}

// ==================== 注册（旧接口兼容） ====================

bool DaoUser::registerUser(const QString& username, const QString& password,
                           const QString& real_name, const QString& phone,
                           UserRole role) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO t_user (username, password, real_name, phone, role, status) "
                  "VALUES (?, ?, ?, ?, ?, 1)");
    query.addBindValue(username);
    query.addBindValue(password);
    query.addBindValue(real_name);
    query.addBindValue(phone);
    query.addBindValue(static_cast<int>(role));
    return query.exec();
}

// ==================== 新注册接口：学生 ====================

RegisterResult DaoUser::registerStudent(const QString& username, const QString& password,
                                        const QString& real_name, const QString& phone,
                                        const QString& studentId, const QString& className,
                                        const QString& enrollmentYear) {
    RegisterResult result{false, QString()};

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        result.message = "数据库连接失败";
        return result;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO t_user (username, password, real_name, phone, role, status, "
                  "student_id, class_name, enrollment_year) "
                  "VALUES (?, ?, ?, ?, 0, 1, ?, ?, ?)");
    query.addBindValue(username);
    query.addBindValue(password);
    query.addBindValue(real_name);
    query.addBindValue(phone);
    query.addBindValue(studentId);
    query.addBindValue(className);
    query.addBindValue(enrollmentYear);

    if (query.exec()) {
        result.success = true;
        result.message = "注册成功";
    } else {
        result.message = "写入数据库失败：" + query.lastError().text();
    }
    query.finish();
    return result;
}

// ==================== 新注册接口：教师 ====================

RegisterResult DaoUser::registerTeacher(const QString& username, const QString& password,
                                        const QString& real_name, const QString& phone,
                                        const QString& workId, const QString& department,
                                        const QString& subject) {
    RegisterResult result{false, QString()};

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        result.message = "数据库连接失败";
        return result;
    }

    QSqlQuery query(db);
    query.finish();
    // 教师 role=2, status=0 待审核
    query.prepare("INSERT INTO t_user (username, password, real_name, phone, role, status, "
                  "work_id, department, subject) "
                  "VALUES (?, ?, ?, ?, 2, 0, ?, ?, ?)");
    query.addBindValue(username);
    query.addBindValue(password);
    query.addBindValue(real_name);
    query.addBindValue(phone);
    query.addBindValue(workId);
    query.addBindValue(department);
    query.addBindValue(subject);

    if (query.exec()) {
        result.success = true;
        result.message = "注册成功";
    } else {
        result.message = "写入数据库失败：" + query.lastError().text();
    }
    query.finish();
    return result;
}

// ==================== 查询 ====================

UserInfo DaoUser::queryUserInfo(int user_id) {
    UserInfo info;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return info;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT user_id, username, real_name, phone, role, status, "
                  "student_id, class_name, enrollment_year, work_id, department, subject "
                  "FROM t_user WHERE user_id = ?");
    query.addBindValue(user_id);
    if (query.exec() && query.next()) {
        info.user_id = query.value(0).toInt();
        info.username = query.value(1).toString();
        info.real_name = query.value(2).toString();
        info.phone = query.value(3).toString();
        info.role = static_cast<UserRole>(query.value(4).toInt());
        info.status = query.value(5).toInt();
        info.student_id = query.value(6).toString();
        info.class_name = query.value(7).toString();
        info.enrollment_year = query.value(8).toString();
        info.work_id = query.value(9).toString();
        info.department = query.value(10).toString();
        info.subject = query.value(11).toString();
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
    query.prepare("SELECT user_id, username, real_name, phone, role, status, "
                  "student_id, class_name, enrollment_year, work_id, department, subject "
                  "FROM t_user WHERE username = ?");
    query.addBindValue(username);
    if (query.exec() && query.next()) {
        info.user_id = query.value(0).toInt();
        info.username = query.value(1).toString();
        info.real_name = query.value(2).toString();
        info.phone = query.value(3).toString();
        info.role = static_cast<UserRole>(query.value(4).toInt());
        info.status = query.value(5).toInt();
        info.student_id = query.value(6).toString();
        info.class_name = query.value(7).toString();
        info.enrollment_year = query.value(8).toString();
        info.work_id = query.value(9).toString();
        info.department = query.value(10).toString();
        info.subject = query.value(11).toString();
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
    query.prepare("SELECT user_id, username, real_name, phone, role, status, "
                  "student_id, class_name, enrollment_year, work_id, department, subject "
                  "FROM t_user ORDER BY user_id DESC");
    if (query.exec()) {
        while (query.next()) {
            UserInfo info;
            info.user_id = query.value(0).toInt();
            info.username = query.value(1).toString();
            info.real_name = query.value(2).toString();
            info.phone = query.value(3).toString();
            info.role = static_cast<UserRole>(query.value(4).toInt());
            info.status = query.value(5).toInt();
            info.student_id = query.value(6).toString();
            info.class_name = query.value(7).toString();
            info.enrollment_year = query.value(8).toString();
            info.work_id = query.value(9).toString();
            info.department = query.value(10).toString();
            info.subject = query.value(11).toString();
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
    query.prepare("SELECT user_id, username, real_name, phone, role, status, "
                  "student_id, class_name, enrollment_year, work_id, department, subject "
                  "FROM t_user WHERE role = ? ORDER BY user_id DESC");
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
            info.student_id = query.value(6).toString();
            info.class_name = query.value(7).toString();
            info.enrollment_year = query.value(8).toString();
            info.work_id = query.value(9).toString();
            info.department = query.value(10).toString();
            info.subject = query.value(11).toString();
            list.append(info);
        }
    }
    query.finish();
    return list;
}

// ==================== 修改用户状态 ====================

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

// ==================== 教师审核管理 ====================

QList<UserInfo> DaoUser::queryTeachersByStatus(int status) {
    QList<UserInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT user_id, username, real_name, phone, role, status "
                  "FROM t_user WHERE role = 2 AND status = ? ORDER BY user_id DESC");
    query.addBindValue(status);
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

bool DaoUser::approveTeacher(int user_id) {
    return updateUserStatus(user_id, 1);
}

bool DaoUser::rejectTeacher(int user_id) {
    return updateUserStatus(user_id, 2);  // status=2 表示驳回
}

// ==================== 白名单管理 ====================

QList<TeacherWhitelistInfo> DaoUser::queryAllWhitelist() {
    QList<TeacherWhitelistInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.exec("SELECT id, work_id, department, subject, teacher_name, create_time "
               "FROM teacher_whitelist ORDER BY id DESC");
    while (query.next()) {
        TeacherWhitelistInfo info;
        info.id = query.value(0).toInt();
        info.work_id = query.value(1).toString();
        info.department = query.value(2).toString();
        info.subject = query.value(3).toString();
        info.teacher_name = query.value(4).toString();
        info.create_time = query.value(5).toString();
        list.append(info);
    }
    query.finish();
    return list;
}

bool DaoUser::addToWhitelist(const QString& workId, const QString& department,
                              const QString& subject, const QString& teacherName) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO teacher_whitelist (work_id, department, subject, teacher_name) "
                  "VALUES (?, ?, ?, ?)");
    query.addBindValue(workId);
    query.addBindValue(department);
    query.addBindValue(subject);
    query.addBindValue(teacherName);
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoUser::removeFromWhitelist(const QString& workId) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("DELETE FROM teacher_whitelist WHERE work_id = ?");
    query.addBindValue(workId);
    bool ok = query.exec();
    query.finish();
    return ok;
}

// ==================== 个人中心 ====================

bool DaoUser::changePassword(int user_id, const QString& oldPassword, const QString& newPassword) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    // 验证原密码
    query.prepare("SELECT COUNT(*) FROM t_user WHERE user_id = ? AND password = ?");
    query.addBindValue(user_id);
    query.addBindValue(oldPassword);
    if (query.exec() && query.next() && query.value(0).toInt() == 1) {
        query.finish();
        // 更新密码
        query.prepare("UPDATE t_user SET password = ? WHERE user_id = ?");
        query.addBindValue(newPassword);
        query.addBindValue(user_id);
        bool ok = query.exec();
        query.finish();
        return ok;
    }
    query.finish();
    return false;
}

QList<CourseInfo> DaoUser::queryUserCourses(int user_id) {
    QList<CourseInfo> list;
    UserInfo user = queryUserInfo(user_id);
    if (user.user_id == 0) return list;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;

    QSqlQuery query(db);
    query.finish();

    if (user.role == UserRole::Teacher) {
        query.prepare("SELECT c.course_id, c.course_name, c.teacher_id, c.course_desc, "
                      "c.cover_img, c.video_path, c.price, c.total_hour, c.status "
                      "FROM t_course c WHERE c.teacher_id = ? ORDER BY c.course_id DESC");
        query.addBindValue(user_id);
    } else {
        query.prepare("SELECT c.course_id, c.course_name, c.teacher_id, c.course_desc, "
                      "c.cover_img, c.video_path, c.price, c.total_hour, c.status "
                      "FROM t_course c WHERE c.status = 1 ORDER BY c.course_id DESC");
    }

    if (query.exec()) {
        while (query.next()) {
            CourseInfo course;
            course.course_id = query.value(0).toInt();
            course.course_name = query.value(1).toString();
            course.teacher_id = query.value(2).toInt();
            course.course_desc = query.value(3).toString();
            course.cover_img = query.value(4).toString();
            course.video_path = query.value(5).toString();
            course.price = query.value(6).toDouble();
            course.total_hour = query.value(7).toInt();
            course.status = query.value(8).toInt();
            list.append(course);
        }
    }
    query.finish();
    return list;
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
