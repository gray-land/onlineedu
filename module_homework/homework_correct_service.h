#ifndef HOMEWORK_CORRECT_SERVICE_H
#define HOMEWORK_CORRECT_SERVICE_H

#include "global_def.h"
#include <QList>
#include <QString>

class HomeworkCorrectService {
public:
    QList<HomeworkInfo> getHomeworkListByTeacher(int tea_id);
    HomeworkInfo getHomeworkDetail(int hw_id);
    bool gradeHomework(int hw_id, int score, const QString& comment);
    bool openHomeworkFile(int hw_id);
};

#endif // HOMEWORK_CORRECT_SERVICE_H
