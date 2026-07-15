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
    QList<CourseInfo> queryApprovedCourses();
    CourseInfo queryCourseById(int course_id);
    bool updateCourse(const CourseInfo& course);
    bool deleteCourse(int course_id);
    bool bindTeacher(int course_id, int teacher_id);
    bool updateCourseStatus(int course_id, int status);
    bool updateCourseVideoPath(int course_id, const QString& video_path);

    // Admin: statistics
    int countAllCourses();
    int countCoursesByStatus(int status);
};

#endif // DAO_COURSE_H
