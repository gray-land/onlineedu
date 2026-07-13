#include "dao_danmu.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoDanmu::saveDanmu(int course_id, int user_id, const QString& content) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO t_danmu (course_id, user_id, content) "
                  "VALUES (?, ?, ?)");
    query.addBindValue(course_id);
    query.addBindValue(user_id);
    query.addBindValue(content);
    bool result = query.exec();
    query.finish();
    return result;
}

QList<DanmuInfo> DaoDanmu::queryDanmuList(int course_id) {
    QList<DanmuInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return list;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT danmu_id, course_id, user_id, content, send_time "
                  "FROM t_danmu WHERE course_id = ? ORDER BY send_time ASC");
    query.addBindValue(course_id);
    if (query.exec()) {
        while (query.next()) {
            DanmuInfo danmu;
            danmu.danmu_id = query.value(0).toInt();
            danmu.course_id = query.value(1).toInt();
            danmu.user_id = query.value(2).toInt();
            danmu.content = query.value(3).toString();
            danmu.send_time = query.value(4).toString();
            list.append(danmu);
        }
    }
    query.finish();
    return list;
}

QList<DanmuInfo> DaoDanmu::queryRecentDanmu(int course_id, int count) {
    QList<DanmuInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        return list;
    }
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT danmu_id, course_id, user_id, content, send_time "
                  "FROM t_danmu WHERE course_id = ? ORDER BY send_time DESC LIMIT ?");
    query.addBindValue(course_id);
    query.addBindValue(count);
    if (query.exec()) {
        while (query.next()) {
            DanmuInfo danmu;
            danmu.danmu_id = query.value(0).toInt();
            danmu.course_id = query.value(1).toInt();
            danmu.user_id = query.value(2).toInt();
            danmu.content = query.value(3).toString();
            danmu.send_time = query.value(4).toString();
            list.append(danmu);
        }
    }
    query.finish();
    return list;
}
