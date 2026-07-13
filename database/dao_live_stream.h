#ifndef DAO_LIVE_STREAM_H
#define DAO_LIVE_STREAM_H

#include "global_def.h"
#include <QString>
#include <QList>
#include <QSet>

class DaoLiveStream {
public:
    bool addLiveStream(const LiveStreamInfo& live);
    bool updateLiveStream(const LiveStreamInfo& live);
    bool endLiveStream(int live_id, const QString& end_time, int viewer_count, qint64 duration);
    bool deleteLiveStream(int live_id);
    LiveStreamInfo queryLiveById(int live_id);
    LiveStreamInfo queryCurrentLive(int course_id);
    QList<LiveStreamInfo> queryLiveByCourse(int course_id);
    QList<LiveStreamInfo> queryLiveByTeacher(int teacher_id);
    bool updateViewerCount(int live_id, int viewer_count);

    // 查询所有正在直播的课程ID集合
    QSet<int> queryActiveLiveCourseIds();
    // 弹幕开关（全班级）
    bool setDanmakuEnabled(int courseId, bool enabled);
    bool isDanmakuEnabled(int courseId);
};

#endif // DAO_LIVE_STREAM_H