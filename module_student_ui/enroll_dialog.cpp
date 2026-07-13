#include "enroll_dialog.h"
#include "database/dao_course_class.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QMessageBox>

EnrollDialog::EnrollDialog(int studentId, QWidget* parent)
    : QDialog(parent)
    , m_studentId(studentId)
    , m_dao(new DaoCourseClass())
{
    setupUi();
}

EnrollDialog::~EnrollDialog() {
    delete m_dao;
}

void EnrollDialog::setupUi() {
    setWindowTitle("加入课程");
    setFixedSize(380, 220);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Step 1: 验证码输入
    m_verifyWidget = new QWidget(this);
    QVBoxLayout* vl1 = new QVBoxLayout(m_verifyWidget);
    m_verifyTitle = new QLabel("请输入课程邀请码（6位数字）", m_verifyWidget);
    m_verifyTitle->setStyleSheet("font-size: 14px; margin-bottom: 8px;");
    vl1->addWidget(m_verifyTitle);

    m_inviteCodeEdit = new QLineEdit(m_verifyWidget);
    m_inviteCodeEdit->setPlaceholderText("输入6位邀请码...");
    m_inviteCodeEdit->setMaxLength(6);
    m_inviteCodeEdit->setStyleSheet("font-size: 18px; padding: 8px;");
    vl1->addWidget(m_inviteCodeEdit);

    m_verifyBtn = new QPushButton("验证", m_verifyWidget);
    m_verifyBtn->setStyleSheet(
        "QPushButton { background: #2196F3; color: white; border: none; padding: 8px;"
        "border-radius: 3px; font-size: 14px; } QPushButton:hover { background: #0b7dda; }");
    vl1->addWidget(m_verifyBtn);
    mainLayout->addWidget(m_verifyWidget);

    // Step 2: 确认信息
    m_confirmWidget = new QWidget(this);
    QVBoxLayout* vl2 = new QVBoxLayout(m_confirmWidget);
    m_infoLabel = new QLabel(m_confirmWidget);
    m_infoLabel->setStyleSheet("font-size: 13px; padding: 8px;");
    m_infoLabel->setWordWrap(true);
    vl2->addWidget(m_infoLabel);

    m_warnLabel = new QLabel("加入后即可观看直播、提交作业", m_confirmWidget);
    m_warnLabel->setStyleSheet("color: #666; font-size: 12px;");
    vl2->addWidget(m_warnLabel);

    QHBoxLayout* btnRow = new QHBoxLayout();
    m_confirmBtn = new QPushButton("确认加入", m_confirmWidget);
    m_confirmBtn->setStyleSheet(
        "QPushButton { background: #4CAF50; color: white; border: none; padding: 8px 16px;"
        "border-radius: 3px; } QPushButton:hover { background: #45a049; }");
    m_cancelBtn = new QPushButton("返回", m_confirmWidget);
    btnRow->addWidget(m_cancelBtn);
    btnRow->addWidget(m_confirmBtn);
    vl2->addLayout(btnRow);
    m_confirmWidget->hide();
    mainLayout->addWidget(m_confirmWidget);

    // Connections
    connect(m_verifyBtn, &QPushButton::clicked, this, &EnrollDialog::on_verifyClicked);
    connect(m_confirmBtn, &QPushButton::clicked, this, &EnrollDialog::on_confirmClicked);
    connect(m_cancelBtn, &QPushButton::clicked, this, [this]() {
        m_confirmWidget->hide();
        m_verifyWidget->show();
        m_inviteCodeEdit->clear();
        m_inviteCodeEdit->setFocus();
    });
    connect(m_inviteCodeEdit, &QLineEdit::returnPressed, this, &EnrollDialog::on_verifyClicked);

    m_inviteCodeEdit->setFocus();
}

void EnrollDialog::on_verifyClicked() {
    QString code = m_inviteCodeEdit->text().trimmed();
    if (code.isEmpty() || code.length() != 6) {
        QMessageBox::warning(this, "提示", "请输入6位邀请码");
        return;
    }

    m_foundClass = m_dao->queryClassByInviteCode(code);
    if (m_foundClass.class_id < 0) {
        QMessageBox::warning(this, "无效邀请码", "未找到该邀请码对应的课程班级，请检查后重试。");
        return;
    }

    // 检查是否已加入
    if (m_dao->isEnrolled(m_foundClass.course_id, m_studentId)) {
        QMessageBox::information(this, "提示", "您已加入该课程，无需重复加入。");
        return;
    }

    // 显示确认步骤
    showConfirmStep(m_foundClass);
}

void EnrollDialog::showConfirmStep(const CourseClassInfo& cls) {
    m_verifyWidget->hide();

    // 查询课程名和教师名
    QString courseName = QString("课程ID: %1").arg(cls.course_id);
    QString teacherName;

    {
        QSqlDatabase db = QSqlDatabase::database();
        if (db.isOpen()) {
            QSqlQuery q(db);
            q.finish();
            q.prepare("SELECT course_name FROM t_course WHERE course_id = ?");
            q.addBindValue(cls.course_id);
            if (q.exec() && q.next()) {
                courseName = q.value(0).toString();
            }
            q.finish();

            q.finish();
            q.prepare("SELECT real_name FROM t_user WHERE user_id = ?");
            q.addBindValue(cls.teacher_id);
            if (q.exec() && q.next()) {
                teacherName = q.value(0).toString();
            }
            q.finish();
        }
    }
    if (teacherName.isEmpty()) teacherName = "未知";

    m_infoLabel->setText(
        QString("<b>课程:</b> %1<br>"
                "<b>班级:</b> %2<br>"
                "<b>教师:</b> %3<br>"
                "<b>当前人数:</b> %4 人<br><br>"
                "确认加入此课程班级吗？")
            .arg(courseName)
            .arg(cls.class_name)
            .arg(teacherName)
            .arg(cls.student_count));

    m_confirmWidget->show();
}

void EnrollDialog::on_confirmClicked() {
    if (m_dao->enrollStudent(m_foundClass.class_id, m_studentId)) {
        QMessageBox::information(this, "成功", "已成功加入课程！您现在可以观看直播和提交作业。");
        accept();
    } else {
        QMessageBox::warning(this, "错误", "加入课程失败，请稍后重试。");
    }
}
