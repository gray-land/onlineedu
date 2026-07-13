#ifndef DAO_COURSE_CLASS_H
#define DAO_COURSE_CLASS_H

#include "global_def.h"
#include <QList>
#include <QSqlDatabase>

class DaoCourseClass
{
public:
    DaoCourseClass();
    ~DaoCourseClass();

    // 课程班级管理
    bool addClass(const CourseClassInfo& info);
    QList<CourseClassInfo> queryClassesByCourse(int courseId);
    bool deleteClass(int classId);

    // 邀请码查班级
    CourseClassInfo queryClassByInviteCode(const QString& code);

    // 学生选课
    bool enrollStudent(int classId, int studentId);
    bool unenrollStudent(int classId, int studentId);
    bool isEnrolled(int courseId, int studentId);
    QList<EnrollmentInfo> queryEnrollmentsByStudent(int studentId);
    QList<EnrollmentInfo> queryEnrollmentsByClass(int classId);

    // 获取班级学生数
    int getStudentCount(int classId);
    QList<int> queryEnrolledCourseIds(int studentId);

private:
    QSqlDatabase db();
};

#endif // DAO_COURSE_CLASS_H
