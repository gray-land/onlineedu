#ifndef DAO_DANMU_H
#define DAO_DANMU_H

#include "../base_tool/global_def.h"
#include <QString>
#include <QList>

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
