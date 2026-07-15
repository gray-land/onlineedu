#ifndef GLOBAL_DEF_H
#define GLOBAL_DEF_H

#include <QString>

enum class UserRole {
    Student = 0,
    Admin = 1,
    Teacher = 2
};

enum class MsgType {
    Danmu,
    PushStream,
    HomeworkNotify
};

struct UserInfo {
    int user_id;
    QString username;
    QString real_name;
    QString phone;
    UserRole role;
    int status;
    // 扩展字段（个人中心使用）
    QString student_id;       // 学号
    QString class_name;       // 班级
    QString enrollment_year;  // 入学年份
    QString work_id;          // 教师工号
    QString department;       // 院系
    QString subject;          // 授课科目
};

struct CourseInfo {
    int course_id;
    QString course_name;
    int teacher_id;
    QString teacher_name;
    QString course_desc;
    QString cover_img;
    QString video_path;
    QString schedule_time;
    double price;
    int total_hour;
    int status;
};

struct HomeworkInfo {
    int hw_id;
    int course_id;
    int tea_id;
    QString hw_title;
    QString hw_content;
    QString deadline;
    int allow_late;
    int correct_type;
    int is_cancel;
    int status;
    QString create_time;
    QString update_time;
    QString course_name;
};

struct HomeworkSubmitInfo {
    int submit_id;
    int homework_id;
    int stu_id;
    QString content;
    int version;
    int is_late;
    int score;
    QString level;
    QString teacher_comment;
    QString submit_time;
    QString correct_time;
    int status;
    QString stu_name;
    QString hw_title;
    QString deadline;
    QString course_name;
};

struct HomeworkFileInfo {
    int file_id;
    int hw_id;
    int submit_id;
    QString file_name;
    QString file_path;
    qint64 file_size;
    QString file_type;
    QString upload_time;
    int uploader_id;
    int uploader_type;
    int is_correction;
};

struct OperationLog {
    int log_id;
    int user_id;
    QString user_name;
    int user_role;
    QString operation_type;
    QString operation_target;
    int target_id;
    QString operation_detail;
    QString operation_time;
    QString ip_address;
};

enum class HomeworkStatus {
    Pending = 0,
    Published = 1,
    Withdrawn = 2,
    Archived = 3
};

enum class CorrectType {
    Manual = 0,
    AutoArchive = 1
};

enum class SubmitStatus {
    Unsubmitted = 0,
    Submitted = 1,
    Corrected = 2
};

struct NetPacket {
    MsgType msg_type;
    QString sender;
    QString receiver;
    QString data;
    int course_id;
    QString file_path;
    qint64 file_size;
    qint64 duration;
    QString create_time;
};

struct RecordFileInfo {
    int record_id;
    int course_id;
    QString file_path;
    qint64 file_size;
    qint64 duration;
    QString create_time;
};

struct LiveStreamInfo {
    int live_id;
    int course_id;
    int teacher_id;
    QString stream_url;
    QString start_time;
    QString end_time;
    int viewer_count;
    int status;
    qint64 duration;
};

struct TeacherWhitelistInfo {
    int id;
    QString work_id;
    QString department;
    QString subject;
    QString teacher_name;
    QString create_time;
};

struct DanmuInfo {
    int danmu_id;
    int course_id;
    int user_id;
    QString content;
    QString send_time;
    QString username;
};

struct RegisterResult {
    bool success;
    QString message;
};

enum class RegisterRole {
    Student = 0,
    Teacher = 2
};

// 课程班级
struct CourseClassInfo {
    int class_id;
    int course_id;
    int teacher_id;
    QString class_name;
    QString invite_code;   // 邀请码（纯数字）
    int student_count;      // 已加入人数
    QString create_time;
};

// 学生选课记录
struct EnrollmentInfo {
    int enroll_id;
    int class_id;
    int course_id;
    int student_id;
    QString enroll_time;
    QString course_name;    // 联表查询用
    QString teacher_name;
    QString class_name;
};

#endif // GLOBAL_DEF_H
