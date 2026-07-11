#include "course_service.h"
#include "dao_course.h"

bool CourseService::createCourse(const QString& course_name, const QString& course_desc,
                                 double price, int total_hour, int teacher_id) {
    CourseInfo course;
    course.course_name = course_name;
    course.course_desc = course_desc;
    course.price = price;
    course.total_hour = total_hour;
    course.teacher_id = teacher_id;
    course.status = 0;
    course.course_id = 0;
    course.cover_img = "";
    
    DaoCourse dao;
    return dao.addCourse(course);
}

bool CourseService::updateCourse(int course_id, const QString& course_name,
                                 const QString& course_desc, double price, int total_hour) {
    DaoCourse dao;
    CourseInfo course = dao.queryCourseById(course_id);
    
    if (course.course_id == 0) {
        return false;
    }
    
    course.course_name = course_name;
    course.course_desc = course_desc;
    course.price = price;
    course.total_hour = total_hour;
    course.status = 0;
    
    return dao.updateCourse(course);
}

bool CourseService::deleteCourse(int course_id) {
    DaoCourse dao;
    return dao.deleteCourse(course_id);
}

QList<CourseInfo> CourseService::getTeacherCourseList(int teacher_id) {
    DaoCourse dao;
    return dao.queryCourseByTeacher(teacher_id);
}

QList<CourseInfo> CourseService::getStuCourseList() {
    DaoCourse dao;
    return dao.queryApprovedCourses();
}

bool CourseService::approveCourse(int course_id) {
    DaoCourse dao;
    return dao.updateCourseStatus(course_id, 1);
}

bool CourseService::rejectCourse(int course_id) {
    DaoCourse dao;
    return dao.updateCourseStatus(course_id, 2);
}

CourseInfo CourseService::getCourseById(int course_id) {
    DaoCourse dao;
    return dao.queryCourseById(course_id);
}

bool CourseService::updateCourseVideoPath(int course_id, const QString& video_path) {
    DaoCourse dao;
    return dao.updateCourseVideoPath(course_id, video_path);
}
