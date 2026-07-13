#include "homework_manage_dialog.h"
#include "ui_homework_manage_dialog.h"
#include "homework_manager_service.h"
#include "homework_create_dialog.h"
#include "homework_detail_dialog.h"
#include "homework_correct_dialog.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QHeaderView>

HomeworkManageDialog::HomeworkManageDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkManageDialog),
    m_teaId(0),
    m_currentStatus(-1) {
    ui->setupUi(this);

    QStringList headers = {"作业ID", "课程名称", "标题", "截止时间", "允许迟交", "批改模式", "状态", "提交数", "批改数", "未提交数"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);
    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

HomeworkManageDialog::~HomeworkManageDialog() {
    delete ui;
}

void HomeworkManageDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
    loadHomeworkList();
}

void HomeworkManageDialog::loadHomeworkList() {
    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getTeacherHomeworkList(m_teaId);

    for (const HomeworkInfo& hw : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(hw.allow_late == 1 ? "是" : "否"));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(hw.correct_type == 0 ? "手动批改" : "系统归档"));
        
        QString statusText = hw.is_cancel == 1 ? "<span style='color:red'>已撤回</span>" : "正常";
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(statusText));

        int submitCount = service.getSubmitCount(hw.hw_id);
        int correctedCount = service.getCorrectedCount(hw.hw_id);
        int unsubmittedCount = service.getUnsubmittedCount(hw.hw_id);

        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(QString::number(submitCount)));
        ui->homeworkTable->setItem(row, 8, new QTableWidgetItem(QString::number(correctedCount)));
        ui->homeworkTable->setItem(row, 9, new QTableWidgetItem(QString::number(unsubmittedCount)));
    }

    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkManageDialog::on_createBtn_clicked() {
    HomeworkCreateDialog dialog(this);
    dialog.setTeacherId(m_teaId);
    if (dialog.exec() == QDialog::Accepted) {
        loadHomeworkList();
    }
}

void HomeworkManageDialog::on_publishBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要发布的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    QString title = ui->homeworkTable->item(row, 2)->text();
    QString statusText = ui->homeworkTable->item(row, 6)->text();
    
    if (statusText.contains("已撤回")) {
        QMessageBox::warning(this, "提示", "已撤回的作业无法发布");
        return;
    }

    QMessageBox::information(this, "成功", QString("作业「%1」已发布").arg(title));
    loadHomeworkList();
}

void HomeworkManageDialog::on_editBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    QString statusText = ui->homeworkTable->item(row, 6)->text();
    
    if (statusText.contains("已撤回")) {
        QMessageBox::warning(this, "提示", "已撤回的作业无法编辑");
        return;
    }

    HomeworkCreateDialog dialog(this);
    dialog.setTeacherId(m_teaId);
    dialog.setEditMode(hwId);
    if (dialog.exec() == QDialog::Accepted) {
        loadHomeworkList();
    }
}

void HomeworkManageDialog::on_addFileBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要追加附件的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    QString statusText = ui->homeworkTable->item(row, 6)->text();
    
    if (statusText.contains("已撤回")) {
        QMessageBox::warning(this, "提示", "已撤回的作业无法追加附件");
        return;
    }

    QStringList filePaths = QFileDialog::getOpenFileNames(this, "选择附件文件", "",
        "所有文件 (*.*);;Word文档 (*.doc *.docx);;图片 (*.jpg *.jpeg *.png);;PDF文件 (*.pdf);;压缩包 (*.zip *.rar)");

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
    if (service.addHomeworkFiles(hwId, filePaths, m_teaId)) {
        QMessageBox::information(this, "成功", "附件添加成功");
        loadHomeworkList();
    } else {
        QMessageBox::warning(this, "失败", "附件添加失败");
    }
}

void HomeworkManageDialog::on_withdrawBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要撤回的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    QString title = ui->homeworkTable->item(row, 2)->text();
    QString statusText = ui->homeworkTable->item(row, 6)->text();
    
    if (statusText.contains("已撤回")) {
        QMessageBox::warning(this, "提示", "该作业已经撤回");
        return;
    }

    if (QMessageBox::question(this, "确认撤回", QString("确定要撤回作业「%1」吗？撤回后学生端将无法提交").arg(title)) == QMessageBox::Yes) {
        HomeworkManagerService service;
        if (service.withdrawHomework(hwId)) {
            QMessageBox::information(this, "成功", "作业已撤回");
            loadHomeworkList();
        } else {
            QMessageBox::warning(this, "失败", "撤回失败");
        }
    }
}

void HomeworkManageDialog::on_viewDetailBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要查看的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    
    HomeworkDetailDialog dialog(this);
    dialog.setTeacherId(m_teaId);
    dialog.setHomeworkId(hwId);
    dialog.exec();
}

void HomeworkManageDialog::on_correctBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要批改的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    
    HomeworkCorrectDialog dialog(this);
    dialog.setTeacherId(m_teaId);
    dialog.setHomeworkId(hwId);
    dialog.exec();
    
    loadHomeworkList();
}

void HomeworkManageDialog::on_exportListBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要导出的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    
    QString filePath = QFileDialog::getSaveFileName(this, "导出未提交名单", "", "文本文件 (*.txt)");
    if (filePath.isEmpty()) return;

    HomeworkManagerService service;
    if (service.exportUnsubmittedList(hwId, filePath)) {
        QMessageBox::information(this, "成功", QString("名单已导出至：%1").arg(filePath));
    } else {
        QMessageBox::warning(this, "失败", "导出失败");
    }
}

void HomeworkManageDialog::on_batchRemindBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    QString title = ui->homeworkTable->item(row, 2)->text();
    
    HomeworkManagerService service;
    int unsubmittedCount = service.getUnsubmittedCount(hwId);
    
    if (unsubmittedCount == 0) {
        QMessageBox::information(this, "提示", "没有未提交的学生");
        return;
    }

    if (QMessageBox::question(this, "确认提醒", QString("确定要提醒%1名未提交作业「%2」的学生吗？").arg(unsubmittedCount).arg(title)) == QMessageBox::Yes) {
        if (service.batchRemindUnsubmitted(hwId)) {
            QMessageBox::information(this, "成功", QString("已发送提醒给%1名学生").arg(unsubmittedCount));
        } else {
            QMessageBox::warning(this, "失败", "提醒发送失败");
        }
    }
}

void HomeworkManageDialog::on_allBtn_clicked() {
    m_currentStatus = -1;
    loadHomeworkList();
}

void HomeworkManageDialog::on_publishedBtn_clicked() {
    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getActiveHomeworkByTeacher(m_teaId);

    for (const HomeworkInfo& hw : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(hw.allow_late == 1 ? "是" : "否"));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(hw.correct_type == 0 ? "手动批改" : "系统归档"));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem("正常"));

        int submitCount = service.getSubmitCount(hw.hw_id);
        int correctedCount = service.getCorrectedCount(hw.hw_id);
        int unsubmittedCount = service.getUnsubmittedCount(hw.hw_id);

        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(QString::number(submitCount)));
        ui->homeworkTable->setItem(row, 8, new QTableWidgetItem(QString::number(correctedCount)));
        ui->homeworkTable->setItem(row, 9, new QTableWidgetItem(QString::number(unsubmittedCount)));
    }
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkManageDialog::on_withdrawnBtn_clicked() {
    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getTeacherHomeworkList(m_teaId);

    for (const HomeworkInfo& hw : list) {
        if (hw.is_cancel != 1) continue;
        
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(hw.allow_late == 1 ? "是" : "否"));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(hw.correct_type == 0 ? "手动批改" : "系统归档"));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem("<span style='color:red'>已撤回</span>"));

        int submitCount = service.getSubmitCount(hw.hw_id);
        int correctedCount = service.getCorrectedCount(hw.hw_id);
        int unsubmittedCount = service.getUnsubmittedCount(hw.hw_id);

        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(QString::number(submitCount)));
        ui->homeworkTable->setItem(row, 8, new QTableWidgetItem(QString::number(correctedCount)));
        ui->homeworkTable->setItem(row, 9, new QTableWidgetItem(QString::number(unsubmittedCount)));
    }
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkManageDialog::on_refreshBtn_clicked() {
    loadHomeworkList();
}