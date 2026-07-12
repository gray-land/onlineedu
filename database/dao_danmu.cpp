#include "dao_danmu.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoDanmu::saveDanmu(int course_id, int user_id, const QString& content) {
    QString text = DbManager::escapeString(content);
    QString sql = QString("INSERT INTO t_danmu (course_id, user_id, content) "
                          "VALUES (%1, %2, '%3')")
                      .arg(course_id).arg(user_id).arg(text);
    return DbManager::execSQL(sql);
}

QList<DanmuInfo> DaoDanmu::queryDanmuList(int course_id) {
    QList<DanmuInfo> list;
    QString sql = QString("SELECT danmu_id, course_id, user_id, content, send_time "
                          "FROM t_danmu WHERE course_id = %1 ORDER BY send_time ASC").arg(course_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        DanmuInfo danmu;
        danmu.danmu_id = query.value(0).toInt();
        danmu.course_id = query.value(1).toInt();
        danmu.user_id = query.value(2).toInt();
        danmu.content = query.value(3).toString();
        danmu.send_time = query.value(4).toString();
        list.append(danmu);
    }
    query.finish();
    return list;
}

QList<DanmuInfo> DaoDanmu::queryRecentDanmu(int course_id, int count) {
    QList<DanmuInfo> list;
    QString sql = QString("SELECT danmu_id, course_id, user_id, content, send_time "
                          "FROM t_danmu WHERE course_id = %1 ORDER BY send_time DESC LIMIT %2")
                      .arg(course_id).arg(count);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        DanmuInfo danmu;
        danmu.danmu_id = query.value(0).toInt();
        danmu.course_id = query.value(1).toInt();
        danmu.user_id = query.value(2).toInt();
        danmu.content = query.value(3).toString();
        danmu.send_time = query.value(4).toString();
        list.append(danmu);
    }
    query.finish();
    return list;
}
