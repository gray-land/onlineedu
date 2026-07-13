#include "class_manage_dialog.h"
#include "database/dao_course_class.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>

ClassManageDialog::ClassManageDialog(int courseId, const QString& courseName, int teacherId, QWidget* parent)
    : QDialog(parent)
    , m_courseId(courseId)
    , m_teacherId(teacherId)
    , m_courseName(courseName)
    , m_dao(new DaoCourseClass())
{
    setupUi();
    loadClasses();
}

ClassManageDialog::~ClassManageDialog() {
    delete m_dao;
}

void ClassManageDialog::setupUi() {
    setWindowTitle(QString("管理班级 - %1").arg(m_courseName));
    setMinimumSize(650, 400);
    resize(700, 480);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // 标题
    QLabel* title = new QLabel(QString("课程「%1」的班级管理").arg(m_courseName), this);
    title->setStyleSheet("font-size: 15px; font-weight: bold; margin-bottom: 8px;");
    mainLayout->addWidget(title);

    // 创建班级区域
    QHBoxLayout* addLayout = new QHBoxLayout();
    addLayout->addWidget(new QLabel("班级名称:", this));
    m_classNameEdit = new QLineEdit(this);
    m_classNameEdit->setPlaceholderText("如：2024级计算机1班");
    addLayout->addWidget(m_classNameEdit, 1);

    m_addBtn = new QPushButton("创建班级", this);
    m_addBtn->setStyleSheet(
        "QPushButton { background: #2196F3; color: white; border: none; padding: 6px 16px;"
        "border-radius: 3px; } QPushButton:hover { background: #0b7dda; }");
    addLayout->addWidget(m_addBtn);
    mainLayout->addLayout(addLayout);

    // 表格
    m_table = new QTableWidget(this);
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"班级ID", "班级名称", "邀请码", "学生人数", "创建时间"});
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    mainLayout->addWidget(m_table);

    // 操作按钮
    QHBoxLayout* btnLayout = new QHBoxLayout();
    m_viewBtn = new QPushButton("查看学生", this);
    m_deleteBtn = new QPushButton("删除班级", this);
    m_deleteBtn->setStyleSheet(
        "QPushButton { background: #f44336; color: white; border: none; padding: 6px 16px;"
        "border-radius: 3px; } QPushButton:hover { background: #d32f2f; }");
    btnLayout->addWidget(m_viewBtn);
    btnLayout->addStretch();
    btnLayout->addWidget(m_deleteBtn);
    mainLayout->addLayout(btnLayout);

    // 连接
    connect(m_addBtn, &QPushButton::clicked, this, &ClassManageDialog::on_addClassClicked);
    connect(m_deleteBtn, &QPushButton::clicked, this, &ClassManageDialog::on_deleteClassClicked);
    connect(m_viewBtn, &QPushButton::clicked, this, &ClassManageDialog::on_viewStudentsClicked);
    connect(m_classNameEdit, &QLineEdit::returnPressed, this, &ClassManageDialog::on_addClassClicked);
}

void ClassManageDialog::loadClasses() {
    m_table->setRowCount(0);
    QList<CourseClassInfo> classes = m_dao->queryClassesByCourse(m_courseId);

    for (const CourseClassInfo& cls : classes) {
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(cls.class_id)));
        m_table->setItem(row, 1, new QTableWidgetItem(cls.class_name));
        m_table->setItem(row, 2, new QTableWidgetItem(cls.invite_code));
        m_table->setItem(row, 3, new QTableWidgetItem(QString::number(cls.student_count)));
        m_table->setItem(row, 4, new QTableWidgetItem(cls.create_time));
    }
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void ClassManageDialog::on_addClassClicked() {
    QString name = m_classNameEdit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入班级名称");
        return;
    }

    CourseClassInfo info;
    info.course_id = m_courseId;
    info.teacher_id = m_teacherId;
    info.class_name = name;

    if (m_dao->addClass(info)) {
        m_classNameEdit->clear();
        loadClasses();
        QMessageBox::information(this, "成功",
            QString("班级「%1」创建成功！邀请码已自动生成。").arg(name));
    } else {
        QMessageBox::warning(this, "错误", "创建班级失败");
    }
}

void ClassManageDialog::on_deleteClassClicked() {
    int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的班级");
        return;
    }

    int classId = m_table->item(row, 0)->text().toInt();
    QString className = m_table->item(row, 1)->text();

    if (QMessageBox::question(this, "确认删除",
        QString("确定要删除班级「%1」吗？该班级下的所有学生选课记录将被一并删除。").arg(className))
        == QMessageBox::Yes) {
        if (m_dao->deleteClass(classId)) {
            loadClasses();
        } else {
            QMessageBox::warning(this, "错误", "删除失败");
        }
    }
}

void ClassManageDialog::on_viewStudentsClicked() {
    int row = m_table->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择一个班级");
        return;
    }

    int classId = m_table->item(row, 0)->text().toInt();
    QString className = m_table->item(row, 1)->text();

    QList<EnrollmentInfo> students = m_dao->queryEnrollmentsByClass(classId);

    QStringList studentList;
    for (const EnrollmentInfo& e : students) {
        studentList.append(QString("学生ID: %1  加入时间: %2").arg(e.student_id).arg(e.enroll_time));
    }

    QMessageBox::information(this,
        QString("班级「%1」学生列表 (%2人)").arg(className).arg(students.size()),
        students.isEmpty() ? "暂无学生加入" : studentList.join("\n"));
}
