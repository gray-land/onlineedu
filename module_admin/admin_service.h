#ifndef ADMIN_SERVICE_H
#define ADMIN_SERVICE_H

#include "global_def.h"
#include "dao_user.h"
#include "dao_course.h"
#include "dao_danmu.h"
#include "dao_sensitive_word.h"
#include "dao_admin.h"
#include "dao_live_stream.h"
#include "dao_record_file.h"
#include "dao_homework.h"
#include <QString>
#include <QList>

class AdminService {
public:
    // 4.1 账号权限管理
    QList<UserInfo> getAllUsers();
    QList<UserInfo> getStudents();
    QList<UserInfo> getTeachers();
    bool addUser(const QString& username, const QString& password,
                 const QString& real_name, const QString& phone, UserRole role);
    bool deleteUser(int user_id);
    bool disableUser(int user_id);
    bool enableUser(int user_id);
    bool resetUserPassword(int user_id, const QString& newPassword);

    // 4.2 课程全局管理
    QList<CourseInfo> getAllCourses();
    QList<LiveStreamInfo> getAllLiveStreams();
    QList<RecordFileInfo> getAllRecordFiles();
    bool approveCourse(int course_id);
    bool rejectCourse(int course_id);
    bool deleteCourse(int course_id);

    // 4.3 内容风控管理
    QList<DanmuInfo> getAllDanmu(int limit = -1);
    bool deleteDanmu(int danmu_id);
    QList<SensitiveWordInfo> getAllSensitiveWords();
    bool addSensitiveWord(const QString& word, int admin_id);
    bool removeSensitiveWord(int word_id);

    // 4.4 数据统计
    PlatformStats getPlatformStats();

    // 4.5 系统维护
    QList<DbStorageInfo> getDbStorageInfo();
};

#endif // ADMIN_SERVICE_H
