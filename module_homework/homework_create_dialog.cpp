#include "homework_create_dialog.h"
#include "ui_homework_create_dialog.h"
#include "homework_manager_service.h"
#include "course_service.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDateTimeEdit>

HomeworkCreateDialog::HomeworkCreateDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkCreateDialog),
    m_teaId(0),
    m_courseId(0),
    m_hwId(0),
    m_isEditMode(false) {
    ui->setupUi(this);

    ui->gradeModeCombo->addItem("手动批改", 0);
    ui->gradeModeCombo->addItem("系统归档无需批改", 1);

    ui->deadlineDateTime->setDateTime(QDateTime::currentDateTime().addDays(7));
}

HomeworkCreateDialog::~HomeworkCreateDialog() {
    delete ui;
}

void HomeworkCreateDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
    loadCourseList();
}

void HomeworkCreateDialog::setCourseId(int courseId) {
    m_courseId = courseId;
    for (int i = 0; i < ui->courseCombo->count(); ++i) {
        if (ui->courseCombo->itemData(i).toInt() == courseId) {
            ui->courseCombo->setCurrentIndex(i);
            break;
        }
    }
}

void HomeworkCreateDialog::setCourseName(const QString& courseName) {
    ui->courseCombo->setCurrentText(courseName);
}

void HomeworkCreateDialog::setEditMode(int hwId) {
    m_hwId = hwId;
    m_isEditMode = true;
    setWindowTitle("编辑作业");
    ui->submitBtn->setText("保存修改");
    ui->publishBtn->hide();
    loadHomeworkData();
    m_existingFiles = m_selectedFiles;
}

void HomeworkCreateDialog::loadCourseList() {
    ui->courseCombo->clear();
    CourseService service;
    QList<CourseInfo> courses = service.getTeacherCourseList(m_teaId);
    for (const CourseInfo& course : courses) {
        ui->courseCombo->addItem(course.course_name, course.course_id);
    }
}

void HomeworkCreateDialog::loadHomeworkData() {
    HomeworkManagerService service;
    HomeworkInfo hw = service.getHomeworkDetail(m_hwId);
    
    if (hw.hw_id == 0) return;

    ui->titleEdit->setText(hw.hw_title);
    ui->contentEdit->setPlainText(hw.hw_content);
    ui->allowLateCheck->setChecked(hw.allow_late == 1);
    
    for (int i = 0; i < ui->gradeModeCombo->count(); ++i) {
        if (ui->gradeModeCombo->itemData(i).toInt() == hw.correct_type) {
            ui->gradeModeCombo->setCurrentIndex(i);
            break;
        }
    }

    if (!hw.deadline.isEmpty()) {
        QDateTime deadline = QDateTime::fromString(hw.deadline, "yyyy-MM-dd HH:mm:ss");
        ui->deadlineDateTime->setDateTime(deadline);
    }

    QList<HomeworkFileInfo> files = service.getHomeworkFiles(m_hwId);
    for (const HomeworkFileInfo& file : files) {
        if (file.is_correction == 0 && file.uploader_type == 1) {
            m_selectedFiles.append(file.file_path);
            ui->fileList->addItem(file.file_name);
        }
    }
}

void HomeworkCreateDialog::on_browseBtn_clicked() {
    QStringList filePaths = QFileDialog::getOpenFileNames(this, "选择附件文件", "",
        "所有文件 (*.*);;Word文档 (*.doc *.docx);;图片 (*.jpg *.jpeg *.png);;PDF文件 (*.pdf);;压缩包 (*.zip *.rar)");
    
    QStringList allowedExtensions = {"doc", "docx", "jpg", "jpeg", "png", "pdf", "zip", "rar"};
    
    for (const QString& filePath : filePaths) {
        QFileInfo fileInfo(filePath);
        QString ext = fileInfo.suffix().toLower();
        
        if (!allowedExtensions.contains(ext)) {
            QMessageBox::warning(this, "提示", QString("文件格式不支持：%1，仅支持Word/PNG/JPG/PDF/ZIP/RAR").arg(fileInfo.fileName()));
            continue;
        }
        
        if (fileInfo.size() > 50 * 1024 * 1024) {
            QMessageBox::warning(this, "提示", QString("文件大小超过50MB限制：%1").arg(fileInfo.fileName()));
            continue;
        }
        
        if (!m_selectedFiles.contains(filePath)) {
            m_selectedFiles.append(filePath);
            ui->fileList->addItem(fileInfo.fileName());
        }
    }
}

void HomeworkCreateDialog::on_removeFileBtn_clicked() {
    QListWidgetItem *item = ui->fileList->currentItem();
    if (!item) return;
    
    int row = ui->fileList->row(item);
    m_selectedFiles.removeAt(row);
    delete item;
}

void HomeworkCreateDialog::on_submitBtn_clicked() {
    int courseIndex = ui->courseCombo->currentIndex();
    if (courseIndex < 0) {
        QMessageBox::warning(this, "提示", "请选择课程");
        return;
    }

    QString title = ui->titleEdit->text().trimmed();
    QString content = ui->contentEdit->toPlainText().trimmed();
    QString deadline = ui->deadlineDateTime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    bool allowLate = ui->allowLateCheck->isChecked();
    int correctType = ui->gradeModeCombo->currentData().toInt();
    int courseId = ui->courseCombo->currentData().toInt();

    if (title.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入作业标题");
        return;
    }

    HomeworkManagerService service;
    bool success = false;

    if (m_isEditMode) {
        success = service.updateHomework(m_hwId, title, content, deadline, allowLate, correctType);
        if (success) {
            QStringList newFiles;
            for (const QString& filePath : m_selectedFiles) {
                if (!m_existingFiles.contains(filePath)) {
                    newFiles.append(filePath);
                }
            }
            if (!newFiles.isEmpty()) {
                service.addHomeworkFiles(m_hwId, newFiles, m_teaId);
            }
            QMessageBox::information(this, "成功", "作业修改成功");
        }
    } else {
        QVariant result = service.createHomework(courseId, m_teaId, title, content, deadline, allowLate, correctType, 0);
        if (result.isValid() && result.toInt() > 0) {
            success = true;
            int newHwId = result.toInt();
            if (!m_selectedFiles.isEmpty()) {
                service.addHomeworkFiles(newHwId, m_selectedFiles, m_teaId);
            }
            QMessageBox::information(this, "成功", "作业草稿保存成功");
        }
    }

    if (success) {
        accept();
    } else {
        QMessageBox::warning(this, "失败", "操作失败");
    }
}

void HomeworkCreateDialog::on_cancelBtn_clicked() {
    reject();
}

void HomeworkCreateDialog::on_publishBtn_clicked() {
    int courseIndex = ui->courseCombo->currentIndex();
    if (courseIndex < 0) {
        QMessageBox::warning(this, "提示", "请选择课程");
        return;
    }

    QString title = ui->titleEdit->text().trimmed();
    QString content = ui->contentEdit->toPlainText().trimmed();
    QString deadline = ui->deadlineDateTime->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    bool allowLate = ui->allowLateCheck->isChecked();
    int correctType = ui->gradeModeCombo->currentData().toInt();
    int courseId = ui->courseCombo->currentData().toInt();

    if (title.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入作业标题");
        return;
    }

    HomeworkManagerService service;
    QVariant result = service.createHomework(courseId, m_teaId, title, content, deadline, allowLate, correctType, 1);
    
    if (result.isValid() && result.toInt() > 0) {
        int newHwId = result.toInt();
        if (!m_selectedFiles.isEmpty()) {
            service.addHomeworkFiles(newHwId, m_selectedFiles, m_teaId);
        }
        QMessageBox::information(this, "成功", "作业发布成功");
        accept();
    } else {
        QMessageBox::warning(this, "失败", "操作失败");
    }
}