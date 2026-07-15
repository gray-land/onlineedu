#include "homework_manage_dialog.h"
#include "ui_homework_manage_dialog.h"
#include "homework_manager_service.h"
#include "homework_create_dialog.h"
#include "homework_detail_dialog.h"
#include "homework_correct_dialog.h"
#include "font_awesome.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QHeaderView>
#include <QPushButton>
#include <QPainter>
#include <QHBoxLayout>
#include <QStyle>

// ── Font Awesome 图标渲染辅助 ──
static QPixmap renderFaPixmap(const QString& iconName, int size, const QColor& color) {
    FontAwesome& fa = FontAwesome::instance();
    QString ch = fa.icon(iconName);
    if (ch.isEmpty()) return QPixmap();
    QFont faFont = fa.font(size);
    QFontMetrics fm(faFont);
    int w = fm.horizontalAdvance(ch) + 4;
    int h = fm.height() + 2;
    QPixmap pix(w, h);
    pix.fill(Qt::transparent);
    QPainter painter(&pix);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(color);
    painter.setFont(faFont);
    painter.drawText(pix.rect(), Qt::AlignCenter, ch);
    return pix;
}

static void setFaIcon(QPushButton* btn, const QString& iconName, int size, const QColor& color, const QString& text) {
    QPixmap pix = renderFaPixmap(iconName, size, color);
    btn->setIcon(QIcon(pix));
    btn->setIconSize(QSize(size + 2, size + 2));
    btn->setText(text);
    btn->setLayoutDirection(Qt::LeftToRight);
}

HomeworkManageDialog::HomeworkManageDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkManageDialog),
    m_teaId(0),
    m_currentStatus(-1) {
    ui->setupUi(this);

    // 新 8 列表头
    QStringList headers = {"作业标题", "所属课程", "截止时间", "允许迟交", "批改模式", "发布状态", "提交统计", "操作"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);
    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->homeworkTable->setAlternatingRowColors(true);
    ui->homeworkTable->verticalHeader()->setVisible(false);
    ui->homeworkTable->verticalHeader()->setDefaultSectionSize(38);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Fixed);
    ui->homeworkTable->setColumnWidth(7, 110);
    ui->homeworkTable->setShowGrid(false);

    // 为工具栏按钮添加 FA 图标和样式
    setupToolbarIcons();

    // 标签按钮样式
    ui->allBtn->setObjectName("tab_active");
    ui->publishedBtn->setObjectName("tab_normal");
    ui->withdrawnBtn->setObjectName("tab_normal");
}

HomeworkManageDialog::~HomeworkManageDialog() {
    delete ui;
}

void HomeworkManageDialog::setupToolbarIcons() {
    // 作业操作组
    ui->createBtn->setObjectName("btn_outline");
    setFaIcon(ui->createBtn, "plus", 12, QColor("#3B82F6"), "新建作业");
    ui->publishBtn->setObjectName("btn_outline");
    setFaIcon(ui->publishBtn, "send", 12, QColor("#3B82F6"), "发布作业");
    ui->editBtn->setObjectName("btn_outline");
    setFaIcon(ui->editBtn, "pen-to-square", 12, QColor("#3B82F6"), "编辑修改");
    ui->withdrawBtn->setObjectName("btn_outline");
    setFaIcon(ui->withdrawBtn, "undo", 12, QColor("#3B82F6"), "撤回作业");

    // 批阅管理组
    ui->viewDetailBtn->setObjectName("btn_outline");
    setFaIcon(ui->viewDetailBtn, "search", 12, QColor("#3B82F6"), "查看详情");
    ui->correctBtn->setObjectName("btn_outline");
    setFaIcon(ui->correctBtn, "clipboard-check", 12, QColor("#3B82F6"), "进入批改");
    ui->exportListBtn->setObjectName("btn_outline");
    setFaIcon(ui->exportListBtn, "file-export", 12, QColor("#3B82F6"), "导出名单");
    ui->batchRemindBtn->setObjectName("btn_outline");
    setFaIcon(ui->batchRemindBtn, "bell", 12, QColor("#3B82F6"), "批量提醒");

    // 刷新
    ui->refreshBtn->setObjectName("btn_outline");
    setFaIcon(ui->refreshBtn, "sync", 12, QColor("#3B82F6"), "刷新");
}

void HomeworkManageDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
    loadHomeworkList();
}

void HomeworkManageDialog::loadHomeworkList() {
    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getTeacherHomeworkList(m_teaId);

    for (const HomeworkInfo& hw : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        // 列0: 作业标题（hw_id 存 UserRole）
        QTableWidgetItem* titleItem = new QTableWidgetItem(hw.hw_title);
        titleItem->setData(Qt::UserRole, hw.hw_id);
        ui->homeworkTable->setItem(row, 0, titleItem);

        // 列1: 所属课程
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));

        // 列2: 截止时间
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.deadline));

        // 列3: 允许迟交
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.allow_late == 1 ? "是" : "否"));

        // 列4: 批改模式
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(hw.correct_type == 0 ? "手动批改" : "系统归档"));

        // 列5: 发布状态
        QTableWidgetItem* statusItem;
        if (hw.is_cancel == 1) {
            statusItem = new QTableWidgetItem("已撤回");
            statusItem->setForeground(QBrush(QColor("#F44336")));
        } else if (hw.status == 1) {
            statusItem = new QTableWidgetItem("已发布");
            statusItem->setForeground(QBrush(QColor("#10B981")));
        } else {
            statusItem = new QTableWidgetItem("草稿");
            statusItem->setForeground(QBrush(QColor("#FF9800")));
        }
        ui->homeworkTable->setItem(row, 5, statusItem);

        // 列6: 提交统计
        int submitCount = service.getSubmitCount(hw.hw_id);
        int unsubmittedCount = service.getUnsubmittedCount(hw.hw_id);
        int totalCount = submitCount + unsubmittedCount;
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(QString("%1 / %2").arg(submitCount).arg(totalCount)));

        // 列7: 操作 — 圆角"进入批改"按钮
        QPushButton* correctBtn = new QPushButton();
        setFaIcon(correctBtn, "clipboard-check", 11, QColor("#3B82F6"), "进入批改");
        correctBtn->setObjectName("btn_outline");
        correctBtn->setCursor(Qt::PointingHandCursor);
        correctBtn->setFixedHeight(28);
        correctBtn->setStyleSheet("min-height: 0px; padding: 2px 8px;");
        connect(correctBtn, &QPushButton::clicked, this, [this, hwId = hw.hw_id]() {
            HomeworkCorrectDialog dialog(this);
            dialog.setTeacherId(m_teaId);
            dialog.setHomeworkId(hwId);
            dialog.exec();
            loadHomeworkList();
        });
        ui->homeworkTable->setCellWidget(row, 7, correctBtn);
    }

    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Fixed);
}

void HomeworkManageDialog::on_createBtn_clicked() {
    HomeworkCreateDialog dialog(this);
    dialog.setTeacherId(m_teaId);
    if (dialog.exec() == QDialog::Accepted) {
        loadHomeworkList();
    }
}

void HomeworkManageDialog::on_publishBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要发布的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();
    QString title = ui->homeworkTable->item(row, 0)->text();
    QString statusText = ui->homeworkTable->item(row, 5)->text();

    if (statusText.contains("已撤回")) {
        QMessageBox::warning(this, "提示", "已撤回的作业无法发布");
        return;
    }

    if (statusText.contains("已发布")) {
        QMessageBox::warning(this, "提示", "该作业已经发布");
        return;
    }

    HomeworkManagerService service;
    if (service.publishHomework(hwId)) {
        QMessageBox::information(this, "成功", QString("作业「%1」已发布").arg(title));
        loadHomeworkList();
    } else {
        QMessageBox::warning(this, "失败", "发布失败");
    }
}

void HomeworkManageDialog::on_editBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();
    QString statusText = ui->homeworkTable->item(row, 5)->text();

    if (statusText.contains("已撤回")) {
        QMessageBox::warning(this, "提示", "已撤回的作业无法编辑");
        return;
    }

    HomeworkCreateDialog dialog(this);
    dialog.setTeacherId(m_teaId);
    dialog.setEditMode(hwId);
    if (dialog.exec() == QDialog::Accepted) {
        loadHomeworkList();
    }
}

void HomeworkManageDialog::on_withdrawBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要撤回的作业");
        return;
    }

    int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();
    QString title = ui->homeworkTable->item(row, 0)->text();
    QString statusText = ui->homeworkTable->item(row, 5)->text();

    if (statusText.contains("已撤回")) {
        QMessageBox::warning(this, "提示", "该作业已经撤回");
        return;
    }

    if (QMessageBox::question(this, "确认撤回", QString("确定要撤回作业「%1」吗？撤回后学生端将无法提交").arg(title)) == QMessageBox::Yes) {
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

    int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();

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

    int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();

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

    int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();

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

    int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();
    QString title = ui->homeworkTable->item(row, 0)->text();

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
    ui->allBtn->setObjectName("tab_active");
    ui->publishedBtn->setObjectName("tab_normal");
    ui->withdrawnBtn->setObjectName("tab_normal");
    // 强制刷新样式
    ui->allBtn->style()->unpolish(ui->allBtn);
    ui->allBtn->style()->polish(ui->allBtn);
    ui->publishedBtn->style()->unpolish(ui->publishedBtn);
    ui->publishedBtn->style()->polish(ui->publishedBtn);
    ui->withdrawnBtn->style()->unpolish(ui->withdrawnBtn);
    ui->withdrawnBtn->style()->polish(ui->withdrawnBtn);
    loadHomeworkList();
}

void HomeworkManageDialog::on_publishedBtn_clicked() {
    m_currentStatus = 1;
    ui->allBtn->setObjectName("tab_normal");
    ui->publishedBtn->setObjectName("tab_active");
    ui->withdrawnBtn->setObjectName("tab_normal");
    ui->allBtn->style()->unpolish(ui->allBtn);
    ui->allBtn->style()->polish(ui->allBtn);
    ui->publishedBtn->style()->unpolish(ui->publishedBtn);
    ui->publishedBtn->style()->polish(ui->publishedBtn);
    ui->withdrawnBtn->style()->unpolish(ui->withdrawnBtn);
    ui->withdrawnBtn->style()->polish(ui->withdrawnBtn);

    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getActiveHomeworkByTeacher(m_teaId);

    for (const HomeworkInfo& hw : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        QTableWidgetItem* titleItem = new QTableWidgetItem(hw.hw_title);
        titleItem->setData(Qt::UserRole, hw.hw_id);
        ui->homeworkTable->setItem(row, 0, titleItem);
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.allow_late == 1 ? "是" : "否"));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(hw.correct_type == 0 ? "手动批改" : "系统归档"));

        QTableWidgetItem* statusItem = new QTableWidgetItem("已发布");
        statusItem->setForeground(QBrush(QColor("#10B981")));
        ui->homeworkTable->setItem(row, 5, statusItem);

        int submitCount = service.getSubmitCount(hw.hw_id);
        int unsubmittedCount = service.getUnsubmittedCount(hw.hw_id);
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(QString("%1 / %2").arg(submitCount).arg(submitCount + unsubmittedCount)));

        QPushButton* correctBtn = new QPushButton();
        setFaIcon(correctBtn, "clipboard-check", 11, QColor("#3B82F6"), "进入批改");
        correctBtn->setObjectName("btn_outline");
        correctBtn->setCursor(Qt::PointingHandCursor);
        correctBtn->setFixedHeight(28);
        correctBtn->setStyleSheet("min-height: 0px; padding: 2px 8px;");
        connect(correctBtn, &QPushButton::clicked, this, [this, hwId = hw.hw_id]() {
            HomeworkCorrectDialog dialog(this);
            dialog.setTeacherId(m_teaId);
            dialog.setHomeworkId(hwId);
            dialog.exec();
            loadHomeworkList();
        });
        ui->homeworkTable->setCellWidget(row, 7, correctBtn);
    }
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Fixed);
}

void HomeworkManageDialog::on_withdrawnBtn_clicked() {
    m_currentStatus = 2;
    ui->allBtn->setObjectName("tab_normal");
    ui->publishedBtn->setObjectName("tab_normal");
    ui->withdrawnBtn->setObjectName("tab_active");
    ui->allBtn->style()->unpolish(ui->allBtn);
    ui->allBtn->style()->polish(ui->allBtn);
    ui->publishedBtn->style()->unpolish(ui->publishedBtn);
    ui->publishedBtn->style()->polish(ui->publishedBtn);
    ui->withdrawnBtn->style()->unpolish(ui->withdrawnBtn);
    ui->withdrawnBtn->style()->polish(ui->withdrawnBtn);

    ui->homeworkTable->setRowCount(0);
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getTeacherHomeworkList(m_teaId);

    for (const HomeworkInfo& hw : list) {
        if (hw.is_cancel != 1) continue;

        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        QTableWidgetItem* titleItem = new QTableWidgetItem(hw.hw_title);
        titleItem->setData(Qt::UserRole, hw.hw_id);
        ui->homeworkTable->setItem(row, 0, titleItem);
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.allow_late == 1 ? "是" : "否"));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(hw.correct_type == 0 ? "手动批改" : "系统归档"));

        QTableWidgetItem* statusItem = new QTableWidgetItem("已撤回");
        statusItem->setForeground(QBrush(QColor("#F44336")));
        ui->homeworkTable->setItem(row, 5, statusItem);

        int submitCount = service.getSubmitCount(hw.hw_id);
        int unsubmittedCount = service.getUnsubmittedCount(hw.hw_id);
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(QString("%1 / %2").arg(submitCount).arg(submitCount + unsubmittedCount)));

        QPushButton* correctBtn = new QPushButton();
        setFaIcon(correctBtn, "clipboard-check", 11, QColor("#3B82F6"), "进入批改");
        correctBtn->setObjectName("btn_outline");
        correctBtn->setCursor(Qt::PointingHandCursor);
        correctBtn->setFixedHeight(28);
        correctBtn->setStyleSheet("min-height: 0px; padding: 2px 8px;");
        connect(correctBtn, &QPushButton::clicked, this, [this, hwId = hw.hw_id]() {
            HomeworkCorrectDialog dialog(this);
            dialog.setTeacherId(m_teaId);
            dialog.setHomeworkId(hwId);
            dialog.exec();
            loadHomeworkList();
        });
        ui->homeworkTable->setCellWidget(row, 7, correctBtn);
    }
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Fixed);
}

void HomeworkManageDialog::on_refreshBtn_clicked() {
    loadHomeworkList();
}
