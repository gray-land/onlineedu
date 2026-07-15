#include "dao_record_file.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QDebug>

bool DaoRecordFile::addRecordFile(const RecordFileInfo& record) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    qDebug() << "[DB] INSERT record_file: course_id=" << record.course_id
             << " file_path=" << record.file_path
             << " file_size=" << record.file_size
             << " duration=" << record.duration;

    QSqlQuery query(db);
    query.finish();
    query.prepare("INSERT INTO record_file (course_id, file_path, file_size, duration, create_time) "
                  "VALUES (:course_id, :file_path, :file_size, :duration, :create_time)");
    query.bindValue(":course_id", record.course_id);
    query.bindValue(":file_path", record.file_path);
    query.bindValue(":file_size", record.file_size);
    query.bindValue(":duration", record.duration);
    query.bindValue(":create_time", record.create_time);

    if (!query.exec()) {
        qWarning() << "[DB] FAILED to insert record file:" << query.lastError().text();
        return false;
    }

    qDebug() << "[DB] Record file saved successfully, record_id=" << query.lastInsertId().toInt();
    return true;
}

bool DaoRecordFile::updateRecordFile(const RecordFileInfo& record) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE record_file SET course_id = :course_id, file_path = :file_path, "
                  "file_size = :file_size, duration = :duration, create_time = :create_time "
                  "WHERE record_id = :record_id");
    query.bindValue(":record_id", record.record_id);
    query.bindValue(":course_id", record.course_id);
    query.bindValue(":file_path", record.file_path);
    query.bindValue(":file_size", record.file_size);
    query.bindValue(":duration", record.duration);
    query.bindValue(":create_time", record.create_time);

    if (!query.exec()) {
        qWarning() << "Failed to update record file:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool DaoRecordFile::deleteRecordFile(int record_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("DELETE FROM record_file WHERE record_id = :record_id");
    query.bindValue(":record_id", record_id);

    if (!query.exec()) {
        qWarning() << "Failed to delete record file:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

RecordFileInfo DaoRecordFile::queryRecordById(int record_id) {
    RecordFileInfo record;
    record.record_id = -1;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return record;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT record_id, course_id, file_path, file_size, duration, create_time "
                  "FROM record_file WHERE record_id = :record_id");
    query.bindValue(":record_id", record_id);

    if (!query.exec()) {
        qWarning() << "Failed to query record file:" << query.lastError().text();
        return record;
    }

    if (query.next()) {
        record.record_id = query.value(0).toInt();
        record.course_id = query.value(1).toInt();
        record.file_path = query.value(2).toString();
        record.file_size = query.value(3).toLongLong();
        record.duration = query.value(4).toLongLong();
        record.create_time = query.value(5).toString();
    }

    return record;
}

QList<RecordFileInfo> DaoRecordFile::queryRecordsByCourse(int course_id) {
    QList<RecordFileInfo> records;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return records;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT record_id, course_id, file_path, file_size, duration, create_time "
                  "FROM record_file WHERE course_id = :course_id ORDER BY create_time DESC");
    query.bindValue(":course_id", course_id);

    if (!query.exec()) {
        qWarning() << "Failed to query records by course:" << query.lastError().text();
        return records;
    }

    while (query.next()) {
        RecordFileInfo record;
        record.record_id = query.value(0).toInt();
        record.course_id = query.value(1).toInt();
        record.file_path = query.value(2).toString();
        record.file_size = query.value(3).toLongLong();
        record.duration = query.value(4).toLongLong();
        record.create_time = query.value(5).toString();
        records.append(record);
    }

    return records;
}

QList<RecordFileInfo> DaoRecordFile::queryAllRecords() {
    QList<RecordFileInfo> records;

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return records;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("SELECT record_id, course_id, file_path, file_size, duration, create_time "
                  "FROM record_file ORDER BY create_time DESC");

    if (!query.exec()) {
        qWarning() << "Failed to query all records:" << query.lastError().text();
        return records;
    }

    while (query.next()) {
        RecordFileInfo record;
        record.record_id = query.value(0).toInt();
        record.course_id = query.value(1).toInt();
        record.file_path = query.value(2).toString();
        record.file_size = query.value(3).toLongLong();
        record.duration = query.value(4).toLongLong();
        record.create_time = query.value(5).toString();
        records.append(record);
    }

    return records;
}

bool DaoRecordFile::bindRecordToCourse(int record_id, int course_id) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        qWarning() << "Database not connected";
        return false;
    }

    QSqlQuery query(db);
    query.finish();
    query.prepare("UPDATE record_file SET course_id = :course_id WHERE record_id = :record_id");
    query.bindValue(":record_id", record_id);
    query.bindValue(":course_id", course_id);

    if (!query.exec()) {
        qWarning() << "Failed to bind record to course:" << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}