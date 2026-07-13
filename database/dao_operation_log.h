#ifndef DAO_OPERATION_LOG_H
#define DAO_OPERATION_LOG_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoOperationLog {
public:
    bool insertLog(const OperationLog& log);
    QList<OperationLog> queryLogsByUser(int user_id);
    QList<OperationLog> queryLogsByType(const QString& operation_type);
    QList<OperationLog> queryLogsByTarget(const QString& target, int target_id);
    QList<OperationLog> queryAllLogs();
    QList<OperationLog> queryLogsByTimeRange(const QString& start_time, const QString& end_time);
};

#endif // DAO_OPERATION_LOG_H