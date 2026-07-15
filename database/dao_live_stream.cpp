#include "dao_live_stream.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDebug>

bool DaoLiveStream::addLiveStream(const LiveStreamInfo& live) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    // 先关闭该课程所有未结束的旧直播记录（防止僵尸记录）
    QSqlQuery closeQuery(db);
    closeQuery.finish();
    closeQuery.prepare("UPDATE live_stream SET status = 0, "
                       "end_time = :end_time WHERE course_id = :course_id AND status = 1");
    closeQuery.bindValue(":course_id", live.course_id);
    closeQuery.bindValue(":end_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    closeQuery.exec();
    closeQuery.finish();

    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO live_stream (course_id, teacher_id, stream_url, "
                  "start_time, end_time, viewer_count, status, duration) "
                  "VALUES (:course_id, :teacher_id, :stream_url, "
                  ":start_time, :end_time, :viewer_count, :status, :duration)");
    query.bindValue(":course_id", live.course_id);
    query.bindValue(":teacher_id", live.teacher_id);
    query.bindValue(":stream_url", live.stream_url);
    query.bindValue(":start_time", live.start_time);
    query.bindValue(":end_time", live.end_time.isEmpty() ? QVariant(QMetaType(QMetaType::QDateTime)) : live.end_time);
    query.bindValue(":viewer_count", live.viewer_count);
    query.bindValue(":status", live.status);
    query.bindValue(":duration", live.duration);

    if (!query.exec()) {
        qWarning() << "Failed to insert live stream:" << query.lastError().text();
        return false;
    }

    return true;
}

bool DaoLiveStream::updateLiveStream(const LiveStreamInfo& live) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE live_stream SET course_id = :course_id, teacher_id = :teacher_id, "
                  "stream_url = :stream_url, start_time = :start_time, end_time = :end_time, "
                  "viewer_count = :viewer_count, status = :status, duration = :duration "
                  "WHERE live_id = :live_id");
    query.bindValue(":live_id", live.live_id);
    query.bindValue(":course_id", live.course_id);
    query.bindValue(":teacher_id", live.teacher_id);
    query.bindValue(":stream_url", live.stream_url);
    query.bindValue(":start_time", live.start_time);
    query.bindValue(":end_time", live.end_time.isEmpty() ? QVariant(QMetaType(QMetaType::QDateTime)) : live.end_time);
    query.bindValue(":viewer_count", live.viewer_count);
    query.bindValue(":status", live.status);
    query.bindValue(":duration", live.duration);

    if (!query.exec()) {
        qWarning() << "Failed to update live stream:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

QSet<int> DaoLiveStream::queryActiveLiveCourseIds() {
    QSet<int> ids;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return ids;

    QSqlQuery query(db);
    query.finish();
    query.exec("SELECT DISTINCT course_id FROM live_stream WHERE status = 1");
    while (query.next()) {
        ids.insert(query.value(0).toInt());
    }
    query.finish();
    return ids;
}

bool DaoLiveStream::setDanmakuEnabled(int courseId, bool enabled) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE live_stream SET danmaku_enabled = ? "
                  "WHERE course_id = ? AND status = 1");
    query.addBindValue(enabled ? 1 : 0);
    query.addBindValue(courseId);
    bool ok = query.exec();
    query.finish();
    return ok && query.numRowsAffected() > 0;
}

bool DaoLiveStream::isDanmakuEnabled(int courseId) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return true;

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT danmaku_enabled FROM live_stream "
                  "WHERE course_id = ? AND status = 1 "
                  "ORDER BY start_time DESC LIMIT 1");
    query.addBindValue(courseId);
    if (query.exec() && query.next()) {
        bool enabled = query.value(0).toInt() != 0;
        query.finish();
        return enabled;
    }
    query.finish();
    return true;
}

bool DaoLiveStream::endLiveStream(int live_id, const QString& end_time, int viewer_count, qint64 duration) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE live_stream SET end_time = :end_time, viewer_count = :viewer_count, "
                  "status = 0, duration = :duration WHERE live_id = :live_id");
    query.bindValue(":live_id", live_id);
    query.bindValue(":end_time", end_time);
    query.bindValue(":viewer_count", viewer_count);
    query.bindValue(":duration", duration);

    if (!query.exec()) {
        qWarning() << "Failed to end live stream:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool DaoLiveStream::deleteLiveStream(int live_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("DELETE FROM live_stream WHERE live_id = :live_id");
    query.bindValue(":live_id", live_id);

    if (!query.exec()) {
        qWarning() << "Failed to delete live stream:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

LiveStreamInfo DaoLiveStream::queryLiveById(int live_id) {
    LiveStreamInfo live;
    live.live_id = -1;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return live;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT live_id, course_id, teacher_id, stream_url, "
                  "start_time, end_time, viewer_count, status, duration "
                  "FROM live_stream WHERE live_id = :live_id");
    query.bindValue(":live_id", live_id);

    if (!query.exec()) {
        qWarning() << "Failed to query live stream:" << query.lastError().text();
        return live;
    }

    if (query.next()) {
        live.live_id = query.value(0).toInt();
        live.course_id = query.value(1).toInt();
        live.teacher_id = query.value(2).toInt();
        live.stream_url = query.value(3).toString();
        live.start_time = query.value(4).toString();
        live.end_time = query.value(5).toString();
        live.viewer_count = query.value(6).toInt();
        live.status = query.value(7).toInt();
        live.duration = query.value(8).toLongLong();
    }

    return live;
}

LiveStreamInfo DaoLiveStream::queryCurrentLive(int course_id) {
    LiveStreamInfo live;
    live.live_id = -1;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return live;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT live_id, course_id, teacher_id, stream_url, "
                  "start_time, end_time, viewer_count, status, duration "
                  "FROM live_stream WHERE course_id = :course_id AND status = 1 ORDER BY start_time DESC LIMIT 1");
    query.bindValue(":course_id", course_id);

    if (!query.exec()) {
        qWarning() << "Failed to query current live:" << query.lastError().text();
        return live;
    }

    if (query.next()) {
        live.live_id = query.value(0).toInt();
        live.course_id = query.value(1).toInt();
        live.teacher_id = query.value(2).toInt();
        live.stream_url = query.value(3).toString();
        live.start_time = query.value(4).toString();
        live.end_time = query.value(5).toString();
        live.viewer_count = query.value(6).toInt();
        live.status = query.value(7).toInt();
        live.duration = query.value(8).toLongLong();
    }

    return live;
}

QList<LiveStreamInfo> DaoLiveStream::queryLiveByCourse(int course_id) {
    QList<LiveStreamInfo> list;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return list;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT live_id, course_id, teacher_id, stream_url, "
                  "start_time, end_time, viewer_count, status, duration "
                  "FROM live_stream WHERE course_id = :course_id ORDER BY start_time DESC");
    query.bindValue(":course_id", course_id);

    if (!query.exec()) {
        qWarning() << "Failed to query live by course:" << query.lastError().text();
        return list;
    }

    while (query.next()) {
        LiveStreamInfo live;
        live.live_id = query.value(0).toInt();
        live.course_id = query.value(1).toInt();
        live.teacher_id = query.value(2).toInt();
        live.stream_url = query.value(3).toString();
        live.start_time = query.value(4).toString();
        live.end_time = query.value(5).toString();
        live.viewer_count = query.value(6).toInt();
        live.status = query.value(7).toInt();
        live.duration = query.value(8).toLongLong();
        list.append(live);
    }

    return list;
}

QList<LiveStreamInfo> DaoLiveStream::queryLiveByTeacher(int teacher_id) {
    QList<LiveStreamInfo> list;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return list;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT live_id, course_id, teacher_id, stream_url, "
                  "start_time, end_time, viewer_count, status, duration "
                  "FROM live_stream WHERE teacher_id = :teacher_id ORDER BY start_time DESC");
    query.bindValue(":teacher_id", teacher_id);

    if (!query.exec()) {
        qWarning() << "Failed to query live by teacher:" << query.lastError().text();
        return list;
    }

    while (query.next()) {
        LiveStreamInfo live;
        live.live_id = query.value(0).toInt();
        live.course_id = query.value(1).toInt();
        live.teacher_id = query.value(2).toInt();
        live.stream_url = query.value(3).toString();
        live.start_time = query.value(4).toString();
        live.end_time = query.value(5).toString();
        live.viewer_count = query.value(6).toInt();
        live.status = query.value(7).toInt();
        live.duration = query.value(8).toLongLong();
        list.append(live);
    }

    return list;
}

bool DaoLiveStream::updateViewerCount(int live_id, int viewer_count) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE live_stream SET viewer_count = :viewer_count WHERE live_id = :live_id");
    query.bindValue(":live_id", live_id);
    query.bindValue(":viewer_count", viewer_count);

    if (!query.exec()) {
        qWarning() << "Failed to update viewer count:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool DaoLiveStream::incrementViewerCount(int live_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE live_stream SET viewer_count = viewer_count + 1 WHERE live_id = :live_id");
    query.bindValue(":live_id", live_id);

    if (!query.exec()) {
        qWarning() << "Failed to increment viewer count:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DaoLiveStream::decrementViewerCount(int live_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE live_stream SET viewer_count = GREATEST(0, viewer_count - 1) WHERE live_id = :live_id");
    query.bindValue(":live_id", live_id);

    if (!query.exec()) {
        qWarning() << "Failed to decrement viewer count:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DaoLiveStream::hasLiveHistory(int course_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return false;

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM live_stream WHERE course_id = :course_id");
    query.bindValue(":course_id", course_id);

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}