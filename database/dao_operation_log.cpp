#include "dao_operation_log.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

bool DaoOperationLog::insertLog(const OperationLog& log) {
    QString userName = DbManager::escapeString(log.user_name);
    QString opType = DbManager::escapeString(log.operation_type);
    QString opTarget = DbManager::escapeString(log.operation_target);
    QString opDetail = DbManager::escapeString(log.operation_detail);
    
    QString sql = QString("INSERT INTO t_operation_log (user_id, user_name, user_role, "
                          "operation_type, operation_target, target_id, operation_detail) "
                          "VALUES (%1, '%2', %3, '%4', '%5', %6, '%7')")
                      .arg(log.user_id)
                      .arg(userName)
                      .arg(log.user_role)
                      .arg(opType)
                      .arg(opTarget)
                      .arg(log.target_id)
                      .arg(opDetail);
    return DbManager::execSQL(sql);
}

QList<OperationLog> DaoOperationLog::queryLogsByUser(int user_id) {
    QList<OperationLog> list;
    QString sql = QString("SELECT log_id, user_id, user_name, user_role, operation_type, "
                          "operation_target, target_id, operation_detail, operation_time, ip_address "
                          "FROM t_operation_log WHERE user_id = %1 ORDER BY operation_time DESC").arg(user_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        OperationLog log;
        log.log_id = query.value(0).toInt();
        log.user_id = query.value(1).toInt();
        log.user_name = query.value(2).toString();
        log.user_role = query.value(3).toInt();
        log.operation_type = query.value(4).toString();
        log.operation_target = query.value(5).toString();
        log.target_id = query.value(6).toInt();
        log.operation_detail = query.value(7).toString();
        log.operation_time = query.value(8).toString();
        log.ip_address = query.value(9).toString();
        list.append(log);
    }
    query.finish();
    return list;
}

QList<OperationLog> DaoOperationLog::queryLogsByType(const QString& operation_type) {
    QList<OperationLog> list;
    QString opType = DbManager::escapeString(operation_type);
    QString sql = QString("SELECT log_id, user_id, user_name, user_role, operation_type, "
                          "operation_target, target_id, operation_detail, operation_time, ip_address "
                          "FROM t_operation_log WHERE operation_type = '%1' ORDER BY operation_time DESC").arg(opType);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        OperationLog log;
        log.log_id = query.value(0).toInt();
        log.user_id = query.value(1).toInt();
        log.user_name = query.value(2).toString();
        log.user_role = query.value(3).toInt();
        log.operation_type = query.value(4).toString();
        log.operation_target = query.value(5).toString();
        log.target_id = query.value(6).toInt();
        log.operation_detail = query.value(7).toString();
        log.operation_time = query.value(8).toString();
        log.ip_address = query.value(9).toString();
        list.append(log);
    }
    query.finish();
    return list;
}

QList<OperationLog> DaoOperationLog::queryLogsByTarget(const QString& target, int target_id) {
    QList<OperationLog> list;
    QString tgt = DbManager::escapeString(target);
    QString sql = QString("SELECT log_id, user_id, user_name, user_role, operation_type, "
                          "operation_target, target_id, operation_detail, operation_time, ip_address "
                          "FROM t_operation_log WHERE operation_target = '%1' AND target_id = %2 "
                          "ORDER BY operation_time DESC")
                      .arg(tgt).arg(target_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        OperationLog log;
        log.log_id = query.value(0).toInt();
        log.user_id = query.value(1).toInt();
        log.user_name = query.value(2).toString();
        log.user_role = query.value(3).toInt();
        log.operation_type = query.value(4).toString();
        log.operation_target = query.value(5).toString();
        log.target_id = query.value(6).toInt();
        log.operation_detail = query.value(7).toString();
        log.operation_time = query.value(8).toString();
        log.ip_address = query.value(9).toString();
        list.append(log);
    }
    query.finish();
    return list;
}

QList<OperationLog> DaoOperationLog::queryAllLogs() {
    QList<OperationLog> list;
    QString sql = QString("SELECT log_id, user_id, user_name, user_role, operation_type, "
                          "operation_target, target_id, operation_detail, operation_time, ip_address "
                          "FROM t_operation_log ORDER BY operation_time DESC");
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        OperationLog log;
        log.log_id = query.value(0).toInt();
        log.user_id = query.value(1).toInt();
        log.user_name = query.value(2).toString();
        log.user_role = query.value(3).toInt();
        log.operation_type = query.value(4).toString();
        log.operation_target = query.value(5).toString();
        log.target_id = query.value(6).toInt();
        log.operation_detail = query.value(7).toString();
        log.operation_time = query.value(8).toString();
        log.ip_address = query.value(9).toString();
        list.append(log);
    }
    query.finish();
    return list;
}

QList<OperationLog> DaoOperationLog::queryLogsByTimeRange(const QString& start_time, const QString& end_time) {
    QList<OperationLog> list;
    QString start = DbManager::escapeString(start_time);
    QString end = DbManager::escapeString(end_time);
    QString sql = QString("SELECT log_id, user_id, user_name, user_role, operation_type, "
                          "operation_target, target_id, operation_detail, operation_time, ip_address "
                          "FROM t_operation_log WHERE operation_time BETWEEN '%1' AND '%2' "
                          "ORDER BY operation_time DESC")
                      .arg(start).arg(end);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        OperationLog log;
        log.log_id = query.value(0).toInt();
        log.user_id = query.value(1).toInt();
        log.user_name = query.value(2).toString();
        log.user_role = query.value(3).toInt();
        log.operation_type = query.value(4).toString();
        log.operation_target = query.value(5).toString();
        log.target_id = query.value(6).toInt();
        log.operation_detail = query.value(7).toString();
        log.operation_time = query.value(8).toString();
        log.ip_address = query.value(9).toString();
        list.append(log);
    }
    query.finish();
    return list;
}
