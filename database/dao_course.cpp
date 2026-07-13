#include "dao_course.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoCourse::addCourse(const CourseInfo& course) {
    QString name = DbManager::escapeString(course.course_name);
    QString desc = DbManager::escapeString(course.course_desc);
    QString cover = DbManager::escapeString(course.cover_img);
    QString video = DbManager::escapeString(course.video_path);
    
    QString sql = QString("INSERT INTO t_course (course_name, teacher_id, course_desc, "
                          "cover_img, video_path, price, total_hour, status) "
                          "VALUES ('%1', %2, '%3', '%4', '%5', %6, %7, %8)")
                      .arg(name)
                      .arg(course.teacher_id)
                      .arg(desc)
                      .arg(cover)
                      .arg(video)
                      .arg(course.price)
                      .arg(course.total_hour)
                      .arg(course.status);
    return DbManager::execSQL(sql);
}

QList<CourseInfo> DaoCourse::queryCourseList() {
    QList<CourseInfo> list;
    QString sql = QString("SELECT course_id, course_name, teacher_id, course_desc, "
                          "cover_img, video_path, price, total_hour, status FROM t_course");
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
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
    query.finish();
    return list;
}

QList<CourseInfo> DaoCourse::queryCourseByTeacher(int teacher_id) {
    QList<CourseInfo> list;
    QString sql = QString("SELECT course_id, course_name, teacher_id, course_desc, "
                          "cover_img, video_path, price, total_hour, status "
                          "FROM t_course WHERE teacher_id = %1").arg(teacher_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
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
    query.finish();
    return list;
}

CourseInfo DaoCourse::queryCourseById(int course_id) {
    CourseInfo course;
    QString sql = QString("SELECT course_id, course_name, teacher_id, course_desc, "
                          "cover_img, video_path, price, total_hour, status "
                          "FROM t_course WHERE course_id = %1").arg(course_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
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
    QString sql = QString("UPDATE t_course SET teacher_id = %1 WHERE course_id = %2")
                      .arg(teacher_id).arg(course_id);
    return DbManager::execSQL(sql);
}

bool DaoCourse::updateCourse(const CourseInfo& course) {
    QString name = DbManager::escapeString(course.course_name);
    QString desc = DbManager::escapeString(course.course_desc);
    QString cover = DbManager::escapeString(course.cover_img);
    QString video = DbManager::escapeString(course.video_path);
    
    QString sql = QString("UPDATE t_course SET course_name = '%1', course_desc = '%2', "
                          "cover_img = '%3', video_path = '%4', price = %5, total_hour = %6, status = %7 "
                          "WHERE course_id = %8")
                      .arg(name)
                      .arg(desc)
                      .arg(cover)
                      .arg(video)
                      .arg(course.price)
                      .arg(course.total_hour)
                      .arg(course.status)
                      .arg(course.course_id);
    return DbManager::execSQL(sql);
}

bool DaoCourse::deleteCourse(int course_id) {
    QString sql = QString("DELETE FROM t_course WHERE course_id = %1").arg(course_id);
    return DbManager::execSQL(sql);
}

bool DaoCourse::updateCourseStatus(int course_id, int status) {
    QString sql = QString("UPDATE t_course SET status = %1 WHERE course_id = %2")
                      .arg(status).arg(course_id);
    return DbManager::execSQL(sql);
}

bool DaoCourse::updateCourseVideoPath(int course_id, const QString& video_path) {
    QString path = DbManager::escapeString(video_path);
    QString sql = QString("UPDATE t_course SET video_path = '%1' WHERE course_id = %2")
                      .arg(path).arg(course_id);
    return DbManager::execSQL(sql);
}

QList<CourseInfo> DaoCourse::queryApprovedCourses() {
    QList<CourseInfo> list;
    QString sql = QString("SELECT course_id, course_name, teacher_id, course_desc, "
                          "cover_img, video_path, price, total_hour, status "
                          "FROM t_course WHERE status = 1");
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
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
    query.finish();
    return list;
}
