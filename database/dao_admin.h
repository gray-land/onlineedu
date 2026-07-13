#ifndef DAO_ADMIN_H
#define DAO_ADMIN_H

#include <QString>
#include <QList>
#include <QVariant>

struct DbStorageInfo {
    QString table_name;
    int row_count;
    QString data_size;
    QString index_size;
};

struct PlatformStats {
    int total_users;
    int total_students;
    int total_teachers;
    int total_admins;
    int total_courses;
    int pending_courses;
    int approved_courses;
    int rejected_courses;
    int total_homeworks;
    int total_submissions;
    int total_danmu;
    int total_live_streams;
    int total_record_files;
};

class DaoAdmin {
public:
    PlatformStats getPlatformStats();

    // Homework stats
    int countAllHomeworks();
    int countAllSubmissions();
    int countCorrectedSubmissions();

    // Live stream stats
    int countAllLiveStreams();

    // Record file stats
    int countAllRecordFiles();

    // System maintenance
    QList<DbStorageInfo> getDbStorageInfo();
};

#endif // DAO_ADMIN_H
