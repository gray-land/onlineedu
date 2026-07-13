#include "homework_correct_service.h"
#include "dao_homework.h"
#include <QDesktopServices>
#include <QUrl>
#include <QMessageBox>

QList<HomeworkInfo> HomeworkCorrectService::getHomeworkListByTeacher(int tea_id) {
    DaoHomework dao;
    return dao.queryHomeworkByTeacher(tea_id);
}

HomeworkInfo HomeworkCorrectService::getHomeworkDetail(int hw_id) {
    DaoHomework dao;
    return dao.queryHomeworkById(hw_id);
}

bool HomeworkCorrectService::gradeHomework(int submit_id, int score, const QString& comment, const QString& level) {
    DaoHomeworkSubmit dao;
    return dao.gradeHomework(submit_id, score, comment, level);
}

bool HomeworkCorrectService::openHomeworkFile(int hw_id) {
    DaoHomework dao;
    QList<HomeworkFileInfo> files = dao.queryHomeworkFiles(hw_id);
    
    if (files.isEmpty()) {
        return false;
    }
    
    return QDesktopServices::openUrl(QUrl::fromLocalFile(files.first().file_path));
}