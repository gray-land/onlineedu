#include "db_task.h"
#include <QVariant>

DbTask::DbTask(TaskType type) : type_(type) {}

void DbTask::run() {
    switch (type_) {
    case TaskType::Login: {
        DaoUser dao;
        if (dao.login(username_, password_)) {
            auto user = dao.queryUserInfoByUsername(username_);
            if (login_cb_) login_cb_(true, user);
        } else {
            if (login_cb_) login_cb_(false, UserInfo{});
        }
        break;
    }
    case TaskType::QueryUserInfo: {
        DaoUser dao;
        auto user = dao.queryUserInfo(user_id_);
        if (user.user_id != 0) {
            if (user_info_cb_) user_info_cb_(true, user);
        } else {
            if (user_info_cb_) user_info_cb_(false, UserInfo{});
        }
        break;
    }
    case TaskType::QueryUserInfoByUsername: {
        DaoUser dao;
        auto user = dao.queryUserInfoByUsername(username_);
        if (user.user_id != 0) {
            if (user_info_cb_) user_info_cb_(true, user);
        } else {
            if (user_info_cb_) user_info_cb_(false, UserInfo{});
        }
        break;
    }
    case TaskType::RegisterUser: {
        DaoUser dao;
        bool success = dao.registerUser(username_, password_, real_name_, phone_, role_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::QueryCourseList: {
        DaoCourse dao;
        auto courses = dao.queryCourseList();
        if (course_list_cb_) course_list_cb_(true, courses);
        break;
    }
    case TaskType::QueryCourseByTeacher: {
        DaoCourse dao;
        auto courses = dao.queryCourseByTeacher(teacher_id_);
        if (course_list_cb_) course_list_cb_(true, courses);
        break;
    }
    case TaskType::QueryApprovedCourses: {
        DaoCourse dao;
        auto courses = dao.queryApprovedCourses();
        if (course_list_cb_) course_list_cb_(true, courses);
        break;
    }
    case TaskType::QueryCourseById: {
        DaoCourse dao;
        auto course = dao.queryCourseById(course_id_);
        if (course.course_id != 0) {
            if (course_info_cb_) course_info_cb_(true, course);
        } else {
            if (course_info_cb_) course_info_cb_(false, CourseInfo{});
        }
        break;
    }
    case TaskType::AddCourse: {
        DaoCourse dao;
        bool success = dao.addCourse(course_info_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::UpdateCourse: {
        DaoCourse dao;
        bool success = dao.updateCourse(course_info_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::DeleteCourse: {
        DaoCourse dao;
        bool success = dao.deleteCourse(course_id_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::UpdateCourseStatus: {
        DaoCourse dao;
        bool success = dao.updateCourseStatus(course_id_, status_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::QueryHomeworkList: {
        DaoHomework dao;
        auto homeworks = dao.queryStudentAvailableHomework(user_id_);
        if (homework_list_cb_) homework_list_cb_(true, homeworks);
        break;
    }
    case TaskType::QueryHomeworkById: {
        DaoHomework dao;
        auto homework = dao.queryHomeworkById(homework_id_);
        if (homework.hw_id != 0) {
            if (homework_info_cb_) homework_info_cb_(true, homework);
        } else {
            if (homework_info_cb_) homework_info_cb_(false, HomeworkInfo{});
        }
        break;
    }
    case TaskType::SubmitHomework: {
        DaoHomeworkSubmit dao;
        QVariant result = dao.submitHomework(submit_info_);
        bool success = result.isValid() && result.toInt() > 0;
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::CorrectHomework: {
        DaoHomeworkSubmit dao;
        bool success = dao.gradeHomework(homework_id_, score_, comment_);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    case TaskType::QueryDanmuList: {
        DaoDanmu dao;
        auto danmus = dao.queryDanmuList(course_id_);
        if (danmu_list_cb_) danmu_list_cb_(true, danmus);
        break;
    }
    case TaskType::AddDanmu: {
        DaoDanmu dao;
        bool success = dao.saveDanmu(danmu_info_.course_id, danmu_info_.user_id, danmu_info_.content);
        if (bool_cb_) bool_cb_(success);
        break;
    }
    }
}

TaskPtr DbTask::createLoginTask(const QString& username, const QString& password, const LoginCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::Login);
    task->username_ = username;
    task->password_ = password;
    task->login_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryUserInfoTask(int user_id, const UserInfoCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryUserInfo);
    task->user_id_ = user_id;
    task->user_info_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryUserInfoByUsernameTask(const QString& username, const UserInfoCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryUserInfoByUsername);
    task->username_ = username;
    task->user_info_cb_ = cb;
    return task;
}

TaskPtr DbTask::createRegisterTask(const QString& username, const QString& password,
                                    const QString& real_name, const QString& phone,
                                    UserRole role, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::RegisterUser);
    task->username_ = username;
    task->password_ = password;
    task->real_name_ = real_name;
    task->phone_ = phone;
    task->role_ = role;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryCourseListTask(const CourseListCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryCourseList);
    task->course_list_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryCourseByTeacherTask(int teacher_id, const CourseListCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryCourseByTeacher);
    task->teacher_id_ = teacher_id;
    task->course_list_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryApprovedCoursesTask(const CourseListCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryApprovedCourses);
    task->course_list_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryCourseByIdTask(int course_id, const CourseInfoCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryCourseById);
    task->course_id_ = course_id;
    task->course_info_cb_ = cb;
    return task;
}

TaskPtr DbTask::createAddCourseTask(const CourseInfo& course, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::AddCourse);
    task->course_info_ = course;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr DbTask::createUpdateCourseTask(const CourseInfo& course, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::UpdateCourse);
    task->course_info_ = course;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr DbTask::createDeleteCourseTask(int course_id, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::DeleteCourse);
    task->course_id_ = course_id;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr DbTask::createUpdateCourseStatusTask(int course_id, int status, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::UpdateCourseStatus);
    task->course_id_ = course_id;
    task->status_ = status;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryHomeworkListTask(int student_id, const HomeworkListCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryHomeworkList);
    task->user_id_ = student_id;
    task->homework_list_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryHomeworkByIdTask(int homework_id, const HomeworkInfoCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryHomeworkById);
    task->homework_id_ = homework_id;
    task->homework_info_cb_ = cb;
    return task;
}

TaskPtr DbTask::createSubmitHomeworkTask(const HomeworkSubmitInfo& submit, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::SubmitHomework);
    task->submit_info_ = submit;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr DbTask::createCorrectHomeworkTask(int homework_id, int score, const QString& comment, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::CorrectHomework);
    task->homework_id_ = homework_id;
    task->score_ = score;
    task->comment_ = comment;
    task->bool_cb_ = cb;
    return task;
}

TaskPtr DbTask::createQueryDanmuListTask(int course_id, const DanmuListCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::QueryDanmuList);
    task->course_id_ = course_id;
    task->danmu_list_cb_ = cb;
    return task;
}

TaskPtr DbTask::createAddDanmuTask(const DanmuInfo& danmu, const BoolCallback& cb) {
    auto task = std::make_unique<DbTask>(TaskType::AddDanmu);
    task->danmu_info_ = danmu;
    task->bool_cb_ = cb;
    return task;
}