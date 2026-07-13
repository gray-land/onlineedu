#include "homework_view_dialog.h"
#include "ui_homework_view_dialog.h"
#include "homework_manager_service.h"
#include <QTableWidgetItem>
#include <QHeaderView>

HomeworkViewDialog::HomeworkViewDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkViewDialog),
    m_stuId(0) {
    ui->setupUi(this);

    QStringList headers = {"作业ID", "课程名称", "作业标题", "提交时间", "分数", "等级", "评语", "状态"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);
    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

HomeworkViewDialog::~HomeworkViewDialog() {
    delete ui;
}

void HomeworkViewDialog::setStudentId(int stuId) {
    m_stuId = stuId;
    loadHomeworkList();
}

void HomeworkViewDialog::loadHomeworkList() {
    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> list = service.getStudentCorrected(m_stuId);

    for (const HomeworkSubmitInfo& submit : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(submit.homework_id)));
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(submit.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(submit.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(submit.submit_time));

        if (submit.score > 0) {
            ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(QString::number(submit.score)));
        } else {
            ui->homeworkTable->setItem(row, 4, new QTableWidgetItem("-"));
        }

        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(submit.level.isEmpty() ? "-" : submit.level));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(submit.teacher_comment.isEmpty() ? "-" : submit.teacher_comment));
        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem("已批改"));
    }

    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkViewDialog::on_closeBtn_clicked() {
    accept();
}