#ifndef COURSE_SERVICE_H
#define COURSE_SERVICE_H

#include "global_def.h"
#include <QList>
#include <QString>

class CourseService {
public:
    bool createCourse(const QString& course_name, const QString& course_desc,
                      double price, int total_hour, int teacher_id);
    bool updateCourse(int course_id, const QString& course_name, 
                      const QString& course_desc, double price, int total_hour);
    bool deleteCourse(int course_id);
    QList<CourseInfo> getTeacherCourseList(int teacher_id);
    QList<CourseInfo> getStuCourseList();
    bool approveCourse(int course_id);
    bool rejectCourse(int course_id);
    CourseInfo getCourseById(int course_id);
    bool updateCourseVideoPath(int course_id, const QString& video_path);

    bool addRecordFile(int course_id, const QString& file_path, 
                       qint64 file_size, qint64 duration);
    QList<RecordFileInfo> getCourseRecords(int course_id);
    bool deleteRecordFile(int record_id);

    bool startLiveStream(int course_id, int teacher_id, const QString& stream_url);
    bool endLiveStream(int live_id, int viewer_count, qint64 duration);
    bool updateViewerCount(int live_id, int viewer_count);
    LiveStreamInfo getCurrentLive(int course_id);
    QList<LiveStreamInfo> getCourseLiveHistory(int course_id);
};

#endif // COURSE_SERVICE_H
