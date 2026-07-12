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
    int stu_id;
    QString file_path;
    QString submit_time;
    int score;
    QString comment;
};

struct NetPacket {
    MsgType msg_type;
    QString data;
    QString sender;
    QString receiver;
};

#endif // GLOBAL_DEF_H
