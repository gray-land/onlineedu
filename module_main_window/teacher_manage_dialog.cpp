#include "teacher_manage_dialog.h"
#include "dao_user.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>

TeacherManageDialog::TeacherManageDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi();
    applyStyles();
    setWindowTitle("教师管理 - 审核与白名单");
    setMinimumSize(700, 500);
}

TeacherManageDialog::~TeacherManageDialog()
{
}

void TeacherManageDialog::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    m_tabWidget = new QTabWidget();
    mainLayout->addWidget(m_tabWidget);

    // ==================== Tab 1: 教师审核 ====================
    QWidget *auditTab = new QWidget();
    QVBoxLayout *auditLayout = new QVBoxLayout(auditTab);

    QLabel *auditTitle = new QLabel("待审核教师列表");
    auditTitle->setStyleSheet("font-size: 14px; font-weight: bold;");
    auditLayout->addWidget(auditTitle);

    m_pendingTable = new QTableWidget();
    m_pendingTable->setColumnCount(5);
    m_pendingTable->setHorizontalHeaderLabels({"ID", "用户名", "姓名", "手机号", "状态"});
    m_pendingTable->horizontalHeader()->setStretchLastSection(true);
    m_pendingTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_pendingTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_pendingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    auditLayout->addWidget(m_pendingTable);

    QHBoxLayout *auditBtnLayout = new QHBoxLayout();
    m_refreshPendingBtn = new QPushButton("刷新列表");
    m_approveBtn = new QPushButton("审核通过");
    m_rejectBtn = new QPushButton("驳回");
    m_approveBtn->setStyleSheet("QPushButton { background: #4CAF50; color: white; padding: 6px 16px; "
                                "border: none; border-radius: 3px; } QPushButton:hover { background: #45a049; }");
    m_rejectBtn->setStyleSheet("QPushButton { background: #f44336; color: white; padding: 6px 16px; "
                               "border: none; border-radius: 3px; } QPushButton:hover { background: #da190b; }");
    auditBtnLayout->addWidget(m_refreshPendingBtn);
    auditBtnLayout->addStretch();
    auditBtnLayout->addWidget(m_approveBtn);
    auditBtnLayout->addWidget(m_rejectBtn);
    auditLayout->addLayout(auditBtnLayout);

    m_tabWidget->addTab(auditTab, "教师审核");

    // ==================== Tab 2: 白名单管理 ====================
    QWidget *whitelistTab = new QWidget();
    QVBoxLayout *wlLayout = new QVBoxLayout(whitelistTab);

    QLabel *wlTitle = new QLabel("教师白名单管理");
    wlTitle->setStyleSheet("font-size: 14px; font-weight: bold;");
    wlLayout->addWidget(wlTitle);

    // 添加表单
    QGroupBox *addGroup = new QGroupBox("添加入白名单");
    QFormLayout *addForm = new QFormLayout(addGroup);
    QHBoxLayout *inputRow1 = new QHBoxLayout();
    m_workIdInput = new QLineEdit();
    m_workIdInput->setPlaceholderText("教师工号");
    m_nameInput = new QLineEdit();
    m_nameInput->setPlaceholderText("教师姓名");
    inputRow1->addWidget(m_workIdInput);
    inputRow1->addWidget(m_nameInput);
    addForm->addRow("工号/姓名：", inputRow1);

    QHBoxLayout *inputRow2 = new QHBoxLayout();
    m_deptInput = new QLineEdit();
    m_deptInput->setPlaceholderText("所属院系");
    m_subjectInput = new QLineEdit();
    m_subjectInput->setPlaceholderText("授课科目");
    inputRow2->addWidget(m_deptInput);
    inputRow2->addWidget(m_subjectInput);
    addForm->addRow("院系/科目：", inputRow2);

    m_addWhitelistBtn = new QPushButton("添加");
    m_addWhitelistBtn->setStyleSheet("QPushButton { background: #2196F3; color: white; padding: 6px 20px; "
                                     "border: none; border-radius: 3px; } QPushButton:hover { background: #0b7dda; }");
    addForm->addRow("", m_addWhitelistBtn);
    wlLayout->addWidget(addGroup);

    // 白名单列表
    m_whitelistTable = new QTableWidget();
    m_whitelistTable->setColumnCount(5);
    m_whitelistTable->setHorizontalHeaderLabels({"ID", "工号", "姓名", "院系", "科目"});
    m_whitelistTable->horizontalHeader()->setStretchLastSection(true);
    m_whitelistTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_whitelistTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_whitelistTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    wlLayout->addWidget(m_whitelistTable);

    QHBoxLayout *wlBtnLayout = new QHBoxLayout();
    m_refreshWhitelistBtn = new QPushButton("刷新列表");
    m_deleteWhitelistBtn = new QPushButton("删除选中");
    m_deleteWhitelistBtn->setStyleSheet("QPushButton { background: #f44336; color: white; padding: 6px 16px; "
                                        "border: none; border-radius: 3px; } QPushButton:hover { background: #da190b; }");
    wlBtnLayout->addWidget(m_refreshWhitelistBtn);
    wlBtnLayout->addStretch();
    wlBtnLayout->addWidget(m_deleteWhitelistBtn);
    wlLayout->addLayout(wlBtnLayout);

    m_tabWidget->addTab(whitelistTab, "白名单管理");

    // ==================== 连接信号 ====================
    connect(m_refreshPendingBtn, &QPushButton::clicked, this, &TeacherManageDialog::loadPendingTeachers);
    connect(m_approveBtn, &QPushButton::clicked, this, &TeacherManageDialog::onApproveTeacher);
    connect(m_rejectBtn, &QPushButton::clicked, this, &TeacherManageDialog::onRejectTeacher);

    connect(m_refreshWhitelistBtn, &QPushButton::clicked, this, &TeacherManageDialog::loadWhitelist);
    connect(m_addWhitelistBtn, &QPushButton::clicked, this, &TeacherManageDialog::onAddWhitelist);
    connect(m_deleteWhitelistBtn, &QPushButton::clicked, this, &TeacherManageDialog::onDeleteWhitelist);

    // 初始加载
    loadPendingTeachers();
    loadWhitelist();
}

void TeacherManageDialog::applyStyles()
{
    setStyleSheet(
        "QTabWidget::pane { border: 1px solid #ddd; }"
        "QTabBar::tab { padding: 8px 20px; border: 1px solid #ddd; border-bottom: none; "
        "border-top-left-radius: 4px; border-top-right-radius: 4px; background: #f0f0f0; }"
        "QTabBar::tab:selected { background: white; font-weight: bold; }"
    );
}

// ==================== 教师审核 ====================

void TeacherManageDialog::loadPendingTeachers()
{
    m_pendingTable->setRowCount(0);
    DaoUser dao;
    QList<UserInfo> pendingList = dao.queryTeachersByStatus(0);

    for (const UserInfo &user : pendingList) {
        int row = m_pendingTable->rowCount();
        m_pendingTable->insertRow(row);
        m_pendingTable->setItem(row, 0, new QTableWidgetItem(QString::number(user.user_id)));
        m_pendingTable->setItem(row, 1, new QTableWidgetItem(user.username));
        m_pendingTable->setItem(row, 2, new QTableWidgetItem(user.real_name));
        m_pendingTable->setItem(row, 3, new QTableWidgetItem(user.phone));
        m_pendingTable->setItem(row, 4, new QTableWidgetItem("待审核"));
    }
    m_pendingTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void TeacherManageDialog::onApproveTeacher()
{
    int row = m_pendingTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要审核的教师");
        return;
    }

    QTableWidgetItem *idItem = m_pendingTable->item(row, 0);
    QTableWidgetItem *nameItem = m_pendingTable->item(row, 2);
    if (!idItem || !nameItem) return;

    int userId = idItem->text().toInt();
    QString name = nameItem->text();

    if (QMessageBox::question(this, "确认审核",
        QString("确定审核通过教师「%1」吗？\n通过后该教师可正常使用全部功能。").arg(name))
        == QMessageBox::Yes) {
        DaoUser dao;
        if (dao.approveTeacher(userId)) {
            QMessageBox::information(this, "成功", "教师审核通过！");
            loadPendingTeachers();
        } else {
            QMessageBox::warning(this, "失败", "审核操作失败，请重试");
        }
    }
}

void TeacherManageDialog::onRejectTeacher()
{
    int row = m_pendingTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要驳回的教师");
        return;
    }

    QTableWidgetItem *idItem = m_pendingTable->item(row, 0);
    QTableWidgetItem *nameItem = m_pendingTable->item(row, 2);
    if (!idItem || !nameItem) return;

    int userId = idItem->text().toInt();
    QString name = nameItem->text();

    if (QMessageBox::question(this, "确认驳回",
        QString("确定驳回教师「%1」的注册申请吗？").arg(name))
        == QMessageBox::Yes) {
        DaoUser dao;
        if (dao.rejectTeacher(userId)) {
            QMessageBox::information(this, "完成", "已驳回该教师注册申请");
            loadPendingTeachers();
        } else {
            QMessageBox::warning(this, "失败", "操作失败，请重试");
        }
    }
}

// ==================== 白名单管理 ====================

void TeacherManageDialog::loadWhitelist()
{
    m_whitelistTable->setRowCount(0);
    DaoUser dao;
    QList<TeacherWhitelistInfo> list = dao.queryAllWhitelist();

    for (const TeacherWhitelistInfo &info : list) {
        int row = m_whitelistTable->rowCount();
        m_whitelistTable->insertRow(row);
        m_whitelistTable->setItem(row, 0, new QTableWidgetItem(QString::number(info.id)));
        m_whitelistTable->setItem(row, 1, new QTableWidgetItem(info.work_id));
        m_whitelistTable->setItem(row, 2, new QTableWidgetItem(info.teacher_name));
        m_whitelistTable->setItem(row, 3, new QTableWidgetItem(info.department));
        m_whitelistTable->setItem(row, 4, new QTableWidgetItem(info.subject));
    }
    m_whitelistTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void TeacherManageDialog::onAddWhitelist()
{
    QString workId = m_workIdInput->text().trimmed();
    QString dept = m_deptInput->text().trimmed();
    QString subject = m_subjectInput->text().trimmed();
    QString name = m_nameInput->text().trimmed();

    if (workId.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入教师工号");
        return;
    }
    if (name.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入教师姓名");
        return;
    }

    DaoUser dao;
    if (dao.checkTeacherWhitelist(workId)) {
        QMessageBox::warning(this, "提示", "该工号已在白名单中");
        return;
    }

    if (dao.addToWhitelist(workId, dept, subject, name)) {
        QMessageBox::information(this, "成功", "白名单添加成功");
        m_workIdInput->clear();
        m_deptInput->clear();
        m_subjectInput->clear();
        m_nameInput->clear();
        loadWhitelist();
    } else {
        QMessageBox::warning(this, "失败", "添加失败，请检查数据库连接");
    }
}

void TeacherManageDialog::onDeleteWhitelist()
{
    int row = m_whitelistTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的白名单条目");
        return;
    }

    QTableWidgetItem *workIdItem = m_whitelistTable->item(row, 1);
    QTableWidgetItem *nameItem = m_whitelistTable->item(row, 2);
    if (!workIdItem || !nameItem) return;

    QString workId = workIdItem->text();
    QString name = nameItem->text();

    if (QMessageBox::question(this, "确认删除",
        QString("确定将「%1 (工号:%2)」从白名单移除吗？\n"
                "已通过该白名单注册的教师不受影响。").arg(name).arg(workId))
        == QMessageBox::Yes) {
        DaoUser dao;
        if (dao.removeFromWhitelist(workId)) {
            QMessageBox::information(this, "成功", "已从白名单移除");
            loadWhitelist();
        } else {
            QMessageBox::warning(this, "失败", "删除失败，请重试");
        }
    }
}
