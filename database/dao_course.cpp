#include "dao_course.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoCourse::addCourse(const CourseInfo& course) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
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
    bool ok = query.exec();
    query.finish();
    return ok;
}

QList<CourseInfo> DaoCourse::queryCourseList() {
    QList<CourseInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT course_id, course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status FROM t_course");
    if (query.exec()) {
        while (query.next()) {
            CourseInfo c;
            c.course_id = query.value(0).toInt();
            c.course_name = query.value(1).toString();
            c.teacher_id = query.value(2).toInt();
            c.course_desc = query.value(3).toString();
            c.cover_img = query.value(4).toString();
            c.video_path = query.value(5).toString();
            c.price = query.value(6).toDouble();
            c.total_hour = query.value(7).toInt();
            c.status = query.value(8).toInt();
            list.append(c);
        }
    }
    query.finish();
    return list;
}

QList<CourseInfo> DaoCourse::queryCourseByTeacher(int teacher_id) {
    QList<CourseInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT course_id, course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status "
                  "FROM t_course WHERE teacher_id = ?");
    query.addBindValue(teacher_id);
    if (query.exec()) {
        while (query.next()) {
            CourseInfo c;
            c.course_id = query.value(0).toInt();
            c.course_name = query.value(1).toString();
            c.teacher_id = query.value(2).toInt();
            c.course_desc = query.value(3).toString();
            c.cover_img = query.value(4).toString();
            c.video_path = query.value(5).toString();
            c.price = query.value(6).toDouble();
            c.total_hour = query.value(7).toInt();
            c.status = query.value(8).toInt();
            list.append(c);
        }
    }
    query.finish();
    return list;
}

CourseInfo DaoCourse::queryCourseById(int course_id) {
    CourseInfo c;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return c;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT course_id, course_name, teacher_id, course_desc, "
                  "cover_img, video_path, price, total_hour, status "
                  "FROM t_course WHERE course_id = ?");
    query.addBindValue(course_id);
    if (query.exec() && query.next()) {
        c.course_id = query.value(0).toInt();
        c.course_name = query.value(1).toString();
        c.teacher_id = query.value(2).toInt();
        c.course_desc = query.value(3).toString();
        c.cover_img = query.value(4).toString();
        c.video_path = query.value(5).toString();
        c.price = query.value(6).toDouble();
        c.total_hour = query.value(7).toInt();
        c.status = query.value(8).toInt();
    }
    query.finish();
    return c;
}

bool DaoCourse::bindTeacher(int course_id, int teacher_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_course SET teacher_id = ? WHERE course_id = ?");
    query.addBindValue(teacher_id);
    query.addBindValue(course_id);
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoCourse::updateCourse(const CourseInfo& course) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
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
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoCourse::deleteCourse(int course_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;

    db.transaction();
    QSqlQuery query(db);

    // Delete child records first to satisfy FK constraints
    query.finish();
    query.prepare("DELETE FROM t_danmu WHERE course_id = ?");
    query.addBindValue(course_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM t_student_course WHERE course_id = ?");
    query.addBindValue(course_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM t_homework_submit WHERE homework_id IN (SELECT hw_id FROM t_homework WHERE course_id = ?)");
    query.addBindValue(course_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM t_homework WHERE course_id = ?");
    query.addBindValue(course_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM record_file WHERE course_id = ?");
    query.addBindValue(course_id);
    query.exec();

    query.finish();
    query.prepare("DELETE FROM live_stream WHERE course_id = ?");
    query.addBindValue(course_id);
    query.exec();

    // Finally delete the course
    query.finish();
    query.prepare("DELETE FROM t_course WHERE course_id = ?");
    query.addBindValue(course_id);
    bool ok = query.exec();
    query.finish();

    if (ok) {
        db.commit();
    } else {
        db.rollback();
    }
    return ok;
}

bool DaoCourse::updateCourseStatus(int course_id, int status) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_course SET status = ? WHERE course_id = ?");
    query.addBindValue(status);
    query.addBindValue(course_id);
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoCourse::updateCourseVideoPath(int course_id, const QString& video_path) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE t_course SET video_path = ? WHERE course_id = ?");
    query.addBindValue(video_path);
    query.addBindValue(course_id);
    bool ok = query.exec();
    query.finish();
    return ok;
}

QList<CourseInfo> DaoCourse::queryApprovedCourses() {
    QList<CourseInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT c.course_id, c.course_name, c.teacher_id, c.course_desc, "
                  "c.cover_img, c.video_path, c.price, c.total_hour, c.status, "
                  "COALESCE(u.real_name, '') AS teacher_name "
                  "FROM t_course c "
                  "LEFT JOIN t_user u ON c.teacher_id = u.user_id "
                  "WHERE c.status = 1");
    if (query.exec()) {
        while (query.next()) {
            CourseInfo c;
            c.course_id = query.value(0).toInt();
            c.course_name = query.value(1).toString();
            c.teacher_id = query.value(2).toInt();
            c.course_desc = query.value(3).toString();
            c.cover_img = query.value(4).toString();
            c.video_path = query.value(5).toString();
            c.price = query.value(6).toDouble();
            c.total_hour = query.value(7).toInt();
            c.status = query.value(8).toInt();
            c.teacher_name = query.value(9).toString();
            list.append(c);
        }
    }
    query.finish();
    return list;
}

int DaoCourse::countAllCourses() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_course");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

int DaoCourse::countCoursesByStatus(int status) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_course WHERE status = ?");
    query.addBindValue(status);
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}
