#ifndef DAO_HOMEWORK_H
#define DAO_HOMEWORK_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoHomework {
public:
    QVariant createHomework(const HomeworkInfo& homework);
    bool updateHomework(const HomeworkInfo& homework);
    bool withdrawHomework(int hw_id);
    bool deleteHomework(int hw_id);
    
    HomeworkInfo queryHomeworkById(int hw_id);
    QList<HomeworkInfo> queryHomeworkByTeacher(int tea_id);
    QList<HomeworkInfo> queryHomeworkByCourse(int course_id);
    QList<HomeworkInfo> queryActiveHomeworkByTeacher(int tea_id);
    QList<HomeworkInfo> queryStudentAvailableHomework(int stu_id);
    
    int getSubmitCount(int hw_id);
    int getCorrectedCount(int hw_id);
    int getUnsubmittedCount(int hw_id);
    
    bool addHomeworkFile(const HomeworkFileInfo& file);
    bool deleteHomeworkFile(int file_id);
    QList<HomeworkFileInfo> queryHomeworkFiles(int hw_id);
};

class DaoHomeworkSubmit {
public:
    QVariant submitHomework(const HomeworkSubmitInfo& submit);
    bool gradeHomework(int submit_id, int score, const QString& comment, const QString& level = "");
    bool updateSubmitStatus(int submit_id, int status);
    
    HomeworkSubmitInfo querySubmitById(int submit_id);
    QList<HomeworkSubmitInfo> querySubmitsByHomework(int homework_id);
    QList<HomeworkSubmitInfo> querySubmitsByStudent(int stu_id);
    QList<HomeworkSubmitInfo> querySubmitsByHomeworkAndStudent(int homework_id, int stu_id);
    QList<HomeworkSubmitInfo> queryPendingCorrection(int homework_id);
    QList<HomeworkSubmitInfo> queryCorrectedSubmits(int homework_id);
    QList<HomeworkSubmitInfo> queryLateSubmissions(int homework_id);
    
    QList<HomeworkSubmitInfo> queryTeacherPendingCorrection(int tea_id);
    QList<HomeworkSubmitInfo> queryStudentSubmittedUncorrected(int stu_id);
    QList<HomeworkSubmitInfo> queryStudentCorrected(int stu_id);
    
    int getMaxVersion(int homework_id, int stu_id);
    
    bool addSubmitFile(const HomeworkFileInfo& file);
    bool deleteSubmitFile(int file_id);
    QList<HomeworkFileInfo> querySubmitFiles(int submit_id);
    QList<HomeworkFileInfo> queryCorrectionFiles(int submit_id);
};

#endif // DAO_HOMEWORK_H