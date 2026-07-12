#ifndef DAO_HOMEWORK_H
#define DAO_HOMEWORK_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoHomework {
public:
    QVariant createHomework(const HomeworkInfo& homework);
    bool updateHomework(const HomeworkInfo& homework);
    bool deleteHomework(int hw_id);
    bool updateHomeworkStatus(int hw_id, int status);
    bool submitHomework(const HomeworkInfo& homework);
    bool gradeHomework(int hw_id, int score, const QString& comment, const QString& score_level = "");
    bool autoArchiveHomework(int hw_id);
    
    QList<HomeworkInfo> queryHomeworkList(int course_id);
    QList<HomeworkInfo> queryHomeworkByStudent(int stu_id);
    QList<HomeworkInfo> queryHomeworkByTeacher(int tea_id);
    QList<HomeworkInfo> queryPublishedHomework(int course_id);
    QList<HomeworkInfo> queryHomeworkByStatus(int tea_id, int status);
    
    HomeworkInfo queryHomeworkById(int hw_id);
    
    QList<HomeworkInfo> queryStudentSubmitStatus(int hw_id);
    QList<HomeworkInfo> queryUnsubmittedStudents(int hw_id);
    QList<HomeworkInfo> querySubmittedHomework(int hw_id);
    QList<HomeworkInfo> queryCorrectedHomework(int hw_id);
    QList<HomeworkInfo> queryLateSubmissions(int hw_id);
    
    bool addHomeworkFile(const HomeworkFileInfo& file);
    bool deleteHomeworkFile(int file_id);
    QList<HomeworkFileInfo> queryHomeworkFiles(int hw_id);
    QList<HomeworkFileInfo> queryStudentSubmitFiles(int hw_id, int stu_id);
    QList<HomeworkFileInfo> queryCorrectionFiles(int hw_id, int stu_id);
    
    int getSubmitCount(int hw_id);
    int getCorrectedCount(int hw_id);
    int getUnsubmittedCount(int hw_id);
};

#endif // DAO_HOMEWORK_H
