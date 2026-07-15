#include "homework_manager_service.h"
#include "dao_user.h"
#include "dao_course_class.h"
#include "db_manager.h"
#include <QDateTime>
#include <QFileInfo>
#include <QDir>
#include <QStandardPaths>
#include <QSqlQuery>

QVariant HomeworkManagerService::createHomework(int course_id, int tea_id, const QString& title,
                                                const QString& content, const QString& deadline,
                                                bool allow_late, int correct_type, int status) {
    HomeworkInfo hw;
    hw.course_id = course_id;
    hw.tea_id = tea_id;
    hw.hw_title = title;
    hw.hw_content = content;
    hw.deadline = deadline;
    hw.allow_late = allow_late ? 1 : 0;
    hw.correct_type = correct_type;
    hw.is_cancel = 0;
    hw.status = status;
    
    DaoHomework dao;
    QVariant result = dao.createHomework(hw);
    
    if (result.isValid() && result.toInt() > 0) {
        int newHwId = result.toInt();
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(tea_id);
        logOperation(tea_id, user.real_name, static_cast<int>(user.role),
                     "创建作业", "作业", newHwId, QString("创建作业：%1").arg(title));
    }
    
    return result;
}

bool HomeworkManagerService::publishHomework(int hw_id) {
    DaoHomework dao;
    HomeworkInfo hw = dao.queryHomeworkById(hw_id);
    if (hw.hw_id == 0) return false;
    
    hw.status = 1;
    
    bool result = dao.updateHomework(hw);
    
    if (result) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "发布作业", "作业", hw_id, QString("发布作业：%1").arg(hw.hw_title));
    }
    
    return result;
}

bool HomeworkManagerService::updateHomework(int hw_id, const QString& title,
                                            const QString& content, const QString& deadline,
                                            bool allow_late, int correct_type) {
    DaoHomework dao;
    HomeworkInfo hw = dao.queryHomeworkById(hw_id);
    if (hw.hw_id == 0) return false;
    
    hw.hw_title = title;
    hw.hw_content = content;
    hw.deadline = deadline;
    hw.allow_late = allow_late ? 1 : 0;
    hw.correct_type = correct_type;
    
    bool result = dao.updateHomework(hw);
    
    if (result) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "编辑作业", "作业", hw_id, QString("编辑作业：%1").arg(title));
    }
    
    return result;
}

bool HomeworkManagerService::withdrawHomework(int hw_id) {
    DaoHomework dao;
    bool result = dao.withdrawHomework(hw_id);
    
    if (result) {
        HomeworkInfo hw = dao.queryHomeworkById(hw_id);
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "撤回作业", "作业", hw_id, QString("撤回作业：%1").arg(hw.hw_title));
    }
    
    return result;
}

bool HomeworkManagerService::addHomeworkFiles(int hw_id, const QStringList& filePaths, int uploader_id) {
    DaoHomework dao;
    bool success = true;
    
    for (const QString& filePath : filePaths) {
        QFileInfo fileInfo(filePath);
        if (!fileInfo.exists()) continue;
        
        HomeworkFileInfo file;
        file.hw_id = hw_id;
        file.submit_id = 0;
        file.file_name = fileInfo.fileName();
        file.file_path = filePath;
        file.file_size = fileInfo.size();
        file.file_type = getFileType(fileInfo.suffix());
        file.uploader_id = uploader_id;
        file.uploader_type = 1;
        file.is_correction = 0;
        
        if (!dao.addHomeworkFile(file)) {
            success = false;
            break;
        }
    }
    
    if (success) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(uploader_id);
        logOperation(uploader_id, user.real_name, static_cast<int>(user.role),
                     "上传附件", "作业", hw_id, QString("上传%1个附件").arg(filePaths.size()));
    }
    
    return success;
}

bool HomeworkManagerService::addCorrectionFiles(int submit_id, const QStringList& filePaths, int teacher_id) {
    DaoHomeworkSubmit dao;
    bool success = true;
    
    DaoHomeworkSubmit daoSubmit;
    HomeworkSubmitInfo submit = daoSubmit.querySubmitById(submit_id);
    
    for (const QString& filePath : filePaths) {
        QFileInfo fileInfo(filePath);
        if (!fileInfo.exists()) continue;
        
        HomeworkFileInfo file;
        file.hw_id = submit.homework_id;
        file.submit_id = submit_id;
        file.file_name = fileInfo.fileName();
        file.file_path = filePath;
        file.file_size = fileInfo.size();
        file.file_type = getFileType(fileInfo.suffix());
        file.uploader_id = teacher_id;
        file.uploader_type = 1;
        file.is_correction = 1;
        
        if (!dao.addSubmitFile(file)) {
            success = false;
            break;
        }
    }
    
    if (success) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(teacher_id);
        logOperation(teacher_id, user.real_name, static_cast<int>(user.role),
                     "上传批改附件", "作业提交", submit_id, QString("上传批改附件%1个").arg(filePaths.size()));
    }
    
    return success;
}

bool HomeworkManagerService::deleteHomeworkFile(int file_id) {
    DaoHomework dao;
    return dao.deleteHomeworkFile(file_id);
}

QList<HomeworkInfo> HomeworkManagerService::getTeacherHomeworkList(int tea_id) {
    DaoHomework dao;
    return dao.queryHomeworkByTeacher(tea_id);
}

QList<HomeworkInfo> HomeworkManagerService::getActiveHomeworkByTeacher(int tea_id) {
    DaoHomework dao;
    return dao.queryActiveHomeworkByTeacher(tea_id);
}

QList<HomeworkInfo> HomeworkManagerService::getStudentAvailableHomework(int stu_id) {
    DaoHomework dao;
    return dao.queryStudentAvailableHomework(stu_id);
}

HomeworkInfo HomeworkManagerService::getHomeworkDetail(int hw_id) {
    DaoHomework dao;
    return dao.queryHomeworkById(hw_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getStudentSubmitStatus(int hw_id) {
    DaoHomeworkSubmit dao;
    return dao.querySubmitsByHomework(hw_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getPendingCorrection(int hw_id) {
    DaoHomeworkSubmit dao;
    return dao.queryPendingCorrection(hw_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getCorrectedSubmits(int hw_id) {
    DaoHomeworkSubmit dao;
    return dao.queryCorrectedSubmits(hw_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getLateSubmissions(int hw_id) {
    DaoHomeworkSubmit dao;
    return dao.queryLateSubmissions(hw_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getTeacherPendingCorrection(int tea_id) {
    DaoHomeworkSubmit dao;
    return dao.queryTeacherPendingCorrection(tea_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getStudentSubmittedUncorrected(int stu_id) {
    DaoHomeworkSubmit dao;
    return dao.queryStudentSubmittedUncorrected(stu_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getStudentCorrected(int stu_id) {
    DaoHomeworkSubmit dao;
    return dao.queryStudentCorrected(stu_id);
}

QList<HomeworkSubmitInfo> HomeworkManagerService::getSubmissionsByHomeworkAndStudent(int homework_id, int stu_id) {
    DaoHomeworkSubmit dao;
    return dao.querySubmitsByHomeworkAndStudent(homework_id, stu_id);
}

QList<HomeworkFileInfo> HomeworkManagerService::getHomeworkFiles(int hw_id) {
    DaoHomework dao;
    return dao.queryHomeworkFiles(hw_id);
}

QList<HomeworkFileInfo> HomeworkManagerService::getSubmitFiles(int submit_id) {
    DaoHomeworkSubmit dao;
    return dao.querySubmitFiles(submit_id);
}

QList<HomeworkFileInfo> HomeworkManagerService::getCorrectionFiles(int submit_id) {
    DaoHomeworkSubmit dao;
    return dao.queryCorrectionFiles(submit_id);
}

QVariant HomeworkManagerService::submitHomework(int homework_id, int stu_id, const QString& content, int version, bool is_late) {
    DaoHomework daoHw;
    HomeworkInfo hw = daoHw.queryHomeworkById(homework_id);
    if (hw.hw_id == 0) {
        return QVariant();
    }

    DaoCourseClass daoClass;
    QList<int> enrolledIds = daoClass.queryEnrolledCourseIds(stu_id);
    if (!enrolledIds.contains(hw.course_id)) {
        qWarning() << "[HomeworkService] Student" << stu_id << "is not enrolled in course" << hw.course_id << "- submission rejected";
        return QVariant();
    }

    HomeworkSubmitInfo submit;
    submit.homework_id = homework_id;
    submit.stu_id = stu_id;
    submit.content = content;
    submit.version = version;
    submit.is_late = is_late ? 1 : 0;
    
    DaoHomeworkSubmit dao;
    QVariant result = dao.submitHomework(submit);
    
    if (result.isValid() && result.toInt() > 0) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(stu_id);
        logOperation(stu_id, user.real_name, static_cast<int>(user.role),
                     "提交作业", "作业提交", result.toInt(), QString("提交作业版本%1").arg(version));
    }
    
    return result;
}

bool HomeworkManagerService::gradeHomework(int submit_id, int score, const QString& comment, const QString& level) {
    DaoHomeworkSubmit dao;
    bool result = dao.gradeHomework(submit_id, score, comment, level);
    
    if (result) {
        HomeworkSubmitInfo submit = dao.querySubmitById(submit_id);
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(submit.stu_id);
        QString detail = QString("批改作业：%1，得分：%2，等级：%3").arg(submit.hw_title).arg(score).arg(level);
        logOperation(submit.stu_id, user.real_name, static_cast<int>(user.role),
                     "批改作业", "作业提交", submit_id, detail);
    }
    
    return result;
}

int HomeworkManagerService::getSubmitCount(int hw_id) {
    DaoHomework dao;
    return dao.getSubmitCount(hw_id);
}

int HomeworkManagerService::getCorrectedCount(int hw_id) {
    DaoHomework dao;
    return dao.getCorrectedCount(hw_id);
}

int HomeworkManagerService::getUnsubmittedCount(int hw_id) {
    DaoHomework dao;
    return dao.getUnsubmittedCount(hw_id);
}

int HomeworkManagerService::getMaxVersion(int homework_id, int stu_id) {
    DaoHomeworkSubmit dao;
    return dao.getMaxVersion(homework_id, stu_id);
}

bool HomeworkManagerService::exportUnsubmittedList(int hw_id, const QString& filePath) {
    QString sql = QString("SELECT DISTINCT ce.stu_id, u.real_name FROM course_enrollment ce "
                          "JOIN course_class cc ON ce.class_id = cc.class_id "
                          "JOIN t_homework h ON cc.course_id = h.course_id "
                          "LEFT JOIN t_homework_submit s ON ce.stu_id = s.stu_id AND s.homework_id = h.hw_id "
                          "LEFT JOIN t_user u ON ce.stu_id = u.user_id "
                          "WHERE h.hw_id = %1 AND s.submit_id IS NULL").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    QList<QPair<int, QString>> unsubmitted;
    while (query.next()) {
        int stu_id = query.value(0).toInt();
        QString real_name = query.value(1).toString();
        unsubmitted.append(qMakePair(stu_id, real_name));
    }
    query.finish();
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream out(&file);
    out << "未提交学生名单\n";
    out << "===============\n";
    out << QString("作业ID: %1\n").arg(hw_id);
    out << QString("导出时间: %1\n\n").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    
    for (int i = 0; i < unsubmitted.size(); ++i) {
        out << QString("%1. 学生ID: %2, 姓名: %3\n")
               .arg(i + 1)
               .arg(unsubmitted[i].first)
               .arg(unsubmitted[i].second);
    }
    
    file.close();
    return true;
}

bool HomeworkManagerService::batchRemindUnsubmitted(int hw_id) {
    QString sql = QString("SELECT DISTINCT ce.stu_id, u.real_name FROM course_enrollment ce "
                          "JOIN course_class cc ON ce.class_id = cc.class_id "
                          "JOIN t_homework h ON cc.course_id = h.course_id "
                          "LEFT JOIN t_homework_submit s ON ce.stu_id = s.stu_id AND s.homework_id = h.hw_id "
                          "LEFT JOIN t_user u ON ce.stu_id = u.user_id "
                          "WHERE h.hw_id = %1 AND s.submit_id IS NULL").arg(hw_id);
    
    QSqlQuery query = DbManager::execSQLWithResult(sql);
    QList<QPair<int, QString>> unsubmitted;
    while (query.next()) {
        int stu_id = query.value(0).toInt();
        QString real_name = query.value(1).toString();
        unsubmitted.append(qMakePair(stu_id, real_name));
    }
    query.finish();
    
    DaoHomework dao;
    HomeworkInfo hw = dao.queryHomeworkById(hw_id);
    DaoUser daoUser;
    UserInfo user = daoUser.queryUserInfo(hw.tea_id);
    logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                 "批量提醒", "作业", hw_id, QString("提醒%1名未提交学生").arg(unsubmitted.size()));
    
    return true;
}

bool HomeworkManagerService::downloadStudentFiles(int submit_id, const QString& destDir) {
    DaoHomeworkSubmit dao;
    QList<HomeworkFileInfo> files = dao.querySubmitFiles(submit_id);
    
    QDir dir(destDir);
    if (!dir.exists()) {
        if (!dir.mkpath(destDir)) {
            return false;
        }
    }
    
    for (const HomeworkFileInfo& file : files) {
        QFile sourceFile(file.file_path);
        QString destPath = destDir + "/" + file.file_name;
        if (!sourceFile.copy(destPath)) {
            return false;
        }
    }
    
    return true;
}

bool HomeworkManagerService::downloadAllStudentFiles(int hw_id, const QString& destDir) {
    DaoHomeworkSubmit dao;
    QList<HomeworkSubmitInfo> submitted = dao.querySubmitsByHomework(hw_id);
    
    QDir dir(destDir);
    if (!dir.exists()) {
        if (!dir.mkpath(destDir)) {
            return false;
        }
    }
    
    for (const HomeworkSubmitInfo& submit : submitted) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(submit.stu_id);
        QString stuDir = destDir + "/" + user.real_name;
        
        QDir stuDirObj(stuDir);
        if (!stuDirObj.exists()) {
            stuDirObj.mkpath(stuDir);
        }
        
        downloadStudentFiles(submit.submit_id, stuDir);
    }
    
    return true;
}

void HomeworkManagerService::logOperation(int user_id, const QString& user_name, int user_role,
                                          const QString& operation_type, const QString& target,
                                          int target_id, const QString& detail) {
    OperationLog log;
    log.user_id = user_id;
    log.user_name = user_name;
    log.user_role = user_role;
    log.operation_type = operation_type;
    log.operation_target = target;
    log.target_id = target_id;
    log.operation_detail = detail;
    
    DaoOperationLog dao;
    dao.insertLog(log);
}

QString HomeworkManagerService::getFileExtension(const QString& fileName) {
    int dotIndex = fileName.lastIndexOf('.');
    if (dotIndex >= 0 && dotIndex < fileName.size() - 1) {
        return fileName.mid(dotIndex + 1).toLower();
    }
    return "";
}

QString HomeworkManagerService::getFileType(const QString& extension) {
    QString ext = extension.toLower();
    
    if (ext == "doc" || ext == "docx") return "Word文档";
    if (ext == "pdf") return "PDF文档";
    if (ext == "jpg" || ext == "jpeg" || ext == "png") return "图片";
    if (ext == "zip" || ext == "rar") return "压缩包";
    if (ext == "txt") return "文本文件";
    if (ext == "ppt" || ext == "pptx") return "演示文稿";
    if (ext == "xls" || ext == "xlsx") return "电子表格";
    
    return "其他文件";
}