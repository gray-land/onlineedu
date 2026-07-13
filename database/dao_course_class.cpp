#include "dao_course_class.h"
#include "db_manager.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDateTime>
#include <QRandomGenerator>

DaoCourseClass::DaoCourseClass() {}
DaoCourseClass::~DaoCourseClass() {}

QSqlDatabase DaoCourseClass::db() {
    return QSqlDatabase::database();
}

// ======================== 班级管理 ========================

bool DaoCourseClass::addClass(const CourseClassInfo& info) {
    QSqlDatabase database = db();
    if (!database.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QString inviteCode = QString::number(QRandomGenerator::global()->bounded(100000, 999999));

    QSqlQuery query(database);
    query.finish();
    query.prepare("INSERT INTO course_class (course_id, teacher_id, class_name, invite_code, create_time) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(info.course_id);
    query.addBindValue(info.teacher_id);
    query.addBindValue(info.class_name);
    query.addBindValue(inviteCode);
    query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    if (!query.exec()) {
        qWarning() << "addClass failed:" << query.lastError().text();
        query.finish();
        return false;
    }
    query.finish();
    qDebug() << "Class created, invite_code:" << inviteCode;
    return true;
}

QList<CourseClassInfo> DaoCourseClass::queryClassesByCourse(int courseId) {
    QList<CourseClassInfo> list;
    QSqlDatabase database = db();
    if (!database.isOpen()) return list;

    QSqlQuery query(database);
    query.finish();
    query.prepare("SELECT class_id, course_id, teacher_id, class_name, invite_code, create_time "
                  "FROM course_class WHERE course_id = ? ORDER BY create_time DESC");
    query.addBindValue(courseId);

    if (query.exec()) {
        while (query.next()) {
            CourseClassInfo info;
            info.class_id = query.value(0).toInt();
            info.course_id = query.value(1).toInt();
            info.teacher_id = query.value(2).toInt();
            info.class_name = query.value(3).toString();
            info.invite_code = query.value(4).toString();
            info.create_time = query.value(5).toString();
            list.append(info);
        }
    }
    query.finish();

    // 逐个查询每个班级的学生数（避免子查询 ODBC 兼容问题）
    for (CourseClassInfo& info : list) {
        info.student_count = getStudentCount(info.class_id);
    }
    return list;
}

bool DaoCourseClass::deleteClass(int classId) {
    QSqlDatabase database = db();
    if (!database.isOpen()) return false;

    QSqlQuery delEnroll(database);
    delEnroll.finish();
    delEnroll.prepare("DELETE FROM course_enrollment WHERE class_id = ?");
    delEnroll.addBindValue(classId);
    delEnroll.exec();
    delEnroll.finish();

    QSqlQuery query(database);
    query.finish();
    query.prepare("DELETE FROM course_class WHERE class_id = ?");
    query.addBindValue(classId);
    bool ok = query.exec();
    query.finish();
    return ok;
}

CourseClassInfo DaoCourseClass::queryClassByInviteCode(const QString& code) {
    CourseClassInfo info;
    info.class_id = -1;
    QSqlDatabase database = db();
    if (!database.isOpen()) return info;

    QSqlQuery query(database);
    query.finish();
    query.prepare("SELECT class_id, course_id, teacher_id, class_name, invite_code, create_time "
                  "FROM course_class WHERE invite_code = ?");
    query.addBindValue(code);

    if (query.exec() && query.next()) {
        info.class_id = query.value(0).toInt();
        info.course_id = query.value(1).toInt();
        info.teacher_id = query.value(2).toInt();
        info.class_name = query.value(3).toString();
        info.invite_code = query.value(4).toString();
        info.create_time = query.value(5).toString();
    }
    query.finish();
    info.student_count = info.class_id > 0 ? getStudentCount(info.class_id) : 0;
    return info;
}

// ======================== 学生选课 ========================

bool DaoCourseClass::enrollStudent(int classId, int studentId) {
    QSqlDatabase database = db();
    if (!database.isOpen()) return false;

    QSqlQuery query(database);
    query.finish();
    query.prepare("INSERT INTO course_enrollment (class_id, stu_id, enroll_time) "
                  "VALUES (?, ?, ?)");
    query.addBindValue(classId);
    query.addBindValue(studentId);
    query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    if (!query.exec()) {
        if (query.lastError().text().contains("Duplicate") || query.lastError().nativeErrorCode() == "1062") {
            qDebug() << "Student already enrolled in this class";
            query.finish();
            return true;
        }
        qWarning() << "enrollStudent failed:" << query.lastError().text();
        query.finish();
        return false;
    }
    query.finish();
    return true;
}

bool DaoCourseClass::unenrollStudent(int classId, int studentId) {
    QSqlDatabase database = db();
    if (!database.isOpen()) return false;

    QSqlQuery query(database);
    query.finish();
    query.prepare("DELETE FROM course_enrollment WHERE class_id = ? AND stu_id = ?");
    query.addBindValue(classId);
    query.addBindValue(studentId);
    bool ok = query.exec();
    query.finish();
    return ok;
}

bool DaoCourseClass::isEnrolled(int courseId, int studentId) {
    QSqlDatabase database = db();
    if (!database.isOpen()) return false;

    QSqlQuery query(database);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM course_enrollment ce "
                  "JOIN course_class cc ON ce.class_id = cc.class_id "
                  "WHERE cc.course_id = ? AND ce.stu_id = ?");
    query.addBindValue(courseId);
    query.addBindValue(studentId);

    if (query.exec() && query.next()) {
        bool enrolled = query.value(0).toInt() > 0;
        query.finish();
        return enrolled;
    }
    query.finish();
    return false;
}

QList<EnrollmentInfo> DaoCourseClass::queryEnrollmentsByStudent(int studentId) {
    QList<EnrollmentInfo> list;
    QSqlDatabase database = db();
    if (!database.isOpen()) return list;

    QSqlQuery query(database);
    query.finish();
    query.prepare("SELECT ce.enroll_id, ce.class_id, cc.course_id, ce.stu_id, ce.enroll_time, cc.class_name "
                  "FROM course_enrollment ce "
                  "JOIN course_class cc ON ce.class_id = cc.class_id "
                  "WHERE ce.stu_id = ? ORDER BY ce.enroll_time DESC");
    query.addBindValue(studentId);

    if (query.exec()) {
        while (query.next()) {
            EnrollmentInfo info;
            info.enroll_id = query.value(0).toInt();
            info.class_id = query.value(1).toInt();
            info.course_id = query.value(2).toInt();
            info.student_id = query.value(3).toInt();
            info.enroll_time = query.value(4).toString();
            info.class_name = query.value(5).toString();
            list.append(info);
        }
    }
    query.finish();
    return list;
}

QList<EnrollmentInfo> DaoCourseClass::queryEnrollmentsByClass(int classId) {
    QList<EnrollmentInfo> list;
    QSqlDatabase database = db();
    if (!database.isOpen()) return list;

    QSqlQuery query(database);
    query.finish();
    query.prepare("SELECT enroll_id, class_id, stu_id, enroll_time "
                  "FROM course_enrollment WHERE class_id = ? ORDER BY enroll_time DESC");
    query.addBindValue(classId);

    if (query.exec()) {
        while (query.next()) {
            EnrollmentInfo info;
            info.enroll_id = query.value(0).toInt();
            info.class_id = query.value(1).toInt();
            info.student_id = query.value(2).toInt();
            info.enroll_time = query.value(3).toString();
            list.append(info);
        }
    }
    query.finish();
    return list;
}

int DaoCourseClass::getStudentCount(int classId) {
    QSqlDatabase database = db();
    if (!database.isOpen()) return 0;

    QSqlQuery query(database);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM course_enrollment WHERE class_id = ?");
    query.addBindValue(classId);

    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

QList<int> DaoCourseClass::queryEnrolledCourseIds(int studentId) {
    QList<int> ids;
    QSqlDatabase database = db();
    if (!database.isOpen()) return ids;

    QSqlQuery query(database);
    query.finish();
    query.prepare("SELECT DISTINCT cc.course_id FROM course_enrollment ce "
                  "JOIN course_class cc ON ce.class_id = cc.class_id "
                  "WHERE ce.stu_id = ?");
    query.addBindValue(studentId);

    if (query.exec()) {
        while (query.next()) {
            ids.append(query.value(0).toInt());
        }
    }
    query.finish();
    return ids;
}
