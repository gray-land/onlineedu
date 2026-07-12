#include "homework_manage_dialog.h"
#include "ui_homework_manage_dialog.h"
#include "homework_manager_service.h"
#include "homework_create_dialog.h"
#include "homework_detail_dialog.h"
#include "homework_correct_dialog.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>

HomeworkManageDialog::HomeworkManageDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkManageDialog),
    m_teaId(0),
    m_currentStatus(-1) {
    ui->setupUi(this);

    QStringList headers = {"作业ID", "课程ID", "标题", "截止时间", "允许迟交", "批改模式", "状态", "提交数", "批改数", "未提交数"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);
    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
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
    QList<HomeworkInfo> list;

    if (m_currentStatus >= 0) {
        list = service.getHomeworkByStatus(m_teaId, m_currentStatus);
    } else {
        list = service.getTeacherHomeworkList(m_teaId);
    }

    for (const HomeworkInfo& hw : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(QString::number(hw.course_id)));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(getAllowLateText(hw.allow_late)));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(getGradeModeText(hw.grade_mode)));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(getStatusText(hw.status)));

        int submitCount = service.getSubmitCount(hw.hw_id);
        int correctedCount = service.getCorrectedCount(hw.hw_id);
        int unsubmittedCount = service.getUnsubmittedCount(hw.hw_id);

        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(QString::number(submitCount)));
        ui->homeworkTable->setItem(row, 8, new QTableWidgetItem(QString::number(correctedCount)));
        ui->homeworkTable->setItem(row, 9, new QTableWidgetItem(QString::number(unsubmittedCount)));
    }
}

void HomeworkManageDialog::loadHomeworkListByStatus(int status) {
    m_currentStatus = status;
    loadHomeworkList();
}

QString HomeworkManageDialog::getStatusText(int status) {
    switch (status) {
    case 0: return "待发布";
    case 1: return "已发布";
    case 2: return "已撤回";
    case 3: return "已归档";
    default: return "未知";
    }
}

QString HomeworkManageDialog::getGradeModeText(int mode) {
    return mode == 0 ? "手动批改" : "系统归档";
}

QString HomeworkManageDialog::getAllowLateText(int allow) {
    return allow == 1 ? "是" : "否";
}

void HomeworkManageDialog::on_createBtn_clicked() {
    HomeworkCreateDialog dialog(this);
    dialog.setTeacherId(m_teaId);
    if (dialog.exec() == QDialog::Accepted) {
        loadHomeworkList();
    }
}

void HomeworkManageDialog::on_editBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    int status = ui->homeworkTable->item(row, 6)->text() == "已发布" ? 1 : 0;
    
    if (status != 1) {
        QMessageBox::warning(this, "提示", "只有已发布的作业才能编辑");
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
    int status = ui->homeworkTable->item(row, 6)->text() == "已发布" ? 1 : 0;
    
    if (status != 1) {
        QMessageBox::warning(this, "提示", "只有已发布的作业才能追加附件");
        return;
    }

    QStringList filePaths = QFileDialog::getOpenFileNames(this, "选择附件文件", "",
        "所有文件 (*.*);;Word文档 (*.doc *.docx);;图片 (*.jpg *.jpeg *.png);;PDF文件 (*.pdf);;压缩包 (*.zip *.rar)");

    if (filePaths.isEmpty()) return;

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
    int status = ui->homeworkTable->item(row, 6)->text() == "已发布" ? 1 : 0;
    
    if (status != 1) {
        QMessageBox::warning(this, "提示", "只有已发布的作业才能撤回");
        return;
    }

    if (QMessageBox::question(this, "确认撤回", QString("确定要撤回作业「%1」吗？").arg(title)) == QMessageBox::Yes) {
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
    loadHomeworkListByStatus(1);
}

void HomeworkManageDialog::on_withdrawnBtn_clicked() {
    loadHomeworkListByStatus(2);
}

void HomeworkManageDialog::on_refreshBtn_clicked() {
    loadHomeworkList();
}