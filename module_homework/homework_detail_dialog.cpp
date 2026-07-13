#include "homework_detail_dialog.h"
#include "ui_homework_detail_dialog.h"
#include "homework_manager_service.h"
#include "dao_user.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QDesktopServices>
#include <QUrl>
#include <QHeaderView>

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
    ui->studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    connect(ui->studentTable, &QTableWidget::itemClicked, this, &HomeworkDetailDialog::onStudentSelected);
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
    ui->gradeModeLabel->setText(QString("批改模式：%1").arg(hw.correct_type == 0 ? "手动批改" : "系统归档"));

    int submitCount = service.getSubmitCount(m_hwId);
    int correctedCount = service.getCorrectedCount(m_hwId);
    int unsubmittedCount = service.getUnsubmittedCount(m_hwId);

    ui->submitCountLabel->setText(QString("已提交：%1人").arg(submitCount));
    ui->correctedCountLabel->setText(QString("已批改：%1人").arg(correctedCount));
    ui->unsubmittedCountLabel->setText(QString("未提交：%1人").arg(unsubmittedCount));

    QList<HomeworkFileInfo> files = service.getHomeworkFiles(m_hwId);
    ui->fileList->clear();
    for (const HomeworkFileInfo& file : files) {
        if (file.is_correction == 0) {
            ui->fileList->addItem(file.file_name);
        }
    }
}

void HomeworkDetailDialog::loadStudentSubmitList() {
    ui->studentTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> list = service.getStudentSubmitStatus(m_hwId);

    DaoUser daoUser;
    for (const HomeworkSubmitInfo& submit : list) {
        int row = ui->studentTable->rowCount();
        ui->studentTable->insertRow(row);

        UserInfo stu = daoUser.queryUserInfo(submit.stu_id);

        ui->studentTable->setItem(row, 0, new QTableWidgetItem(QString::number(submit.stu_id)));
        ui->studentTable->setItem(row, 1, new QTableWidgetItem(stu.real_name));
        ui->studentTable->setItem(row, 2, new QTableWidgetItem(submit.submit_time));
        ui->studentTable->setItem(row, 3, new QTableWidgetItem(submit.is_late == 1 ? "<span style='color:red'>迟交</span>" : "否"));
        ui->studentTable->setItem(row, 4, new QTableWidgetItem(submit.score > 0 ? QString::number(submit.score) : "-"));
        ui->studentTable->setItem(row, 5, new QTableWidgetItem(submit.level.isEmpty() ? "-" : submit.level));
        
        QString statusText;
        if (submit.status == 2) {
            statusText = "已批改";
        } else if (submit.status == 1) {
            statusText = "待批改";
        } else {
            statusText = "未提交";
        }
        ui->studentTable->setItem(row, 6, new QTableWidgetItem(statusText));
    }
    ui->studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkDetailDialog::onStudentSelected(QTableWidgetItem* item) {
    int row = item->row();
    m_currentStuId = ui->studentTable->item(row, 0)->text().toInt();
    loadStudentFileList();
}

void HomeworkDetailDialog::loadStudentFileList() {
    ui->fileList->clear();
    if (m_currentStuId == 0) {
        loadHomeworkInfo();
        return;
    }

    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> submits = service.getSubmissionsByHomeworkAndStudent(m_hwId, m_currentStuId);
    
    for (const HomeworkSubmitInfo& submit : submits) {
        QList<HomeworkFileInfo> files = service.getSubmitFiles(submit.submit_id);
        for (const HomeworkFileInfo& file : files) {
            ui->fileList->addItem(QString("[版本%1] %2").arg(submit.version).arg(file.file_name));
        }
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
    QList<HomeworkSubmitInfo> submits = service.getSubmissionsByHomeworkAndStudent(m_hwId, m_currentStuId);
    
    for (const HomeworkSubmitInfo& submit : submits) {
        QList<HomeworkFileInfo> files = service.getSubmitFiles(submit.submit_id);
        for (const HomeworkFileInfo& file : files) {
            if (fileName.contains(file.file_name)) {
                QDesktopServices::openUrl(QUrl::fromLocalFile(file.file_path));
                return;
            }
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
    QList<HomeworkSubmitInfo> submits = service.getSubmissionsByHomeworkAndStudent(m_hwId, m_currentStuId);
    
    for (const HomeworkSubmitInfo& submit : submits) {
        QList<HomeworkFileInfo> files = service.getSubmitFiles(submit.submit_id);
        for (const HomeworkFileInfo& file : files) {
            if (fileName.contains(file.file_name)) {
                QString destPath = QFileDialog::getSaveFileName(this, "保存文件", file.file_name);
                if (!destPath.isEmpty()) {
                    QFile::copy(file.file_path, destPath);
                    QMessageBox::information(this, "成功", "文件下载成功");
                }
                return;
            }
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
    QList<HomeworkSubmitInfo> submits = service.getSubmissionsByHomeworkAndStudent(m_hwId, m_currentStuId);
    
    for (const HomeworkSubmitInfo& submit : submits) {
        service.downloadStudentFiles(submit.submit_id, destDir);
    }
    
    QMessageBox::information(this, "成功", QString("文件已下载至：%1").arg(destDir));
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