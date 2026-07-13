#pragma once

#include "task_base.h"
#include "global_def.h"
#include "dao_user.h"
#include "dao_course.h"
#include "dao_homework.h"
#include "dao_danmu.h"

#include <QString>
#include <QList>
#include <functional>

class DbTask : public TaskBase {
public:
    using LoginCallback = std::function<void(bool success, const UserInfo& user)>;
    using UserInfoCallback = std::function<void(bool success, const UserInfo& user)>;
    using CourseListCallback = std::function<void(bool success, const QList<CourseInfo>& courses)>;
    using CourseInfoCallback = std::function<void(bool success, const CourseInfo& course)>;
    using BoolCallback = std::function<void(bool success)>;
    using HomeworkListCallback = std::function<void(bool success, const QList<HomeworkInfo>& homeworks)>;
    using HomeworkInfoCallback = std::function<void(bool success, const HomeworkInfo& homework)>;
    using DanmuListCallback = std::function<void(bool success, const QList<DanmuInfo>& danmus)>;

    enum class TaskType {
        Login,
        QueryUserInfo,
        QueryUserInfoByUsername,
        RegisterUser,
        QueryCourseList,
        QueryCourseByTeacher,
        QueryApprovedCourses,
        QueryCourseById,
        AddCourse,
        UpdateCourse,
        DeleteCourse,
        UpdateCourseStatus,
        QueryHomeworkList,
        QueryHomeworkById,
        SubmitHomework,
        CorrectHomework,
        QueryDanmuList,
        AddDanmu
    };

    DbTask(TaskType type);

    void run() override;

    static TaskPtr createLoginTask(const QString& username, const QString& password, const LoginCallback& cb);
    static TaskPtr createQueryUserInfoTask(int user_id, const UserInfoCallback& cb);
    static TaskPtr createQueryUserInfoByUsernameTask(const QString& username, const UserInfoCallback& cb);
    static TaskPtr createRegisterTask(const QString& username, const QString& password,
                                      const QString& real_name, const QString& phone,
                                      UserRole role, const BoolCallback& cb);
    static TaskPtr createQueryCourseListTask(const CourseListCallback& cb);
    static TaskPtr createQueryCourseByTeacherTask(int teacher_id, const CourseListCallback& cb);
    static TaskPtr createQueryApprovedCoursesTask(const CourseListCallback& cb);
    static TaskPtr createQueryCourseByIdTask(int course_id, const CourseInfoCallback& cb);
    static TaskPtr createAddCourseTask(const CourseInfo& course, const BoolCallback& cb);
    static TaskPtr createUpdateCourseTask(const CourseInfo& course, const BoolCallback& cb);
    static TaskPtr createDeleteCourseTask(int course_id, const BoolCallback& cb);
    static TaskPtr createUpdateCourseStatusTask(int course_id, int status, const BoolCallback& cb);
    static TaskPtr createQueryHomeworkListTask(int student_id, const HomeworkListCallback& cb);
    static TaskPtr createQueryHomeworkByIdTask(int homework_id, const HomeworkInfoCallback& cb);
    static TaskPtr createSubmitHomeworkTask(const HomeworkSubmitInfo& submit, const BoolCallback& cb);
    static TaskPtr createCorrectHomeworkTask(int homework_id, int score, const QString& comment, const BoolCallback& cb);
    static TaskPtr createQueryDanmuListTask(int course_id, const DanmuListCallback& cb);
    static TaskPtr createAddDanmuTask(const DanmuInfo& danmu, const BoolCallback& cb);

private:
    TaskType type_;

    QString username_;
    QString password_;
    QString real_name_;
    QString phone_;
    UserRole role_;
    int user_id_;
    int teacher_id_;
    int course_id_;
    int homework_id_;
    int score_;
    int status_;
    QString comment_;
    CourseInfo course_info_;
    HomeworkInfo homework_info_;
    HomeworkSubmitInfo submit_info_;
    DanmuInfo danmu_info_;

    LoginCallback login_cb_;
    UserInfoCallback user_info_cb_;
    CourseListCallback course_list_cb_;
    CourseInfoCallback course_info_cb_;
    BoolCallback bool_cb_;
    HomeworkListCallback homework_list_cb_;
    HomeworkInfoCallback homework_info_cb_;
    DanmuListCallback danmu_list_cb_;
};