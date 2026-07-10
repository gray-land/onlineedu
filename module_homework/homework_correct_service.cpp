#include "homework_correct_service.h"
#include "dao_homework.h"
#include <QDesktopServices>
#include <QUrl>

QList<HomeworkInfo> HomeworkCorrectService::getHomeworkListByTeacher(int tea_id) {
    DaoHomework dao;
    return dao.queryHomeworkByTeacher(tea_id);
}

HomeworkInfo HomeworkCorrectService::getHomeworkDetail(int hw_id) {
    DaoHomework dao;
    return dao.queryHomeworkById(hw_id);
}

bool HomeworkCorrectService::gradeHomework(int hw_id, int score, const QString& comment) {
    DaoHomework dao;
    return dao.gradeHomework(hw_id, score, comment);
}

bool HomeworkCorrectService::openHomeworkFile(int hw_id) {
    DaoHomework dao;
    HomeworkInfo hw = dao.queryHomeworkById(hw_id);
    if (hw.hw_id == 0 || hw.file_path.isEmpty()) {
        return false;
    }
    return QDesktopServices::openUrl(QUrl::fromLocalFile(hw.file_path));
}
