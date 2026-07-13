#include "homework_correct_dialog.h"
#include "ui_homework_correct_dialog.h"
#include "homework_manager_service.h"
#include "dao_user.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QHeaderView>

HomeworkCorrectDialog::HomeworkCorrectDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkCorrectDialog),
    m_teaId(0),
    m_hwId(0),
    m_parentHwId(0),
    m_currentStatus(-1) {
    ui->setupUi(this);

    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->gradeLevelCombo->addItem("A");
    ui->gradeLevelCombo->addItem("B");
    ui->gradeLevelCombo->addItem("C");
    ui->gradeLevelCombo->addItem("D");

    connect(ui->homeworkTable, &QTableWidget::doubleClicked, this, &HomeworkCorrectDialog::onTableDoubleClicked);
}

HomeworkCorrectDialog::~HomeworkCorrectDialog() {
    delete ui;
}

void HomeworkCorrectDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
    m_hwId = 0;
    m_parentHwId = 0;
    loadTeacherHomeworkList();
}

void HomeworkCorrectDialog::setHomeworkId(int hwId) {
    m_hwId = hwId;
    m_parentHwId = hwId;
    loadStudentSubmissionList();
}

void HomeworkCorrectDialog::loadTeacherHomeworkList() {
    ui->homeworkTable->setRowCount(0);

    QStringList headers = {"作业ID", "课程", "标题", "截止时间", "待批改数", "已批改数"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);

    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getTeacherHomeworkList(m_teaId);

    for (const HomeworkInfo& hw : list) {
        int submitCount = service.getSubmitCount(hw.hw_id);
        int correctedCount = service.getCorrectedCount(hw.hw_id);

        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(QString::number(submitCount - correctedCount)));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(QString::number(correctedCount)));

        QTableWidgetItem *parentItem = new QTableWidgetItem(QString::number(hw.hw_id));
        parentItem->setData(Qt::UserRole, hw.hw_id);
        ui->homeworkTable->setItem(row, 0, parentItem);
    }

    setWindowTitle(QString("教师作业列表 - 双击查看学生提交"));
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkCorrectDialog::loadStudentSubmissionList() {
    ui->homeworkTable->setRowCount(0);

    QStringList headers = {"提交ID", "作业标题", "学生姓名", "提交时间", "是否迟交", "版本", "分数", "等级", "评语"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);

    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> list;

    if (m_currentStatus == 0) {
        list = service.getPendingCorrection(m_parentHwId);
    } else if (m_currentStatus == 1) {
        list = service.getCorrectedSubmits(m_parentHwId);
    } else if (m_currentStatus == 2) {
        list = service.getLateSubmissions(m_parentHwId);
    } else {
        list = service.getStudentSubmitStatus(m_parentHwId);
    }

    DaoUser daoUser;
    for (const HomeworkSubmitInfo& submit : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        UserInfo stu = daoUser.queryUserInfo(submit.stu_id);
        QString stuName = stu.real_name.isEmpty() ? QString::number(submit.stu_id) : stu.real_name;

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(submit.submit_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(submit.hw_title));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(stuName));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(submit.submit_time));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(submit.is_late == 1 ? "<span style='color:red'>迟交</span>" : "正常"));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(QString::number(submit.version)));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(submit.score > 0 ? QString::number(submit.score) : "未批改"));
        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(submit.level.isEmpty() ? "-" : submit.level));
        ui->homeworkTable->setItem(row, 8, new QTableWidgetItem(submit.teacher_comment.isEmpty() ? "-" : submit.teacher_comment));
    }

    HomeworkInfo parentHw = service.getHomeworkDetail(m_parentHwId);
    setWindowTitle(QString("作业「%1」的学生提交列表").arg(parentHw.hw_title));
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkCorrectDialog::onTableDoubleClicked(const QModelIndex& index) {
    if (m_parentHwId == 0) {
        int row = index.row();
        int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
        m_parentHwId = hwId;
        m_currentStatus = -1;
        loadStudentSubmissionList();
    }
}

void HomeworkCorrectDialog::loadHomeworkList() {
    if (m_parentHwId == 0) {
        loadTeacherHomeworkList();
    } else {
        loadStudentSubmissionList();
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

    int submitId = ui->homeworkTable->item(row, 0)->text().toInt();

    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getSubmitFiles(submitId);
    
    if (files.isEmpty()) {
        QMessageBox::warning(this, "提示", "该学生没有提交附件");
        return;
    }

    QString fileList;
    for (const HomeworkFileInfo& file : files) {
        fileList += QString("%1 (%2)\n").arg(file.file_name).arg(file.file_type);
    }
    
    QMessageBox::information(this, "附件列表", fileList);
}

void HomeworkCorrectDialog::on_submitBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要批改的作业");
        return;
    }

    int submitId = ui->homeworkTable->item(row, 0)->text().toInt();
    int score = ui->scoreSpin->value();
    QString scoreLevel = ui->gradeLevelCombo->currentText();
    QString comment = ui->commentEdit->toPlainText().trimmed();

    if (comment.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入评语");
        return;
    }

    HomeworkManagerService service;
    if (service.gradeHomework(submitId, score, comment, scoreLevel)) {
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
    QList<QTableWidgetItem*> selectedItems = ui->homeworkTable->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择要批量批改的作业");
        return;
    }

    QSet<int> selectedRows;
    for (QTableWidgetItem* item : selectedItems) {
        selectedRows.insert(item->row());
    }

    int score = ui->scoreSpin->value();
    QString scoreLevel = ui->gradeLevelCombo->currentText();
    QString comment = ui->commentEdit->toPlainText().trimmed();

    if (comment.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入评语");
        return;
    }

    if (QMessageBox::question(this, "确认批量批改", 
        QString("确定要对选中的%1条作业进行批量批改吗？").arg(selectedRows.size())) == QMessageBox::Yes) {
        
        HomeworkManagerService service;
        int successCount = 0;
        for (int row : selectedRows) {
            int submitId = ui->homeworkTable->item(row, 0)->text().toInt();
            if (service.gradeHomework(submitId, score, comment, scoreLevel)) {
                successCount++;
            }
        }
        
        QMessageBox::information(this, "成功", QString("批量批改完成，成功批改%1条").arg(successCount));
        loadHomeworkList();
        ui->scoreSpin->setValue(0);
        ui->gradeLevelCombo->setCurrentIndex(0);
        ui->commentEdit->clear();
    }
}

void HomeworkCorrectDialog::on_uploadCorrectionBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要上传批注的作业");
        return;
    }

    int submitId = ui->homeworkTable->item(row, 0)->text().toInt();

    QStringList filePaths = QFileDialog::getOpenFileNames(this, "选择批注文件", "",
        "所有文件 (*.*);;图片 (*.jpg *.jpeg *.png);;PDF文件 (*.pdf);;Word文档 (*.doc *.docx)");

    if (filePaths.isEmpty()) return;

    QStringList allowedExtensions = {"doc", "docx", "jpg", "jpeg", "png", "pdf", "zip", "rar"};
    for (const QString& filePath : filePaths) {
        QFileInfo fileInfo(filePath);
        QString ext = fileInfo.suffix().toLower();
        if (!allowedExtensions.contains(ext)) {
            QMessageBox::warning(this, "提示", QString("文件格式不支持：%1").arg(fileInfo.fileName()));
            return;
        }
        if (fileInfo.size() > 50 * 1024 * 1024) {
            QMessageBox::warning(this, "提示", QString("文件大小超过50MB限制：%1").arg(fileInfo.fileName()));
            return;
        }
    }

    HomeworkManagerService service;
    if (service.addCorrectionFiles(submitId, filePaths, m_teaId)) {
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