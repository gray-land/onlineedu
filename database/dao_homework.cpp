#include "dao_homework.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>
#include <QSqlError>

QVariant DaoHomework::createHomework(const HomeworkInfo& homework) {
    QString title = DbManager::escapeString(homework.hw_title);
    QString content = DbManager::escapeString(homework.hw_content);
    QString deadline = homework.deadline.isEmpty() ? "NULL" : QString("'%1'").arg(DbManager::escapeString(homework.deadline));
    
    QString sql = QString("INSERT INTO t_homework (course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, correct_type, is_cancel, status) "
                          "VALUES (%1, %2, '%3', '%4', %5, %6, %7, 0, %8)")
                      .arg(homework.course_id)
                      .arg(homework.tea_id)
                      .arg(title)
                      .arg(content)
                      .arg(deadline)
                      .arg(homework.allow_late)
                      .arg(homework.correct_type)
                      .arg(homework.status);
    
    if (DbManager::execSQL(sql)) {
        return DbManager::getLastInsertId();
    }
    return QVariant();
}

bool DaoHomework::updateHomework(const HomeworkInfo& homework) {
    QString title = DbManager::escapeString(homework.hw_title);
    QString content = DbManager::escapeString(homework.hw_content);
    QString deadline = DbManager::escapeString(homework.deadline);
    
    QString sql = QString("UPDATE t_homework SET hw_title = '%1', hw_content = '%2', "
                          "deadline = '%3', allow_late = %4, correct_type = %5, status = %6 "
                          "WHERE hw_id = %7")
                      .arg(title)
                      .arg(content)
                      .arg(deadline)
                      .arg(homework.allow_late)
                      .arg(homework.correct_type)
                      .arg(homework.status)
                      .arg(homework.hw_id);
    return DbManager::execSQL(sql);
}

bool DaoHomework::withdrawHomework(int hw_id) {
    QString sql = QString("UPDATE t_homework SET is_cancel = 1 WHERE hw_id = %1").arg(hw_id);
    return DbManager::execSQL(sql);
}

bool DaoHomework::deleteHomework(int hw_id) {
    QString sql = QString("DELETE FROM t_homework WHERE hw_id = %1").arg(hw_id);
    return DbManager::execSQL(sql);
}

HomeworkInfo DaoHomework::queryHomeworkById(int hw_id) {
    HomeworkInfo hw;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.allow_late, h.correct_type, h.is_cancel, h.status, "
                          "h.create_time, h.update_time, c.course_name "
                          "FROM t_homework h "
                          "LEFT JOIN t_course c ON h.course_id = c.course_id "
                          "WHERE h.hw_id = %1").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.allow_late = query.value(6).toInt();
        hw.correct_type = query.value(7).toInt();
        hw.is_cancel = query.value(8).toInt();
        hw.status = query.value(9).toInt();
        hw.create_time = query.value(10).toString();
        hw.update_time = query.value(11).toString();
        hw.course_name = query.value(12).toString();
    }
    query.finish();
    return hw;
}

QList<HomeworkInfo> DaoHomework::queryHomeworkByTeacher(int tea_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.allow_late, h.correct_type, h.is_cancel, h.status, "
                          "h.create_time, h.update_time, c.course_name "
                          "FROM t_homework h "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "WHERE h.tea_id = %1 ORDER BY h.create_time DESC").arg(tea_id);

    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.allow_late = query.value(6).toInt();
        hw.correct_type = query.value(7).toInt();
        hw.is_cancel = query.value(8).toInt();
        hw.status = query.value(9).toInt();
        hw.create_time = query.value(10).toString();
        hw.update_time = query.value(11).toString();
        hw.course_name = query.value(12).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryHomeworkByCourse(int course_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.allow_late, h.correct_type, h.is_cancel, h.status, "
                          "h.create_time, h.update_time, c.course_name "
                          "FROM t_homework h "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "WHERE h.course_id = %1 AND h.is_cancel = 0 ORDER BY h.deadline ASC").arg(course_id);

    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.allow_late = query.value(6).toInt();
        hw.correct_type = query.value(7).toInt();
        hw.is_cancel = query.value(8).toInt();
        hw.status = query.value(9).toInt();
        hw.create_time = query.value(10).toString();
        hw.update_time = query.value(11).toString();
        hw.course_name = query.value(12).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryActiveHomeworkByTeacher(int tea_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.allow_late, h.correct_type, h.is_cancel, h.status, "
                          "h.create_time, h.update_time, c.course_name "
                          "FROM t_homework h "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "WHERE h.tea_id = %1 AND h.is_cancel = 0 AND h.status = 1 ORDER BY h.deadline ASC").arg(tea_id);

    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.allow_late = query.value(6).toInt();
        hw.correct_type = query.value(7).toInt();
        hw.is_cancel = query.value(8).toInt();
        hw.status = query.value(9).toInt();
        hw.create_time = query.value(10).toString();
        hw.update_time = query.value(11).toString();
        hw.course_name = query.value(12).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryStudentAvailableHomework(int stu_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.allow_late, h.correct_type, h.is_cancel, h.status, "
                          "h.create_time, h.update_time, c.course_name "
                          "FROM t_homework h "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "JOIN course_class cc ON c.course_id = cc.course_id "
                          "JOIN course_enrollment ce ON cc.class_id = ce.class_id AND ce.stu_id = %1 "
                          "LEFT JOIN t_homework_submit s ON h.hw_id = s.homework_id AND s.stu_id = %1 "
                          "WHERE h.is_cancel = 0 AND h.status = 1 AND s.submit_id IS NULL "
                          "ORDER BY h.deadline ASC").arg(stu_id);

    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.allow_late = query.value(6).toInt();
        hw.correct_type = query.value(7).toInt();
        hw.is_cancel = query.value(8).toInt();
        hw.status = query.value(9).toInt();
        hw.create_time = query.value(10).toString();
        hw.update_time = query.value(11).toString();
        hw.course_name = query.value(12).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

int DaoHomework::getSubmitCount(int hw_id) {
    QString sql = QString("SELECT COUNT(*) FROM t_homework_submit WHERE homework_id = %1").arg(hw_id);
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        int result = query.value(0).toInt();
        query.finish();
        return result;
    }
    query.finish();
    return 0;
}

int DaoHomework::getCorrectedCount(int hw_id) {
    QString sql = QString("SELECT COUNT(*) FROM t_homework_submit WHERE homework_id = %1 AND status = 2").arg(hw_id);
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        int result = query.value(0).toInt();
        query.finish();
        return result;
    }
    query.finish();
    return 0;
}

int DaoHomework::getUnsubmittedCount(int hw_id) {
    QString sql = QString("SELECT COUNT(DISTINCT ce.stu_id) FROM course_enrollment ce "
                          "JOIN course_class cc ON ce.class_id = cc.class_id "
                          "JOIN t_homework h ON cc.course_id = h.course_id "
                          "LEFT JOIN t_homework_submit s ON ce.stu_id = s.stu_id AND s.homework_id = h.hw_id "
                          "WHERE h.hw_id = %1 AND s.submit_id IS NULL").arg(hw_id);
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        int result = query.value(0).toInt();
        query.finish();
        return result;
    }
    query.finish();
    return 0;
}

bool DaoHomework::addHomeworkFile(const HomeworkFileInfo& file) {
    QString fileName = DbManager::escapeString(file.file_name);
    QString filePath = DbManager::escapeString(file.file_path);
    QString fileType = DbManager::escapeString(file.file_type);
    
    QString sql = QString("INSERT INTO t_homework_file (hw_id, file_name, file_path, "
                          "file_size, file_type, uploader_id, uploader_type, is_correction) "
                          "VALUES (%1, '%2', '%3', %4, '%5', %6, %7, %8)")
                      .arg(file.hw_id)
                      .arg(fileName)
                      .arg(filePath)
                      .arg(file.file_size)
                      .arg(fileType)
                      .arg(file.uploader_id)
                      .arg(file.uploader_type)
                      .arg(file.is_correction);
    return DbManager::execSQL(sql);
}

bool DaoHomework::deleteHomeworkFile(int file_id) {
    QString sql = QString("DELETE FROM t_homework_file WHERE file_id = %1").arg(file_id);
    return DbManager::execSQL(sql);
}

QList<HomeworkFileInfo> DaoHomework::queryHomeworkFiles(int hw_id) {
    QList<HomeworkFileInfo> list;
    QString sql = QString("SELECT file_id, hw_id, submit_id, file_name, file_path, file_size, "
                          "file_type, upload_time, uploader_id, uploader_type, is_correction "
                          "FROM t_homework_file WHERE hw_id = %1 AND submit_id IS NULL").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkFileInfo file;
        file.file_id = query.value(0).toInt();
        file.hw_id = query.value(1).toInt();
        file.submit_id = query.value(2).toInt();
        file.file_name = query.value(3).toString();
        file.file_path = query.value(4).toString();
        file.file_size = query.value(5).toLongLong();
        file.file_type = query.value(6).toString();
        file.upload_time = query.value(7).toString();
        file.uploader_id = query.value(8).toInt();
        file.uploader_type = query.value(9).toInt();
        file.is_correction = query.value(10).toInt();
        list.append(file);
    }
    query.finish();
    return list;
}

QVariant DaoHomeworkSubmit::submitHomework(const HomeworkSubmitInfo& submit) {
    QString content = DbManager::escapeString(submit.content);
    
    QString sql = QString("INSERT INTO t_homework_submit (homework_id, stu_id, content, "
                          "version, is_late, status) "
                          "VALUES (%1, %2, '%3', %4, %5, 1)")
                      .arg(submit.homework_id)
                      .arg(submit.stu_id)
                      .arg(content)
                      .arg(submit.version)
                      .arg(submit.is_late);
    
    if (DbManager::execSQL(sql)) {
        return DbManager::getLastInsertId();
    }
    return QVariant();
}

bool DaoHomeworkSubmit::gradeHomework(int submit_id, int score, const QString& comment, const QString& level) {
    QString escapedComment = DbManager::escapeString(comment);
    QString escapedLevel = DbManager::escapeString(level);
    
    QString sql = QString("UPDATE t_homework_submit SET score = %1, teacher_comment = '%2', level = '%3', "
                          "correct_time = NOW(), status = 2 WHERE submit_id = %4")
                      .arg(score)
                      .arg(escapedComment)
                      .arg(escapedLevel)
                      .arg(submit_id);
    return DbManager::execSQL(sql);
}

bool DaoHomeworkSubmit::updateSubmitStatus(int submit_id, int status) {
    QString sql = QString("UPDATE t_homework_submit SET status = %1 WHERE submit_id = %2").arg(status).arg(submit_id);
    return DbManager::execSQL(sql);
}

HomeworkSubmitInfo DaoHomeworkSubmit::querySubmitById(int submit_id) {
    HomeworkSubmitInfo submit;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.submit_id = %1").arg(submit_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
    }
    query.finish();
    return submit;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::querySubmitsByHomework(int homework_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.homework_id = %1 ORDER BY s.submit_time DESC").arg(homework_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::querySubmitsByStudent(int stu_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.stu_id = %1 ORDER BY s.submit_time DESC").arg(stu_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::querySubmitsByHomeworkAndStudent(int homework_id, int stu_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.homework_id = %1 AND s.stu_id = %2 ORDER BY s.version DESC").arg(homework_id).arg(stu_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::queryPendingCorrection(int homework_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.homework_id = %1 AND s.status = 1 ORDER BY s.submit_time ASC").arg(homework_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::queryCorrectedSubmits(int homework_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.homework_id = %1 AND s.status = 2 ORDER BY s.correct_time DESC").arg(homework_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::queryLateSubmissions(int homework_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.homework_id = %1 AND s.is_late = 1 ORDER BY s.submit_time DESC").arg(homework_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::queryTeacherPendingCorrection(int tea_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE h.tea_id = %1 AND s.status = 1 ORDER BY s.submit_time DESC").arg(tea_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::queryStudentSubmittedUncorrected(int stu_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "JOIN course_class cc ON c.course_id = cc.course_id "
                          "JOIN course_enrollment ce ON cc.class_id = ce.class_id AND ce.stu_id = %1 "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.stu_id = %1 AND s.status = 1 ORDER BY s.submit_time DESC").arg(stu_id);

    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

QList<HomeworkSubmitInfo> DaoHomeworkSubmit::queryStudentCorrected(int stu_id) {
    QList<HomeworkSubmitInfo> list;
    QString sql = QString("SELECT s.submit_id, s.homework_id, s.stu_id, s.content, "
                          "s.version, s.is_late, s.score, s.level, s.teacher_comment, "
                          "s.submit_time, s.correct_time, s.status, "
                          "u.real_name AS stu_name, h.hw_title, h.deadline, c.course_name "
                          "FROM t_homework_submit s "
                          "JOIN t_homework h ON s.homework_id = h.hw_id "
                          "JOIN t_course c ON h.course_id = c.course_id "
                          "JOIN course_class cc ON c.course_id = cc.course_id "
                          "JOIN course_enrollment ce ON cc.class_id = ce.class_id AND ce.stu_id = %1 "
                          "LEFT JOIN t_user u ON s.stu_id = u.user_id "
                          "WHERE s.stu_id = %1 AND s.status = 2 ORDER BY s.correct_time DESC").arg(stu_id);

    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkSubmitInfo submit;
        submit.submit_id = query.value(0).toInt();
        submit.homework_id = query.value(1).toInt();
        submit.stu_id = query.value(2).toInt();
        submit.content = query.value(3).toString();
        submit.version = query.value(4).toInt();
        submit.is_late = query.value(5).toInt();
        submit.score = query.value(6).toInt();
        submit.level = query.value(7).toString();
        submit.teacher_comment = query.value(8).toString();
        submit.submit_time = query.value(9).toString();
        submit.correct_time = query.value(10).toString();
        submit.status = query.value(11).toInt();
        submit.stu_name = query.value(12).toString();
        submit.hw_title = query.value(13).toString();
        submit.deadline = query.value(14).toString();
        submit.course_name = query.value(15).toString();
        list.append(submit);
    }
    query.finish();
    return list;
}

int DaoHomeworkSubmit::getMaxVersion(int homework_id, int stu_id) {
    QString sql = QString("SELECT MAX(version) FROM t_homework_submit WHERE homework_id = %1 AND stu_id = %2").arg(homework_id).arg(stu_id);
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next() && !query.value(0).isNull()) {
        int result = query.value(0).toInt();
        query.finish();
        return result;
    }
    query.finish();
    return 0;
}

bool DaoHomeworkSubmit::addSubmitFile(const HomeworkFileInfo& file) {
    QString fileName = DbManager::escapeString(file.file_name);
    QString filePath = DbManager::escapeString(file.file_path);
    QString fileType = DbManager::escapeString(file.file_type);
    
    QString sql = QString("INSERT INTO t_homework_file (hw_id, submit_id, file_name, file_path, "
                          "file_size, file_type, uploader_id, uploader_type, is_correction) "
                          "VALUES (%1, %2, '%3', '%4', %5, '%6', %7, %8, %9)")
                      .arg(file.hw_id)
                      .arg(file.submit_id)
                      .arg(fileName)
                      .arg(filePath)
                      .arg(file.file_size)
                      .arg(fileType)
                      .arg(file.uploader_id)
                      .arg(file.uploader_type)
                      .arg(file.is_correction);
    return DbManager::execSQL(sql);
}

bool DaoHomeworkSubmit::deleteSubmitFile(int file_id) {
    QString sql = QString("DELETE FROM t_homework_file WHERE file_id = %1").arg(file_id);
    return DbManager::execSQL(sql);
}

QList<HomeworkFileInfo> DaoHomeworkSubmit::querySubmitFiles(int submit_id) {
    QList<HomeworkFileInfo> list;
    QString sql = QString("SELECT file_id, hw_id, submit_id, file_name, file_path, file_size, "
                          "file_type, upload_time, uploader_id, uploader_type, is_correction "
                          "FROM t_homework_file WHERE submit_id = %1 AND is_correction = 0").arg(submit_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkFileInfo file;
        file.file_id = query.value(0).toInt();
        file.hw_id = query.value(1).toInt();
        file.submit_id = query.value(2).toInt();
        file.file_name = query.value(3).toString();
        file.file_path = query.value(4).toString();
        file.file_size = query.value(5).toLongLong();
        file.file_type = query.value(6).toString();
        file.upload_time = query.value(7).toString();
        file.uploader_id = query.value(8).toInt();
        file.uploader_type = query.value(9).toInt();
        file.is_correction = query.value(10).toInt();
        list.append(file);
    }
    query.finish();
    return list;
}

QList<HomeworkFileInfo> DaoHomeworkSubmit::queryCorrectionFiles(int submit_id) {
    QList<HomeworkFileInfo> list;
    QString sql = QString("SELECT file_id, hw_id, submit_id, file_name, file_path, file_size, "
                          "file_type, upload_time, uploader_id, uploader_type, is_correction "
                          "FROM t_homework_file WHERE submit_id = %1 AND is_correction = 1").arg(submit_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkFileInfo file;
        file.file_id = query.value(0).toInt();
        file.hw_id = query.value(1).toInt();
        file.submit_id = query.value(2).toInt();
        file.file_name = query.value(3).toString();
        file.file_path = query.value(4).toString();
        file.file_size = query.value(5).toLongLong();
        file.file_type = query.value(6).toString();
        file.upload_time = query.value(7).toString();
        file.uploader_id = query.value(8).toInt();
        file.uploader_type = query.value(9).toInt();
        file.is_correction = query.value(10).toInt();
        list.append(file);
    }
    query.finish();
    return list;
}