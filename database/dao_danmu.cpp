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

QList<DanmuInfo> DaoDanmu::queryAllDanmu(int limit) {
    QList<DanmuInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;
    QSqlQuery query(db);
    query.finish();
    QString sql =
        "SELECT d.danmu_id, d.course_id, d.user_id, d.content, d.send_time, "
        "COALESCE(u.real_name, u.username) "
        "FROM t_danmu d LEFT JOIN t_user u ON d.user_id = u.user_id "
        "ORDER BY d.send_time DESC";
    if (limit > 0) {
        sql += " LIMIT " + QString::number(limit);
    }
    query.prepare(sql);
    if (query.exec()) {
        while (query.next()) {
            DanmuInfo danmu;
            danmu.danmu_id = query.value(0).toInt();
            danmu.course_id = query.value(1).toInt();
            danmu.user_id = query.value(2).toInt();
            danmu.content = query.value(3).toString();
            danmu.send_time = query.value(4).toString();
            danmu.username = query.value(5).toString();
            list.append(danmu);
        }
    }
    query.finish();
    return list;
}

bool DaoDanmu::deleteDanmu(int danmu_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;
    QSqlQuery query(db);
    query.finish();
    query.prepare("DELETE FROM t_danmu WHERE danmu_id = ?");
    query.addBindValue(danmu_id);
    bool ok = query.exec();
    query.finish();
    return ok;
}

int DaoDanmu::countAllDanmu() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_danmu");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}
