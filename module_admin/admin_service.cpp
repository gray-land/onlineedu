#include "admin_service.h"
#include "course_service.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

// 4.1 账号权限管理
QList<UserInfo> AdminService::getAllUsers() {
    DaoUser dao;
    return dao.queryAllUsers();
}

QList<UserInfo> AdminService::getStudents() {
    DaoUser dao;
    return dao.queryUsersByRole(UserRole::Student);
}

QList<UserInfo> AdminService::getTeachers() {
    DaoUser dao;
    return dao.queryUsersByRole(UserRole::Teacher);
}

bool AdminService::addUser(const QString& username, const QString& password,
                           const QString& real_name, const QString& phone, UserRole role) {
    DaoUser dao;
    return dao.registerUser(username, password, real_name, phone, role);
}

bool AdminService::deleteUser(int user_id) {
    DaoUser dao;
    return dao.deleteUser(user_id);
}

bool AdminService::disableUser(int user_id) {
    DaoUser dao;
    return dao.updateUserStatus(user_id, 0);
}

bool AdminService::enableUser(int user_id) {
    DaoUser dao;
    return dao.updateUserStatus(user_id, 1);
}

bool AdminService::resetUserPassword(int user_id, const QString& newPassword) {
    DaoUser dao;
    return dao.resetPassword(user_id, newPassword);
}

// 4.2 课程全局管理
QList<CourseInfo> AdminService::getAllCourses() {
    DaoCourse dao;
    return dao.queryCourseList();
}

QList<LiveStreamInfo> AdminService::getAllLiveStreams() {
    DaoLiveStream dao;
    QList<LiveStreamInfo> all;
    // query all live streams - use raw SQL since no dedicated method exists
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return all;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT live_id, course_id, teacher_id, stream_url, "
                  "start_time, end_time, viewer_count, status, duration "
                  "FROM live_stream ORDER BY start_time DESC");
    if (query.exec()) {
        while (query.next()) {
            LiveStreamInfo info;
            info.live_id = query.value(0).toInt();
            info.course_id = query.value(1).toInt();
            info.teacher_id = query.value(2).toInt();
            info.stream_url = query.value(3).toString();
            info.start_time = query.value(4).toString();
            info.end_time = query.value(5).toString();
            info.viewer_count = query.value(6).toInt();
            info.status = query.value(7).toInt();
            info.duration = query.value(8).toLongLong();
            all.append(info);
        }
    }
    query.finish();
    return all;
}

QList<RecordFileInfo> AdminService::getAllRecordFiles() {
    DaoRecordFile dao;
    return dao.queryAllRecords();
}

bool AdminService::approveCourse(int course_id) {
    CourseService service;
    return service.approveCourse(course_id);
}

bool AdminService::rejectCourse(int course_id) {
    CourseService service;
    return service.rejectCourse(course_id);
}

bool AdminService::deleteCourse(int course_id) {
    CourseService service;
    return service.deleteCourse(course_id);
}

// 4.3 内容风控管理
QList<DanmuInfo> AdminService::getAllDanmu(int limit) {
    DaoDanmu dao;
    return dao.queryAllDanmu(limit);
}

bool AdminService::deleteDanmu(int danmu_id) {
    DaoDanmu dao;
    return dao.deleteDanmu(danmu_id);
}

QList<SensitiveWordInfo> AdminService::getAllSensitiveWords() {
    DaoSensitiveWord dao;
    return dao.queryAllSensitiveWords();
}

bool AdminService::addSensitiveWord(const QString& word, int admin_id) {
    DaoSensitiveWord dao;
    return dao.addSensitiveWord(word, admin_id);
}

bool AdminService::removeSensitiveWord(int word_id) {
    DaoSensitiveWord dao;
    return dao.deleteSensitiveWord(word_id);
}

// 4.4 数据统计
PlatformStats AdminService::getPlatformStats() {
    DaoAdmin dao;
    return dao.getPlatformStats();
}

// 4.5 系统维护
QList<DbStorageInfo> AdminService::getDbStorageInfo() {
    DaoAdmin dao;
    return dao.getDbStorageInfo();
}
