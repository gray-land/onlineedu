#include "course_service.h"
#include "dao_course.h"
#include "dao_record_file.h"
#include "dao_live_stream.h"
#include <QDateTime>
#include <QMap>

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

bool CourseService::addRecordFile(int course_id, const QString& file_path, 
                                  qint64 file_size, qint64 duration) {
    RecordFileInfo record;
    record.record_id = 0;
    record.course_id = course_id;
    record.file_path = file_path;
    record.file_size = file_size;
    record.duration = duration;
    record.create_time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    DaoRecordFile dao;
    return dao.addRecordFile(record);
}

QList<RecordFileInfo> CourseService::getCourseRecords(int course_id) {
    DaoRecordFile dao;
    return dao.queryRecordsByCourse(course_id);
}

bool CourseService::deleteRecordFile(int record_id) {
    DaoRecordFile dao;
    return dao.deleteRecordFile(record_id);
}

bool CourseService::startLiveStream(int course_id, int teacher_id, const QString& stream_url) {
    LiveStreamInfo live;
    live.live_id = 0;
    live.course_id = course_id;
    live.teacher_id = teacher_id;
    live.stream_url = stream_url;
    live.start_time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    live.end_time = "";
    live.viewer_count = 0;
    live.status = 1;
    live.duration = 0;

    DaoLiveStream dao;
    return dao.addLiveStream(live);
}

bool CourseService::endLiveStream(int live_id, int viewer_count, qint64 duration) {
    DaoLiveStream dao;
    return dao.endLiveStream(live_id, QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"),
                             viewer_count, duration);
}

bool CourseService::updateViewerCount(int live_id, int viewer_count) {
    DaoLiveStream dao;
    return dao.updateViewerCount(live_id, viewer_count);
}

bool CourseService::incrementCourseViewerCount(int course_id) {
    LiveStreamInfo live = getCurrentLive(course_id);
    if (live.live_id <= 0) return false;
    DaoLiveStream dao;
    return dao.incrementViewerCount(live.live_id);
}

bool CourseService::decrementCourseViewerCount(int course_id) {
    LiveStreamInfo live = getCurrentLive(course_id);
    if (live.live_id <= 0) return false;
    DaoLiveStream dao;
    return dao.decrementViewerCount(live.live_id);
}

LiveStreamInfo CourseService::getCurrentLive(int course_id) {
    DaoLiveStream dao;
    return dao.queryCurrentLive(course_id);
}

QList<LiveStreamInfo> CourseService::getCourseLiveHistory(int course_id) {
    DaoLiveStream dao;
    return dao.queryLiveByCourse(course_id);
}

QMap<int, LiveStreamInfo> CourseService::getCoursesLiveStatus(const QList<int>& courseIds) {
    QMap<int, LiveStreamInfo> result;
    DaoLiveStream dao;
    for (int courseId : courseIds) {
        LiveStreamInfo live = dao.queryCurrentLive(courseId);
        if (live.live_id > 0) {
            result[courseId] = live;
        }
    }
    return result;
}

bool CourseService::hasLiveHistory(int course_id) {
    DaoLiveStream dao;
    return dao.hasLiveHistory(course_id);
}
