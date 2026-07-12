#include "homework_submit_dialog.h"
#include "ui_homework_submit_dialog.h"
#include "course_service.h"
#include "dao_course.h"
#include "dao_homework.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QSqlQuery>

HomeworkSubmitDialog::HomeworkSubmitDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkSubmitDialog),
    m_stuId(0) {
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

void HomeworkSubmitDialog::on_browseBtn_clicked() {
    QString filePath = QFileDialog::getOpenFileName(this, "选择作业文件", "",
        "所有文件 (*.*);;文档 (*.doc *.docx *.pdf *.txt);;图片 (*.jpg *.png)");
    if (!filePath.isEmpty()) {
        ui->filePathEdit->setText(filePath);
    }
}

void HomeworkSubmitDialog::on_submitBtn_clicked() {
    int courseIndex = ui->courseCombo->currentIndex();
    if (courseIndex < 0) {
        QMessageBox::warning(this, "提示", "请选择课程");
        return;
    }

    int courseId = ui->courseCombo->currentData().toInt();
    QString title = ui->titleEdit->text().trimmed();
    QString content = ui->contentEdit->toPlainText().trimmed();
    QString filePath = ui->filePathEdit->text().trimmed();

    if (title.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入作业标题");
        return;
    }

    DaoCourse daoCourse;
    CourseInfo course = daoCourse.queryCourseById(courseId);
    if (course.course_id == 0) {
        QMessageBox::warning(this, "提示", "课程不存在");
        return;
    }

    HomeworkInfo homework;
    homework.course_id = courseId;
    homework.tea_id = course.teacher_id;
    homework.hw_title = title;
    homework.hw_content = content;
    homework.stu_id = m_stuId;
    homework.status = 1;

    DaoHomework daoHomework;
    bool success = daoHomework.submitHomework(homework);
    
    if (success && !filePath.isEmpty()) {
        QSqlQuery query(QSqlDatabase::database());
        query.exec("SELECT LAST_INSERT_ID()");
        if (query.next()) {
            int newHwId = query.value(0).toInt();
            
            QFileInfo fileInfo(filePath);
            HomeworkFileInfo file;
            file.hw_id = newHwId;
            file.file_name = fileInfo.fileName();
            file.file_path = filePath;
            file.file_size = fileInfo.size();
            file.file_type = "其他文件";
            file.uploader_id = m_stuId;
            file.uploader_type = 0;
            file.is_correction = 0;
            
            daoHomework.addHomeworkFile(file);
        }
    }

    if (success) {
        QMessageBox::information(this, "成功", "作业提交成功");
        accept();
    } else {
        QMessageBox::warning(this, "失败", "作业提交失败");
    }
}

void HomeworkSubmitDialog::on_cancelBtn_clicked() {
    reject();
}