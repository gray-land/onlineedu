#include "dao_admin.h"
#include "db_manager.h"
#include "dao_user.h"
#include "dao_course.h"
#include "dao_homework.h"
#include "dao_danmu.h"
#include <QSqlQuery>
#include <QSqlDatabase>

PlatformStats DaoAdmin::getPlatformStats() {
    PlatformStats stats = {};

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return stats;

    // 单次查询获取所有统计数据，避免13次独立SQL往返导致UI冻结
    QSqlQuery query(db);
    query.finish();
    query.prepare(
        "SELECT "
        "  (SELECT COUNT(*) FROM t_user) AS total_users,"
        "  (SELECT COUNT(*) FROM t_user WHERE role=0) AS total_students,"
        "  (SELECT COUNT(*) FROM t_user WHERE role=2) AS total_teachers,"
        "  (SELECT COUNT(*) FROM t_user WHERE role=1) AS total_admins,"
        "  (SELECT COUNT(*) FROM t_course) AS total_courses,"
        "  (SELECT COUNT(*) FROM t_course WHERE status=0) AS pending_courses,"
        "  (SELECT COUNT(*) FROM t_course WHERE status=1) AS approved_courses,"
        "  (SELECT COUNT(*) FROM t_course WHERE status=2) AS rejected_courses,"
        "  (SELECT COUNT(*) FROM t_homework) AS total_homeworks,"
        "  (SELECT COUNT(*) FROM t_homework_submit) AS total_submissions,"
        "  (SELECT COUNT(*) FROM t_danmu) AS total_danmu,"
        "  (SELECT COUNT(*) FROM live_stream) AS total_live_streams,"
        "  (SELECT COUNT(*) FROM record_file) AS total_record_files");
    if (query.exec() && query.next()) {
        stats.total_users = query.value(0).toInt();
        stats.total_students = query.value(1).toInt();
        stats.total_teachers = query.value(2).toInt();
        stats.total_admins = query.value(3).toInt();
        stats.total_courses = query.value(4).toInt();
        stats.pending_courses = query.value(5).toInt();
        stats.approved_courses = query.value(6).toInt();
        stats.rejected_courses = query.value(7).toInt();
        stats.total_homeworks = query.value(8).toInt();
        stats.total_submissions = query.value(9).toInt();
        stats.total_danmu = query.value(10).toInt();
        stats.total_live_streams = query.value(11).toInt();
        stats.total_record_files = query.value(12).toInt();
    }
    query.finish();

    return stats;
}

int DaoAdmin::countAllHomeworks() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_homework");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

int DaoAdmin::countAllSubmissions() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_homework_submit");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

int DaoAdmin::countCorrectedSubmissions() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM t_homework_submit WHERE status = 2");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

int DaoAdmin::countAllLiveStreams() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM live_stream");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

int DaoAdmin::countAllRecordFiles() {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;
    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT COUNT(*) FROM record_file");
    if (query.exec() && query.next()) {
        int count = query.value(0).toInt();
        query.finish();
        return count;
    }
    query.finish();
    return 0;
}

QList<DbStorageInfo> DaoAdmin::getDbStorageInfo() {
    QList<DbStorageInfo> list;
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return list;

    // 预定义表名列表
    QStringList tables = {"t_user", "t_course", "t_homework", "t_homework_submit",
                          "t_homework_file", "t_danmu", "live_stream", "record_file",
                          "t_operation_log", "t_student_course", "t_sensitive_word"};

    // 初始化所有表的默认信息
    QHash<QString, DbStorageInfo> infoMap;
    for (const QString& table : tables) {
        DbStorageInfo info;
        info.table_name = table;
        info.row_count = 0;
        info.data_size = "0 B";
        info.index_size = "0 B";
        infoMap[table] = info;
    }

    // 一次性查询所有表的行数（避免逐表 COUNT）
    {
        QSqlQuery query(db);
        query.finish();
        query.prepare(
            "SELECT TABLE_NAME, TABLE_ROWS, "
            "COALESCE(DATA_LENGTH, 0), COALESCE(INDEX_LENGTH, 0) "
            "FROM information_schema.tables "
            "WHERE table_schema = (SELECT DATABASE()) "
            "AND TABLE_NAME IN ('t_user','t_course','t_homework','t_homework_submit',"
            "'t_homework_file','t_danmu','live_stream','record_file',"
            "'t_operation_log','t_student_course','t_sensitive_word')");
        if (query.exec()) {
            while (query.next()) {
                QString name = query.value(0).toString();
                if (infoMap.contains(name)) {
                    auto& info = infoMap[name];
                    info.row_count = query.value(1).toInt();
                    qint64 dataBytes = query.value(2).toLongLong();
                    qint64 indexBytes = query.value(3).toLongLong();

                    auto formatSize = [](qint64 bytes) -> QString {
                        if (bytes < 1024) return QString::number(bytes) + " B";
                        if (bytes < 1024 * 1024) return QString::number(bytes / 1024.0, 'f', 1) + " KB";
                        if (bytes < 1024LL * 1024 * 1024)
                            return QString::number(bytes / (1024.0 * 1024.0), 'f', 1) + " MB";
                        return QString::number(bytes / (1024.0 * 1024.0 * 1024.0), 'f', 2) + " GB";
                    };

                    info.data_size = formatSize(dataBytes);
                    info.index_size = formatSize(indexBytes);
                }
            }
        }
        query.finish();
    }

    // 按预定义顺序输出
    for (const QString& table : tables) {
        list.append(infoMap.value(table));
    }
    return list;
}
