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
                            bool allow_late, int correct_type, int status = 0);
    
    bool updateHomework(int hw_id, const QString& title, const QString& content,
                        const QString& deadline, bool allow_late, int correct_type);
    
    bool publishHomework(int hw_id);
    
    bool withdrawHomework(int hw_id);
    
    bool addHomeworkFiles(int hw_id, const QStringList& filePaths, int uploader_id);
    bool addCorrectionFiles(int submit_id, const QStringList& filePaths, int teacher_id);
    
    bool deleteHomeworkFile(int file_id);
    
    QList<HomeworkInfo> getTeacherHomeworkList(int tea_id);
    QList<HomeworkInfo> getActiveHomeworkByTeacher(int tea_id);
    QList<HomeworkInfo> getStudentAvailableHomework(int stu_id);
    
    HomeworkInfo getHomeworkDetail(int hw_id);
    
    QList<HomeworkSubmitInfo> getStudentSubmitStatus(int hw_id);
    QList<HomeworkSubmitInfo> getPendingCorrection(int hw_id);
    QList<HomeworkSubmitInfo> getCorrectedSubmits(int hw_id);
    QList<HomeworkSubmitInfo> getLateSubmissions(int hw_id);
    QList<HomeworkSubmitInfo> getTeacherPendingCorrection(int tea_id);
    QList<HomeworkSubmitInfo> getStudentSubmittedUncorrected(int stu_id);
    QList<HomeworkSubmitInfo> getStudentCorrected(int stu_id);
    QList<HomeworkSubmitInfo> getSubmissionsByHomeworkAndStudent(int homework_id, int stu_id);
    
    QList<HomeworkFileInfo> getHomeworkFiles(int hw_id);
    QList<HomeworkFileInfo> getSubmitFiles(int submit_id);
    QList<HomeworkFileInfo> getCorrectionFiles(int submit_id);
    
    QVariant submitHomework(int homework_id, int stu_id, const QString& content, int version, bool is_late);
    bool gradeHomework(int submit_id, int score, const QString& comment, const QString& level = "");
    
    int getSubmitCount(int hw_id);
    int getCorrectedCount(int hw_id);
    int getUnsubmittedCount(int hw_id);
    int getMaxVersion(int homework_id, int stu_id);
    
    bool exportUnsubmittedList(int hw_id, const QString& filePath);
    bool batchRemindUnsubmitted(int hw_id);
    
    bool downloadStudentFiles(int submit_id, const QString& destDir);
    bool downloadAllStudentFiles(int hw_id, const QString& destDir);
    
private:
    void logOperation(int user_id, const QString& user_name, int user_role,
                      const QString& operation_type, const QString& target,
                      int target_id, const QString& detail);
    
    QString getFileExtension(const QString& fileName);
    QString getFileType(const QString& extension);
};

#endif // HOMEWORK_MANAGER_SERVICE_H