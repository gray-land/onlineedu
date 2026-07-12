#include "homework_correct_dialog.h"
#include "ui_homework_correct_dialog.h"
#include "homework_manager_service.h"
#include "dao_user.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>

HomeworkCorrectDialog::HomeworkCorrectDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkCorrectDialog),
    m_teaId(0),
    m_hwId(0),
    m_currentStatus(-1) {
    ui->setupUi(this);

    QStringList headers = {"作业ID", "课程ID", "标题", "学生ID", "学生姓名", "提交时间", "是否迟交", "分数", "等级", "评语"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);
    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);

    ui->gradeLevelCombo->addItem("A");
    ui->gradeLevelCombo->addItem("B");
    ui->gradeLevelCombo->addItem("C");
    ui->gradeLevelCombo->addItem("D");
}

HomeworkCorrectDialog::~HomeworkCorrectDialog() {
    delete ui;
}

void HomeworkCorrectDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
    loadHomeworkList();
}

void HomeworkCorrectDialog::setHomeworkId(int hwId) {
    m_hwId = hwId;
    loadHomeworkList();
}

void HomeworkCorrectDialog::loadHomeworkList() {
    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list;

    if (m_hwId > 0) {
        if (m_currentStatus == 0) {
            list = service.getSubmittedHomework(m_hwId);
        } else if (m_currentStatus == 1) {
            list = service.getCorrectedHomework(m_hwId);
        } else if (m_currentStatus == 2) {
            list = service.getLateSubmissions(m_hwId);
        } else {
            list = service.getStudentSubmitStatus(m_hwId);
        }
    } else {
        if (m_currentStatus >= 0) {
            list = service.getHomeworkByStatus(m_teaId, m_currentStatus);
        } else {
            list = service.getTeacherHomeworkList(m_teaId);
        }
    }

    DaoUser daoUser;
    for (const HomeworkInfo& hw : list) {
        if (hw.stu_id == 0) continue;

        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        UserInfo stu = daoUser.queryUserInfo(hw.stu_id);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(QString::number(hw.course_id)));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(QString::number(hw.stu_id)));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(stu.real_name));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(hw.submit_time));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(hw.is_late == 1 ? "是" : "否"));
        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(hw.score > 0 ? QString::number(hw.score) : "未批改"));
        ui->homeworkTable->setItem(row, 8, new QTableWidgetItem(hw.score_level.isEmpty() ? "-" : hw.score_level));
        ui->homeworkTable->setItem(row, 9, new QTableWidgetItem(hw.comment.isEmpty() ? "-" : hw.comment));
    }
}

void HomeworkCorrectDialog::loadHomeworkListByStatus(int status) {
    m_currentStatus = status;
    loadHomeworkList();
}

QString HomeworkCorrectDialog::getGradeModeText(int mode) {
    return mode == 0 ? "手动批改" : "系统归档";
}

void HomeworkCorrectDialog::on_openFileBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要打开的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    int stuId = ui->homeworkTable->item(row, 3)->text().toInt();

    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getStudentSubmitFiles(hwId, stuId);
    
    if (files.isEmpty()) {
        QMessageBox::warning(this, "提示", "该学生没有提交附件");
        return;
    }

    QString fileList;
    for (const HomeworkFileInfo& file : files) {
        fileList += file.file_name + "\n";
    }
    
    QMessageBox::information(this, "附件列表", fileList);
}

void HomeworkCorrectDialog::on_submitBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要批改的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    int score = ui->scoreSpin->value();
    QString scoreLevel = ui->gradeLevelCombo->currentText();
    QString comment = ui->commentEdit->toPlainText().trimmed();

    if (comment.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入评语");
        return;
    }

    HomeworkManagerService service;
    if (service.gradeHomework(hwId, score, comment, scoreLevel)) {
        QMessageBox::information(this, "成功", "评分提交成功");
        loadHomeworkList();
        ui->scoreSpin->setValue(0);
        ui->gradeLevelCombo->setCurrentIndex(0);
        ui->commentEdit->clear();
    } else {
        QMessageBox::warning(this, "失败", "评分提交失败");
    }
}

void HomeworkCorrectDialog::on_closeBtn_clicked() {
    accept();
}

void HomeworkCorrectDialog::on_batchCorrectBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();

    if (QMessageBox::question(this, "确认批量批改", "确定要批量标记所有未批改作业为已批改吗？") == QMessageBox::Yes) {
        HomeworkManagerService service;
        if (service.batchGradeHomework(hwId)) {
            QMessageBox::information(this, "成功", "批量批改完成");
            loadHomeworkList();
        } else {
            QMessageBox::warning(this, "失败", "批量批改失败");
        }
    }
}

void HomeworkCorrectDialog::on_uploadCorrectionBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要上传批注的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    int stuId = ui->homeworkTable->item(row, 3)->text().toInt();

    QStringList filePaths = QFileDialog::getOpenFileNames(this, "选择批注文件", "",
        "所有文件 (*.*);;图片 (*.jpg *.jpeg *.png);;PDF文件 (*.pdf);;Word文档 (*.doc *.docx)");

    if (filePaths.isEmpty()) return;

    HomeworkManagerService service;
    if (service.addCorrectionFiles(hwId, stuId, filePaths, m_teaId)) {
        QMessageBox::information(this, "成功", "批注文件上传成功");
    } else {
        QMessageBox::warning(this, "失败", "批注文件上传失败");
    }
}

void HomeworkCorrectDialog::on_allBtn_clicked() {
    m_currentStatus = -1;
    loadHomeworkList();
}

void HomeworkCorrectDialog::on_pendingBtn_clicked() {
    loadHomeworkListByStatus(0);
}

void HomeworkCorrectDialog::on_correctedBtn_clicked() {
    loadHomeworkListByStatus(1);
}

void HomeworkCorrectDialog::on_lateBtn_clicked() {
    loadHomeworkListByStatus(2);
}