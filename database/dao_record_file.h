#ifndef DAO_RECORD_FILE_H
#define DAO_RECORD_FILE_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoRecordFile {
public:
    bool addRecordFile(const RecordFileInfo& record);
    bool updateRecordFile(const RecordFileInfo& record);
    bool deleteRecordFile(int record_id);
    RecordFileInfo queryRecordById(int record_id);
    QList<RecordFileInfo> queryRecordsByCourse(int course_id);
    QList<RecordFileInfo> queryAllRecords();
    bool bindRecordToCourse(int record_id, int course_id);
};

#endif // DAO_RECORD_FILE_H