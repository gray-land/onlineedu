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
};

struct CourseInfo {
    int course_id;
    QString course_name;
    int teacher_id;
    QString course_desc;
    QString cover_img;
    QString video_path;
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
    int grade_mode;
    int status;
    int stu_id;
    QString submit_time;
    int is_late;
    int score;
    QString score_level;
    QString comment;
    QString correct_time;
    QString create_time;
    QString update_time;
};

struct HomeworkFileInfo {
    int file_id;
    int hw_id;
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

enum class GradeMode {
    Manual = 0,
    AutoArchive = 1
};

struct NetPacket {
    MsgType msg_type;
    QString data;
    QString sender;
    QString receiver;
};

#endif // GLOBAL_DEF_H
