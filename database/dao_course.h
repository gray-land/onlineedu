#ifndef DAO_COURSE_H
#define DAO_COURSE_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoCourse {
public:
    bool addCourse(const CourseInfo& course);
    QList<CourseInfo> queryCourseList();
    QList<CourseInfo> queryCourseByTeacher(int teacher_id);
    CourseInfo queryCourseById(int course_id);
    bool bindTeacher(int course_id, int teacher_id);
};

#endif // DAO_COURSE_H
