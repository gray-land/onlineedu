#ifndef DAO_DANMU_H
#define DAO_DANMU_H

#include <QString>
#include <QList>

struct DanmuInfo {
    int danmu_id;
    int course_id;
    int user_id;
    QString content;
    QString send_time;
    QString username; // joined field
};

class DaoDanmu {
public:
    bool saveDanmu(int course_id, int user_id, const QString& content);
    QList<DanmuInfo> queryDanmuList(int course_id);
    QList<DanmuInfo> queryRecentDanmu(int course_id, int count);

    // Admin: content moderation
    QList<DanmuInfo> queryAllDanmu(int limit = -1);
    bool deleteDanmu(int danmu_id);
    int countAllDanmu();
};

#endif // DAO_DANMU_H
