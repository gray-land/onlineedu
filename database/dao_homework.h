#ifndef DAO_HOMEWORK_H
#define DAO_HOMEWORK_H

#include "global_def.h"
#include <QString>
#include <QList>

class DaoHomework {
public:
    bool submitHomework(const HomeworkInfo& homework);
    QList<HomeworkInfo> queryHomeworkList(int course_id);
    QList<HomeworkInfo> queryHomeworkByStudent(int stu_id);
    QList<HomeworkInfo> queryHomeworkByTeacher(int tea_id);
    HomeworkInfo queryHomeworkById(int hw_id);
    bool gradeHomework(int hw_id, int score, const QString& comment);
};

#endif // DAO_HOMEWORK_H
