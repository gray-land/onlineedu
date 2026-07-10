#include "homework_correct_dialog.h"
#include "ui_homework_correct_dialog.h"
#include "homework_correct_service.h"
#include <QMessageBox>
#include <QTableWidgetItem>

HomeworkCorrectDialog::HomeworkCorrectDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkCorrectDialog),
    m_teaId(0) {
    ui->setupUi(this);
    connect(ui->openFileBtn, &QPushButton::clicked, this, &HomeworkCorrectDialog::on_openFileBtn_clicked);
    connect(ui->submitBtn, &QPushButton::clicked, this, &HomeworkCorrectDialog::on_submitBtn_clicked);
    connect(ui->closeBtn, &QPushButton::clicked, this, &HomeworkCorrectDialog::on_closeBtn_clicked);

    QStringList headers = {"作业ID", "课程ID", "标题", "内容", "提交时间", "学生ID", "分数", "评语"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);
    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
}

HomeworkCorrectDialog::~HomeworkCorrectDialog() {
    delete ui;
}

void HomeworkCorrectDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
    loadHomeworkList();
}

void HomeworkCorrectDialog::loadHomeworkList() {
    ui->homeworkTable->setRowCount(0);
    HomeworkCorrectService service;
    QList<HomeworkInfo> list = service.getHomeworkListByTeacher(m_teaId);

    for (const HomeworkInfo& hw : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(QString::number(hw.course_id)));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.hw_content));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(hw.submit_time));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(QString::number(hw.stu_id)));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(hw.score > 0 ? QString::number(hw.score) : "未批改"));
        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(hw.comment.isEmpty() ? "-" : hw.comment));
    }
}

void HomeworkCorrectDialog::on_openFileBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要打开的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    HomeworkCorrectService service;
    if (!service.openHomeworkFile(hwId)) {
        QMessageBox::warning(this, "提示", "无法打开附件文件");
    }
}

void HomeworkCorrectDialog::on_submitBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要批改的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->text().toInt();
    int score = ui->scoreSpin->value();
    QString comment = ui->commentEdit->text().trimmed();

    if (comment.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入评语");
        return;
    }

    HomeworkCorrectService service;
    if (service.gradeHomework(hwId, score, comment)) {
        QMessageBox::information(this, "成功", "评分提交成功");
        loadHomeworkList();
        ui->scoreSpin->setValue(0);
        ui->commentEdit->clear();
    } else {
        QMessageBox::warning(this, "失败", "评分提交失败");
    }
}

void HomeworkCorrectDialog::on_closeBtn_clicked() {
    accept();
}
