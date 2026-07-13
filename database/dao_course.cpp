#include "dao_course.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoCourse::addCourse(const CourseInfo& course) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO t_course (course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status) "
                  "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");
    query.addBindValue(course.course_name);
    query.addBindValue(course.teacher_id);
    query.addBindValue(course.course_desc);
    query.addBindValue(course.cover_img);
    query.addBindValue(course.video_path);
    query.addBindValue(course.price);
    query.addBindValue(course.total_hour);
    query.addBindValue(course.status);
    return query.exec();
}

QList<CourseInfo> DaoCourse::queryCourseList() {
    QList<CourseInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return list;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT course_id, course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status FROM t_course");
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

QList<CourseInfo> DaoCourse::queryCourseByTeacher(int teacher_id) {
    QList<CourseInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return list;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT course_id, course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status "
                  "FROM t_course WHERE teacher_id = ?");
    query.addBindValue(teacher_id);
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

CourseInfo DaoCourse::queryCourseById(int course_id) {
    CourseInfo course;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return course;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT course_id, course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status "
                  "FROM t_course WHERE course_id = ?");
    query.addBindValue(course_id);
    if (query.exec() && query.next()) {
        course.course_id = query.value(0).toInt();
        course.course_name = query.value(1).toString();
        course.teacher_id = query.value(2).toInt();
        course.course_desc = query.value(3).toString();
        course.cover_img = query.value(4).toString();
        course.video_path = query.value(5).toString();
        course.price = query.value(6).toDouble();
        course.total_hour = query.value(7).toInt();
        course.status = query.value(8).toInt();
    }
    query.finish();
    return course;
}

bool DaoCourse::bindTeacher(int course_id, int teacher_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_course SET teacher_id = ? WHERE course_id = ?");
    query.addBindValue(teacher_id);
    query.addBindValue(course_id);
    return query.exec();
}

bool DaoCourse::updateCourse(const CourseInfo& course) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_course SET course_name = ?, course_desc = ?, "
                  "cover_img = ?, video_path = ?, price = ?, total_hour = ?, status = ? "
                  "WHERE course_id = ?");
    query.addBindValue(course.course_name);
    query.addBindValue(course.course_desc);
    query.addBindValue(course.cover_img);
    query.addBindValue(course.video_path);
    query.addBindValue(course.price);
    query.addBindValue(course.total_hour);
    query.addBindValue(course.status);
    query.addBindValue(course.course_id);
    return query.exec();
}

bool DaoCourse::deleteCourse(int course_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("DELETE FROM t_course WHERE course_id = ?");
    query.addBindValue(course_id);
    return query.exec();
}

bool DaoCourse::updateCourseStatus(int course_id, int status) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_course SET status = ? WHERE course_id = ?");
    query.addBindValue(status);
    query.addBindValue(course_id);
    return query.exec();
}

bool DaoCourse::updateCourseVideoPath(int course_id, const QString& video_path) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_course SET video_path = ? WHERE course_id = ?");
    query.addBindValue(video_path);
    query.addBindValue(course_id);
    return query.exec();
}

QList<CourseInfo> DaoCourse::queryApprovedCourses() {
    QList<CourseInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return list;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT course_id, course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status "
                  "FROM t_course WHERE status = 1");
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
