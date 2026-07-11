#include "homework_view_dialog.h"
#include "ui_homework_view_dialog.h"
#include "dao_homework.h"
#include "dao_course.h"
#include <QTableWidgetItem>

HomeworkViewDialog::HomeworkViewDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkViewDialog),
    m_stuId(0) {
    ui->setupUi(this);
    connect(ui->closeBtn, &QPushButton::clicked, this, &HomeworkViewDialog::on_closeBtn_clicked);

    QStringList headers = {"作业ID", "课程名称", "作业标题", "提交时间", "分数", "评语", "状态"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);
    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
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
    DaoHomework daoHomework;
    QList<HomeworkInfo> list = daoHomework.queryHomeworkByStudent(m_stuId);
    DaoCourse daoCourse;

    for (const HomeworkInfo& hw : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        ui->homeworkTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));

        CourseInfo course = daoCourse.queryCourseById(hw.course_id);
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(course.course_name));

        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.submit_time));

        if (hw.score > 0) {
            ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(QString::number(hw.score)));
        } else {
            ui->homeworkTable->setItem(row, 4, new QTableWidgetItem("未批改"));
        }

        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(hw.comment.isEmpty() ? "-" : hw.comment));

        QString statusText;
        if (hw.score > 0) {
            statusText = "已批改";
        } else {
            statusText = "待批改";
        }
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(statusText));
    }
}

void HomeworkViewDialog::on_closeBtn_clicked() {
    accept();
}