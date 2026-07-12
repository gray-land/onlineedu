#ifndef HOMEWORK_MANAGER_SERVICE_H
#define HOMEWORK_MANAGER_SERVICE_H

#include "global_def.h"
#include "dao_homework.h"
#include "dao_operation_log.h"
#include <QString>
#include <QList>
#include <QDir>
#include <QFile>

class HomeworkManagerService {
public:
    QVariant createHomework(int course_id, int tea_id, const QString& title, 
                            const QString& content, const QString& deadline,
                            bool allow_late, int grade_mode);
    
    bool updateHomework(int hw_id, const QString& title, const QString& content,
                        const QString& deadline, bool allow_late);
    
    bool publishHomework(int hw_id);
    bool withdrawHomework(int hw_id);
    bool archiveHomework(int hw_id);
    
    bool addHomeworkFiles(int hw_id, const QStringList& filePaths, int uploader_id);
    bool addCorrectionFiles(int hw_id, int stu_id, const QStringList& filePaths, int teacher_id);
    
    bool deleteHomeworkFile(int file_id);
    
    QList<HomeworkInfo> getTeacherHomeworkList(int tea_id);
    QList<HomeworkInfo> getPublishedHomework(int course_id);
    QList<HomeworkInfo> getHomeworkByStatus(int tea_id, int status);
    
    HomeworkInfo getHomeworkDetail(int hw_id);
    
    QList<HomeworkInfo> getStudentSubmitStatus(int hw_id);
    QList<HomeworkInfo> getUnsubmittedStudents(int hw_id);
    QList<HomeworkInfo> getSubmittedHomework(int hw_id);
    QList<HomeworkInfo> getCorrectedHomework(int hw_id);
    QList<HomeworkInfo> getLateSubmissions(int hw_id);
    
    QList<HomeworkFileInfo> getHomeworkFiles(int hw_id);
    QList<HomeworkFileInfo> getStudentSubmitFiles(int hw_id, int stu_id);
    QList<HomeworkFileInfo> getCorrectionFiles(int hw_id, int stu_id);
    
    bool gradeHomework(int hw_id, int score, const QString& comment, const QString& score_level = "");
    bool batchGradeHomework(int hw_id);
    bool batchRemindUnsubmitted(int hw_id);
    
    int getSubmitCount(int hw_id);
    int getCorrectedCount(int hw_id);
    int getUnsubmittedCount(int hw_id);
    
    bool exportUnsubmittedList(int hw_id, const QString& filePath);
    
    bool downloadStudentFiles(int hw_id, int stu_id, const QString& destDir);
    bool downloadAllStudentFiles(int hw_id, const QString& destDir);
    
private:
    void logOperation(int user_id, const QString& user_name, int user_role,
                      const QString& operation_type, const QString& target,
                      int target_id, const QString& detail);
    
    QString getFileExtension(const QString& fileName);
    QString getFileType(const QString& extension);
};

#endif // HOMEWORK_MANAGER_SERVICE_H