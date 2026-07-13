#include "homework_submit_dialog.h"
#include "ui_homework_submit_dialog.h"
#include "course_service.h"
#include "dao_course.h"
#include "dao_homework.h"
#include "homework_manager_service.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QSqlQuery>

HomeworkSubmitDialog::HomeworkSubmitDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkSubmitDialog),
    m_stuId(0),
    m_hwId(0) {
    ui->setupUi(this);

    CourseService service;
    QList<CourseInfo> courses = service.getStuCourseList();
    for (const CourseInfo& course : courses) {
        ui->courseCombo->addItem(course.course_name, course.course_id);
    }
}

HomeworkSubmitDialog::~HomeworkSubmitDialog() {
    delete ui;
}

void HomeworkSubmitDialog::setStudentId(int stuId) {
    m_stuId = stuId;
}

void HomeworkSubmitDialog::setHomeworkId(int hwId) {
    m_hwId = hwId;
    
    if (m_hwId > 0) {
        DaoHomework daoHomework;
        HomeworkInfo parentHw = daoHomework.queryHomeworkById(m_hwId);
        if (parentHw.hw_id > 0) {
            ui->courseCombo->setEnabled(false);
            ui->titleEdit->setText(parentHw.hw_title);
            ui->titleEdit->setEnabled(false);
            
            for (int i = 0; i < ui->courseCombo->count(); ++i) {
                if (ui->courseCombo->itemData(i).toInt() == parentHw.course_id) {
                    ui->courseCombo->setCurrentIndex(i);
                    break;
                }
            }
        }
    }
}

void HomeworkSubmitDialog::on_browseBtn_clicked() {
    QString filePath = QFileDialog::getOpenFileName(this, "选择作业文件", "",
        "所有文件 (*.*);;文档 (*.doc *.docx *.pdf *.txt);;图片 (*.jpg *.png)");
    if (!filePath.isEmpty()) {
        ui->filePathEdit->setText(filePath);
    }
}

void HomeworkSubmitDialog::on_submitBtn_clicked() {
    QString content = ui->contentEdit->toPlainText().trimmed();
    QString filePath = ui->filePathEdit->text().trimmed();

    if (content.isEmpty() && filePath.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入作业内容或上传文件");
        return;
    }

    if (m_hwId <= 0) {
        QMessageBox::warning(this, "提示", "作业任务不存在");
        return;
    }

    HomeworkManagerService service;
    HomeworkInfo parentHw = service.getHomeworkDetail(m_hwId);
    if (parentHw.hw_id == 0) {
        QMessageBox::warning(this, "提示", "作业任务不存在");
        return;
    }

    QDateTime deadline = QDateTime::fromString(parentHw.deadline, "yyyy-MM-dd hh:mm:ss");
    if (!deadline.isValid()) {
        deadline = QDateTime::fromString(parentHw.deadline, "yyyy-MM-dd HH:mm:ss");
    }

    bool isLate = false;
    bool canSubmit = true;

    if (deadline.isValid() && QDateTime::currentDateTime() > deadline) {
        if (parentHw.allow_late == 0) {
            QMessageBox::warning(this, "提示", "作业已超过截止时间，无法提交");
            return;
        } else {
            isLate = true;
        }
    }

    int maxVersion = service.getMaxVersion(m_hwId, m_stuId);
    int newVersion = maxVersion + 1;

    QVariant submitResult = service.submitHomework(m_hwId, m_stuId, content, newVersion, isLate);
    bool success = submitResult.isValid() && submitResult.toInt() > 0;
    int submitId = submitResult.toInt();
    
    if (success && !filePath.isEmpty()) {
        QFileInfo fileInfo(filePath);
        HomeworkFileInfo file;
        file.hw_id = m_hwId;
        file.submit_id = submitId;
        file.file_name = fileInfo.fileName();
        file.file_path = filePath;
        file.file_size = fileInfo.size();
        file.file_type = "其他文件";
        file.uploader_id = m_stuId;
        file.uploader_type = 0;
        file.is_correction = 0;
        
        DaoHomeworkSubmit daoSubmit;
        daoSubmit.addSubmitFile(file);
    }

    if (success) {
        QString msg = isLate ? "作业迟交成功" : "作业提交成功";
        QMessageBox::information(this, "成功", msg);
        accept();
    } else {
        QMessageBox::warning(this, "失败", "作业提交失败");
    }
}

void HomeworkSubmitDialog::on_cancelBtn_clicked() {
    reject();
}