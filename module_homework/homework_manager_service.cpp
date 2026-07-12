#include "homework_manager_service.h"
#include "dao_user.h"
#include <QDateTime>
#include <QFileInfo>
#include <QDir>
#include <QStandardPaths>

QVariant HomeworkManagerService::createHomework(int course_id, int tea_id, const QString& title,
                                                const QString& content, const QString& deadline,
                                                bool allow_late, int grade_mode) {
    HomeworkInfo hw;
    hw.course_id = course_id;
    hw.tea_id = tea_id;
    hw.hw_title = title;
    hw.hw_content = content;
    hw.deadline = deadline;
    hw.allow_late = allow_late ? 1 : 0;
    hw.grade_mode = grade_mode;
    hw.status = 0;
    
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

bool HomeworkManagerService::updateHomework(int hw_id, const QString& title,
                                            const QString& content, const QString& deadline,
                                            bool allow_late) {
    DaoHomework dao;
    HomeworkInfo hw = dao.queryHomeworkById(hw_id);
    if (hw.hw_id == 0) return false;
    
    hw.hw_title = title;
    hw.hw_content = content;
    hw.deadline = deadline;
    hw.allow_late = allow_late ? 1 : 0;
    hw.status = 0;
    
    bool result = dao.updateHomework(hw);
    
    if (result) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "编辑作业", "作业", hw_id, QString("编辑作业：%1").arg(title));
    }
    
    return result;
}

bool HomeworkManagerService::publishHomework(int hw_id) {
    DaoHomework dao;
    bool result = dao.updateHomeworkStatus(hw_id, 1);
    
    if (result) {
        HomeworkInfo hw = dao.queryHomeworkById(hw_id);
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "发布作业", "作业", hw_id, QString("发布作业：%1").arg(hw.hw_title));
    }
    
    return result;
}

bool HomeworkManagerService::withdrawHomework(int hw_id) {
    DaoHomework dao;
    bool result = dao.updateHomeworkStatus(hw_id, 2);
    
    if (result) {
        HomeworkInfo hw = dao.queryHomeworkById(hw_id);
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "撤回作业", "作业", hw_id, QString("撤回作业：%1").arg(hw.hw_title));
    }
    
    return result;
}

bool HomeworkManagerService::archiveHomework(int hw_id) {
    DaoHomework dao;
    bool result = dao.updateHomeworkStatus(hw_id, 3);
    
    if (result) {
        HomeworkInfo hw = dao.queryHomeworkById(hw_id);
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "归档作业", "作业", hw_id, QString("归档作业：%1").arg(hw.hw_title));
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

bool HomeworkManagerService::addCorrectionFiles(int hw_id, int stu_id, const QStringList& filePaths, int teacher_id) {
    DaoHomework dao;
    bool success = true;
    
    for (const QString& filePath : filePaths) {
        QFileInfo fileInfo(filePath);
        if (!fileInfo.exists()) continue;
        
        HomeworkFileInfo file;
        file.hw_id = hw_id;
        file.file_name = fileInfo.fileName();
        file.file_path = filePath;
        file.file_size = fileInfo.size();
        file.file_type = getFileType(fileInfo.suffix());
        file.uploader_id = teacher_id;
        file.uploader_type = 1;
        file.is_correction = 1;
        
        if (!dao.addHomeworkFile(file)) {
            success = false;
            break;
        }
    }
    
    if (success) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(teacher_id);
        logOperation(teacher_id, user.real_name, static_cast<int>(user.role),
                     "上传批改附件", "作业", hw_id, QString("上传批改附件%1个").arg(filePaths.size()));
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

QList<HomeworkInfo> HomeworkManagerService::getPublishedHomework(int course_id) {
    DaoHomework dao;
    return dao.queryPublishedHomework(course_id);
}

QList<HomeworkInfo> HomeworkManagerService::getHomeworkByStatus(int tea_id, int status) {
    DaoHomework dao;
    return dao.queryHomeworkByStatus(tea_id, status);
}

HomeworkInfo HomeworkManagerService::getHomeworkDetail(int hw_id) {
    DaoHomework dao;
    return dao.queryHomeworkById(hw_id);
}

QList<HomeworkInfo> HomeworkManagerService::getStudentSubmitStatus(int hw_id) {
    DaoHomework dao;
    return dao.queryStudentSubmitStatus(hw_id);
}

QList<HomeworkInfo> HomeworkManagerService::getUnsubmittedStudents(int hw_id) {
    DaoHomework dao;
    return dao.queryUnsubmittedStudents(hw_id);
}

QList<HomeworkInfo> HomeworkManagerService::getSubmittedHomework(int hw_id) {
    DaoHomework dao;
    return dao.querySubmittedHomework(hw_id);
}

QList<HomeworkInfo> HomeworkManagerService::getCorrectedHomework(int hw_id) {
    DaoHomework dao;
    return dao.queryCorrectedHomework(hw_id);
}

QList<HomeworkInfo> HomeworkManagerService::getLateSubmissions(int hw_id) {
    DaoHomework dao;
    return dao.queryLateSubmissions(hw_id);
}

QList<HomeworkFileInfo> HomeworkManagerService::getHomeworkFiles(int hw_id) {
    DaoHomework dao;
    return dao.queryHomeworkFiles(hw_id);
}

QList<HomeworkFileInfo> HomeworkManagerService::getStudentSubmitFiles(int hw_id, int stu_id) {
    DaoHomework dao;
    return dao.queryStudentSubmitFiles(hw_id, stu_id);
}

QList<HomeworkFileInfo> HomeworkManagerService::getCorrectionFiles(int hw_id, int stu_id) {
    DaoHomework dao;
    return dao.queryCorrectionFiles(hw_id, stu_id);
}

bool HomeworkManagerService::gradeHomework(int hw_id, int score, const QString& comment, const QString& score_level) {
    DaoHomework dao;
    bool result = dao.gradeHomework(hw_id, score, comment, score_level);
    
    if (result) {
        HomeworkInfo hw = dao.queryHomeworkById(hw_id);
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        QString detail = QString("批改作业：%1，得分：%2，等级：%3").arg(hw.hw_title).arg(score).arg(score_level);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "批改作业", "作业", hw_id, detail);
    }
    
    return result;
}

bool HomeworkManagerService::batchGradeHomework(int hw_id) {
    DaoHomework dao;
    bool result = dao.autoArchiveHomework(hw_id);
    
    if (result) {
        HomeworkInfo hw = dao.queryHomeworkById(hw_id);
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.tea_id);
        logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                     "批量批改", "作业", hw_id, QString("批量标记已批改：%1").arg(hw.hw_title));
    }
    
    return result;
}

bool HomeworkManagerService::batchRemindUnsubmitted(int hw_id) {
    DaoHomework dao;
    QList<HomeworkInfo> unsubmitted = dao.queryUnsubmittedStudents(hw_id);
    
    HomeworkInfo hw = dao.queryHomeworkById(hw_id);
    DaoUser daoUser;
    UserInfo user = daoUser.queryUserInfo(hw.tea_id);
    logOperation(hw.tea_id, user.real_name, static_cast<int>(user.role),
                 "批量提醒", "作业", hw_id, QString("提醒%1名未提交学生").arg(unsubmitted.size()));
    
    return true;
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

bool HomeworkManagerService::exportUnsubmittedList(int hw_id, const QString& filePath) {
    DaoHomework dao;
    QList<HomeworkInfo> unsubmitted = dao.queryUnsubmittedStudents(hw_id);
    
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
               .arg(unsubmitted[i].stu_id)
               .arg(unsubmitted[i].hw_title);
    }
    
    file.close();
    return true;
}

bool HomeworkManagerService::downloadStudentFiles(int hw_id, int stu_id, const QString& destDir) {
    DaoHomework dao;
    QList<HomeworkFileInfo> files = dao.queryStudentSubmitFiles(hw_id, stu_id);
    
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
    DaoHomework dao;
    QList<HomeworkInfo> submitted = dao.querySubmittedHomework(hw_id);
    
    QDir dir(destDir);
    if (!dir.exists()) {
        if (!dir.mkpath(destDir)) {
            return false;
        }
    }
    
    for (const HomeworkInfo& hw : submitted) {
        DaoUser daoUser;
        UserInfo user = daoUser.queryUserInfo(hw.stu_id);
        QString stuDir = destDir + "/" + user.real_name;
        
        QDir stuDirObj(stuDir);
        if (!stuDirObj.exists()) {
            stuDirObj.mkpath(stuDir);
        }
        
        downloadStudentFiles(hw_id, hw.stu_id, stuDir);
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