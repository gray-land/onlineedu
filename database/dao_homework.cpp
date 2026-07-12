#include "dao_homework.h"
#include "db_manager.h"
#include <QSqlQuery>
#include <QSqlDatabase>

QVariant DaoHomework::createHomework(const HomeworkInfo& homework) {
    QString title = DbManager::escapeString(homework.hw_title);
    QString content = DbManager::escapeString(homework.hw_content);
    QString deadline = DbManager::escapeString(homework.deadline);
    
    QString sql = QString("INSERT INTO t_homework (course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status) "
                          "VALUES (%1, %2, '%3', '%4', '%5', %6, %7, %8)")
                      .arg(homework.course_id)
                      .arg(homework.tea_id)
                      .arg(title)
                      .arg(content)
                      .arg(deadline)
                      .arg(homework.allow_late)
                      .arg(homework.grade_mode)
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
                          "deadline = '%3', allow_late = %4, grade_mode = %5, status = %6 "
                          "WHERE hw_id = %7")
                      .arg(title)
                      .arg(content)
                      .arg(deadline)
                      .arg(homework.allow_late)
                      .arg(homework.grade_mode)
                      .arg(homework.status)
                      .arg(homework.hw_id);
    return DbManager::execSQL(sql);
}

bool DaoHomework::deleteHomework(int hw_id) {
    QString sql = QString("DELETE FROM t_homework WHERE hw_id = %1").arg(hw_id);
    return DbManager::execSQL(sql);
}

bool DaoHomework::updateHomeworkStatus(int hw_id, int status) {
    QString sql = QString("UPDATE t_homework SET status = %1 WHERE hw_id = %2")
                      .arg(status).arg(hw_id);
    return DbManager::execSQL(sql);
}

bool DaoHomework::submitHomework(const HomeworkInfo& homework) {
    QString title = DbManager::escapeString(homework.hw_title);
    QString content = DbManager::escapeString(homework.hw_content);
    QString deadline = DbManager::escapeString(homework.deadline);
    
    QString sql = QString("INSERT INTO t_homework (course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status, stu_id, is_late) "
                          "VALUES (%1, %2, '%3', '%4', '%5', %6, %7, %8, %9, %10)")
                      .arg(homework.course_id)
                      .arg(homework.tea_id)
                      .arg(title)
                      .arg(content)
                      .arg(deadline)
                      .arg(homework.allow_late)
                      .arg(homework.grade_mode)
                      .arg(homework.status)
                      .arg(homework.stu_id)
                      .arg(homework.is_late);
    return DbManager::execSQL(sql);
}

bool DaoHomework::gradeHomework(int hw_id, int score, const QString& comment, const QString& score_level) {
    QString escapedComment = DbManager::escapeString(comment);
    QString escapedLevel = DbManager::escapeString(score_level);
    
    QString sql = QString("UPDATE t_homework SET score = %1, comment = '%2', score_level = '%3', correct_time = NOW() "
                          "WHERE hw_id = %4")
                      .arg(score)
                      .arg(escapedComment)
                      .arg(escapedLevel)
                      .arg(hw_id);
    return DbManager::execSQL(sql);
}

bool DaoHomework::autoArchiveHomework(int hw_id) {
    QString sql = QString("UPDATE t_homework SET score = 0, comment = '系统自动归档', correct_time = NOW() "
                          "WHERE hw_id = %1 AND score = 0").arg(hw_id);
    return DbManager::execSQL(sql);
}

QList<HomeworkInfo> DaoHomework::queryHomeworkList(int course_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status, stu_id, submit_time, "
                          "is_late, score, score_level, comment, correct_time, create_time, update_time "
                          "FROM t_homework WHERE course_id = %1").arg(course_id);
    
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
        hw.grade_mode = query.value(7).toInt();
        hw.status = query.value(8).toInt();
        hw.stu_id = query.value(9).toInt();
        hw.submit_time = query.value(10).toString();
        hw.is_late = query.value(11).toInt();
        hw.score = query.value(12).toInt();
        hw.score_level = query.value(13).toString();
        hw.comment = query.value(14).toString();
        hw.correct_time = query.value(15).toString();
        hw.create_time = query.value(16).toString();
        hw.update_time = query.value(17).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryHomeworkByStudent(int stu_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status, stu_id, submit_time, "
                          "is_late, score, score_level, comment, correct_time, create_time, update_time "
                          "FROM t_homework WHERE stu_id = %1").arg(stu_id);
    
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
        hw.grade_mode = query.value(7).toInt();
        hw.status = query.value(8).toInt();
        hw.stu_id = query.value(9).toInt();
        hw.submit_time = query.value(10).toString();
        hw.is_late = query.value(11).toInt();
        hw.score = query.value(12).toInt();
        hw.score_level = query.value(13).toString();
        hw.comment = query.value(14).toString();
        hw.correct_time = query.value(15).toString();
        hw.create_time = query.value(16).toString();
        hw.update_time = query.value(17).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryHomeworkByTeacher(int tea_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status, stu_id, submit_time, "
                          "is_late, score, score_level, comment, correct_time, create_time, update_time "
                          "FROM t_homework WHERE tea_id = %1").arg(tea_id);
    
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
        hw.grade_mode = query.value(7).toInt();
        hw.status = query.value(8).toInt();
        hw.stu_id = query.value(9).toInt();
        hw.submit_time = query.value(10).toString();
        hw.is_late = query.value(11).toInt();
        hw.score = query.value(12).toInt();
        hw.score_level = query.value(13).toString();
        hw.comment = query.value(14).toString();
        hw.correct_time = query.value(15).toString();
        hw.create_time = query.value(16).toString();
        hw.update_time = query.value(17).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryPublishedHomework(int course_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status, stu_id, submit_time, "
                          "is_late, score, score_level, comment, correct_time, create_time, update_time "
                          "FROM t_homework WHERE course_id = %1 AND status = 1").arg(course_id);
    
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
        hw.grade_mode = query.value(7).toInt();
        hw.status = query.value(8).toInt();
        hw.stu_id = query.value(9).toInt();
        hw.submit_time = query.value(10).toString();
        hw.is_late = query.value(11).toInt();
        hw.score = query.value(12).toInt();
        hw.score_level = query.value(13).toString();
        hw.comment = query.value(14).toString();
        hw.correct_time = query.value(15).toString();
        hw.create_time = query.value(16).toString();
        hw.update_time = query.value(17).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryHomeworkByStatus(int tea_id, int status) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status, stu_id, submit_time, "
                          "is_late, score, score_level, comment, correct_time, create_time, update_time "
                          "FROM t_homework WHERE tea_id = %1 AND status = %2")
                      .arg(tea_id).arg(status);
    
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
        hw.grade_mode = query.value(7).toInt();
        hw.status = query.value(8).toInt();
        hw.stu_id = query.value(9).toInt();
        hw.submit_time = query.value(10).toString();
        hw.is_late = query.value(11).toInt();
        hw.score = query.value(12).toInt();
        hw.score_level = query.value(13).toString();
        hw.comment = query.value(14).toString();
        hw.correct_time = query.value(15).toString();
        hw.create_time = query.value(16).toString();
        hw.update_time = query.value(17).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

HomeworkInfo DaoHomework::queryHomeworkById(int hw_id) {
    HomeworkInfo hw;
    QString sql = QString("SELECT hw_id, course_id, tea_id, hw_title, hw_content, "
                          "deadline, allow_late, grade_mode, status, stu_id, submit_time, "
                          "is_late, score, score_level, comment, correct_time, create_time, update_time "
                          "FROM t_homework WHERE hw_id = %1").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.allow_late = query.value(6).toInt();
        hw.grade_mode = query.value(7).toInt();
        hw.status = query.value(8).toInt();
        hw.stu_id = query.value(9).toInt();
        hw.submit_time = query.value(10).toString();
        hw.is_late = query.value(11).toInt();
        hw.score = query.value(12).toInt();
        hw.score_level = query.value(13).toString();
        hw.comment = query.value(14).toString();
        hw.correct_time = query.value(15).toString();
        hw.create_time = query.value(16).toString();
        hw.update_time = query.value(17).toString();
    }
    query.finish();
    return hw;
}

QList<HomeworkInfo> DaoHomework::queryStudentSubmitStatus(int hw_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.status, h.stu_id, h.submit_time, h.is_late, "
                          "h.score, h.score_level, h.comment, h.correct_time, "
                          "u.real_name AS stu_name "
                          "FROM t_homework h LEFT JOIN t_user u ON h.stu_id = u.user_id "
                          "WHERE h.hw_id = %1").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.status = query.value(6).toInt();
        hw.stu_id = query.value(7).toInt();
        hw.submit_time = query.value(8).toString();
        hw.is_late = query.value(9).toInt();
        hw.score = query.value(10).toInt();
        hw.score_level = query.value(11).toString();
        hw.comment = query.value(12).toString();
        hw.correct_time = query.value(13).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryUnsubmittedStudents(int hw_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT u.user_id, u.real_name FROM t_user u "
                          "LEFT JOIN t_homework h ON u.user_id = h.stu_id AND h.hw_id = %1 "
                          "WHERE u.role = 0 AND h.hw_id IS NULL").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.stu_id = query.value(0).toInt();
        hw.hw_title = query.value(1).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::querySubmittedHomework(int hw_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.status, h.stu_id, h.submit_time, h.is_late, "
                          "h.score, h.score_level, h.comment, h.correct_time, "
                          "u.real_name AS stu_name "
                          "FROM t_homework h LEFT JOIN t_user u ON h.stu_id = u.user_id "
                          "WHERE h.hw_id = %1 AND h.stu_id IS NOT NULL AND h.score = 0").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.status = query.value(6).toInt();
        hw.stu_id = query.value(7).toInt();
        hw.submit_time = query.value(8).toString();
        hw.is_late = query.value(9).toInt();
        hw.score = query.value(10).toInt();
        hw.score_level = query.value(11).toString();
        hw.comment = query.value(12).toString();
        hw.correct_time = query.value(13).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryCorrectedHomework(int hw_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.status, h.stu_id, h.submit_time, h.is_late, "
                          "h.score, h.score_level, h.comment, h.correct_time, "
                          "u.real_name AS stu_name "
                          "FROM t_homework h LEFT JOIN t_user u ON h.stu_id = u.user_id "
                          "WHERE h.hw_id = %1 AND h.stu_id IS NOT NULL AND h.score > 0").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.status = query.value(6).toInt();
        hw.stu_id = query.value(7).toInt();
        hw.submit_time = query.value(8).toString();
        hw.is_late = query.value(9).toInt();
        hw.score = query.value(10).toInt();
        hw.score_level = query.value(11).toString();
        hw.comment = query.value(12).toString();
        hw.correct_time = query.value(13).toString();
        list.append(hw);
    }
    query.finish();
    return list;
}

QList<HomeworkInfo> DaoHomework::queryLateSubmissions(int hw_id) {
    QList<HomeworkInfo> list;
    QString sql = QString("SELECT h.hw_id, h.course_id, h.tea_id, h.hw_title, h.hw_content, "
                          "h.deadline, h.status, h.stu_id, h.submit_time, h.is_late, "
                          "h.score, h.score_level, h.comment, h.correct_time, "
                          "u.real_name AS stu_name "
                          "FROM t_homework h LEFT JOIN t_user u ON h.stu_id = u.user_id "
                          "WHERE h.hw_id = %1 AND h.is_late = 1").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkInfo hw;
        hw.hw_id = query.value(0).toInt();
        hw.course_id = query.value(1).toInt();
        hw.tea_id = query.value(2).toInt();
        hw.hw_title = query.value(3).toString();
        hw.hw_content = query.value(4).toString();
        hw.deadline = query.value(5).toString();
        hw.status = query.value(6).toInt();
        hw.stu_id = query.value(7).toInt();
        hw.submit_time = query.value(8).toString();
        hw.is_late = query.value(9).toInt();
        hw.score = query.value(10).toInt();
        hw.score_level = query.value(11).toString();
        hw.comment = query.value(12).toString();
        hw.correct_time = query.value(13).toString();
        list.append(hw);
    }
    query.finish();
    return list;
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
    QString sql = QString("SELECT file_id, hw_id, file_name, file_path, file_size, "
                          "file_type, upload_time, uploader_id, uploader_type, is_correction "
                          "FROM t_homework_file WHERE hw_id = %1").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkFileInfo file;
        file.file_id = query.value(0).toInt();
        file.hw_id = query.value(1).toInt();
        file.file_name = query.value(2).toString();
        file.file_path = query.value(3).toString();
        file.file_size = query.value(4).toLongLong();
        file.file_type = query.value(5).toString();
        file.upload_time = query.value(6).toString();
        file.uploader_id = query.value(7).toInt();
        file.uploader_type = query.value(8).toInt();
        file.is_correction = query.value(9).toInt();
        list.append(file);
    }
    query.finish();
    return list;
}

QList<HomeworkFileInfo> DaoHomework::queryStudentSubmitFiles(int hw_id, int stu_id) {
    QList<HomeworkFileInfo> list;
    QString sql = QString("SELECT file_id, hw_id, file_name, file_path, file_size, "
                          "file_type, upload_time, uploader_id, uploader_type, is_correction "
                          "FROM t_homework_file WHERE hw_id = %1 AND uploader_id = %2 AND is_correction = 0")
                      .arg(hw_id).arg(stu_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkFileInfo file;
        file.file_id = query.value(0).toInt();
        file.hw_id = query.value(1).toInt();
        file.file_name = query.value(2).toString();
        file.file_path = query.value(3).toString();
        file.file_size = query.value(4).toLongLong();
        file.file_type = query.value(5).toString();
        file.upload_time = query.value(6).toString();
        file.uploader_id = query.value(7).toInt();
        file.uploader_type = query.value(8).toInt();
        file.is_correction = query.value(9).toInt();
        list.append(file);
    }
    query.finish();
    return list;
}

QList<HomeworkFileInfo> DaoHomework::queryCorrectionFiles(int hw_id, int stu_id) {
    QList<HomeworkFileInfo> list;
    QString sql = QString("SELECT file_id, hw_id, file_name, file_path, file_size, "
                          "file_type, upload_time, uploader_id, uploader_type, is_correction "
                          "FROM t_homework_file WHERE hw_id = %1 AND uploader_id = %2 AND is_correction = 1")
                      .arg(hw_id).arg(stu_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    while (query.next()) {
        HomeworkFileInfo file;
        file.file_id = query.value(0).toInt();
        file.hw_id = query.value(1).toInt();
        file.file_name = query.value(2).toString();
        file.file_path = query.value(3).toString();
        file.file_size = query.value(4).toLongLong();
        file.file_type = query.value(5).toString();
        file.upload_time = query.value(6).toString();
        file.uploader_id = query.value(7).toInt();
        file.uploader_type = query.value(8).toInt();
        file.is_correction = query.value(9).toInt();
        list.append(file);
    }
    query.finish();
    return list;
}

int DaoHomework::getSubmitCount(int hw_id) {
    QString sql = QString("SELECT COUNT(*) FROM t_homework WHERE hw_id = %1 AND stu_id IS NOT NULL").arg(hw_id);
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
    QString sql = QString("SELECT COUNT(*) FROM t_homework WHERE hw_id = %1 AND score > 0").arg(hw_id);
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
    QString sql = QString("SELECT COUNT(*) FROM t_user u "
                          "LEFT JOIN t_homework h ON u.user_id = h.stu_id AND h.hw_id = %1 "
                          "WHERE u.role = 0 AND h.hw_id IS NULL").arg(hw_id);
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    if (query.next()) {
        int result = query.value(0).toInt();
        query.finish();
        return result;
    }
    query.finish();
    return 0;
}
