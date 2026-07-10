#include "course_create_dialog.h"
#include "ui_course_create_dialog.h"
#include "course_service.h"
#include <QMessageBox>

CourseCreateDialog::CourseCreateDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CourseCreateDialog),
    m_teacherId(0) {
    ui->setupUi(this);
    connect(ui->submitBtn, &QPushButton::clicked, this, &CourseCreateDialog::on_submitBtn_clicked);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &CourseCreateDialog::on_cancelBtn_clicked);
}

CourseCreateDialog::~CourseCreateDialog() {
    delete ui;
}

void CourseCreateDialog::setTeacherId(int teacherId) {
    m_teacherId = teacherId;
}

void CourseCreateDialog::on_submitBtn_clicked() {
    QString courseName = ui->courseNameEdit->text().trimmed();
    QString courseDesc = ui->courseDescEdit->toPlainText().trimmed();
    double price = ui->priceSpin->value();
    int totalHour = ui->hourSpin->value();

    if (courseName.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入课程名称");
        return;
    }

    CourseService service;
    bool success = service.createCourse(courseName, courseDesc, price, totalHour, m_teacherId);

    if (success) {
        QMessageBox::information(this, "成功", "课程创建成功，等待管理员审核");
        accept();
    } else {
        QMessageBox::warning(this, "失败", "课程创建失败");
    }
}

void CourseCreateDialog::on_cancelBtn_clicked() {
    reject();
}
