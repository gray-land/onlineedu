#include "homework_detail_dialog.h"
#include "ui_homework_detail_dialog.h"
#include "homework_manager_service.h"
#include "dao_user.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QDesktopServices>
#include <QUrl>

HomeworkDetailDialog::HomeworkDetailDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkDetailDialog),
    m_teaId(0),
    m_hwId(0),
    m_currentStuId(0) {
    ui->setupUi(this);

    QStringList headers = {"学生ID", "学生姓名", "提交时间", "是否迟交", "分数", "等级", "状态"};
    ui->studentTable->setHorizontalHeaderLabels(headers);
    ui->studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

HomeworkDetailDialog::~HomeworkDetailDialog() {
    delete ui;
}

void HomeworkDetailDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
}

void HomeworkDetailDialog::setHomeworkId(int hwId) {
    m_hwId = hwId;
    loadHomeworkInfo();
    loadStudentSubmitList();
}

void HomeworkDetailDialog::loadHomeworkInfo() {
    HomeworkManagerService service;
    HomeworkInfo hw = service.getHomeworkDetail(m_hwId);
    
    if (hw.hw_id == 0) return;

    ui->titleLabel->setText(hw.hw_title);
    ui->contentEdit->setPlainText(hw.hw_content);
    ui->deadlineLabel->setText(QString("截止时间：%1").arg(hw.deadline));
    ui->allowLateLabel->setText(QString("允许迟交：%1").arg(hw.allow_late == 1 ? "是" : "否"));
    ui->gradeModeLabel->setText(QString("批改模式：%1").arg(hw.grade_mode == 0 ? "手动批改" : "系统归档"));

    int submitCount = service.getSubmitCount(m_hwId);
    int correctedCount = service.getCorrectedCount(m_hwId);
    int unsubmittedCount = service.getUnsubmittedCount(m_hwId);

    ui->submitCountLabel->setText(QString("已提交：%1人").arg(submitCount));
    ui->correctedCountLabel->setText(QString("已批改：%1人").arg(correctedCount));
    ui->unsubmittedCountLabel->setText(QString("未提交：%1人").arg(unsubmittedCount));
}

void HomeworkDetailDialog::loadStudentSubmitList() {
    ui->studentTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getStudentSubmitStatus(m_hwId);

    DaoUser daoUser;
    for (const HomeworkInfo& hw : list) {
        if (hw.stu_id == 0) continue;

        int row = ui->studentTable->rowCount();
        ui->studentTable->insertRow(row);

        UserInfo stu = daoUser.queryUserInfo(hw.stu_id);

        ui->studentTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.stu_id)));
        ui->studentTable->setItem(row, 1, new QTableWidgetItem(stu.real_name));
        ui->studentTable->setItem(row, 2, new QTableWidgetItem(hw.submit_time));
        ui->studentTable->setItem(row, 3, new QTableWidgetItem(hw.is_late == 1 ? "是" : "否"));
        ui->studentTable->setItem(row, 4, new QTableWidgetItem(hw.score > 0 ? QString::number(hw.score) : "-"));
        ui->studentTable->setItem(row, 5, new QTableWidgetItem(hw.score_level.isEmpty() ? "-" : hw.score_level));
        
        QString statusText;
        if (hw.score > 0) {
            statusText = "已批改";
        } else {
            statusText = hw.submit_time.isEmpty() ? "未提交" : "待批改";
        }
        ui->studentTable->setItem(row, 6, new QTableWidgetItem(statusText));
    }
}

void HomeworkDetailDialog::loadFileList() {
    ui->fileList->clear();
    if (m_currentStuId == 0) return;

    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getStudentSubmitFiles(m_hwId, m_currentStuId);

    for (const HomeworkFileInfo& file : files) {
        ui->fileList->addItem(file.file_name);
    }
}

void HomeworkDetailDialog::on_viewFileBtn_clicked() {
    QListWidgetItem *item = ui->fileList->currentItem();
    if (!item) {
        QMessageBox::warning(this, "提示", "请先选择要查看的文件");
        return;
    }

    QString fileName = item->text();
    
    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getStudentSubmitFiles(m_hwId, m_currentStuId);
    
    for (const HomeworkFileInfo& file : files) {
        if (file.file_name == fileName) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(file.file_path));
            return;
        }
    }

    QMessageBox::warning(this, "提示", "文件不存在");
}

void HomeworkDetailDialog::on_downloadBtn_clicked() {
    QListWidgetItem *item = ui->fileList->currentItem();
    if (!item) {
        QMessageBox::warning(this, "提示", "请先选择要下载的文件");
        return;
    }

    QString fileName = item->text();
    
    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getStudentSubmitFiles(m_hwId, m_currentStuId);
    
    for (const HomeworkFileInfo& file : files) {
        if (file.file_name == fileName) {
            QString destPath = QFileDialog::getSaveFileName(this, "保存文件", fileName);
            if (!destPath.isEmpty()) {
                QFile::copy(file.file_path, destPath);
                QMessageBox::information(this, "成功", "文件下载成功");
            }
            return;
        }
    }

    QMessageBox::warning(this, "提示", "文件不存在");
}

void HomeworkDetailDialog::on_downloadAllBtn_clicked() {
    if (m_currentStuId == 0) {
        QMessageBox::warning(this, "提示", "请先选择学生");
        return;
    }

    QString destDir = QFileDialog::getExistingDirectory(this, "选择保存目录");
    if (destDir.isEmpty()) return;

    HomeworkManagerService service;
    if (service.downloadStudentFiles(m_hwId, m_currentStuId, destDir)) {
        QMessageBox::information(this, "成功", QString("文件已下载至：%1").arg(destDir));
    } else {
        QMessageBox::warning(this, "失败", "下载失败");
    }
}

void HomeworkDetailDialog::on_downloadAllStudentsBtn_clicked() {
    QString destDir = QFileDialog::getExistingDirectory(this, "选择保存目录");
    if (destDir.isEmpty()) return;

    HomeworkManagerService service;
    if (service.downloadAllStudentFiles(m_hwId, destDir)) {
        QMessageBox::information(this, "成功", QString("所有文件已下载至：%1").arg(destDir));
    } else {
        QMessageBox::warning(this, "失败", "下载失败");
    }
}

void HomeworkDetailDialog::on_closeBtn_clicked() {
    accept();
}