#include "homework_correct_dialog.h"
#include "ui_homework_correct_dialog.h"
#include "homework_manager_service.h"
#include "dao_user.h"
#include "font_awesome.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QHeaderView>
#include <QListWidget>
#include <QPainter>
#include <QStyle>

// ── Font Awesome 图标渲染辅助 ──
static QPixmap renderFaPixmapCorrect(const QString& iconName, int size, const QColor& color) {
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

static void setFaIconCorrect(QPushButton* btn, const QString& iconName, int size, const QColor& color, const QString& text) {
    QPixmap pix = renderFaPixmapCorrect(iconName, size, color);
    btn->setIcon(QIcon(pix));
    btn->setIconSize(QSize(size + 2, size + 2));
    btn->setText(text);
    btn->setLayoutDirection(Qt::LeftToRight);
}

HomeworkCorrectDialog::HomeworkCorrectDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HomeworkCorrectDialog),
    m_teaId(0),
    m_hwId(0),
    m_parentHwId(0),
    m_currentStatus(-1) {
    ui->setupUi(this);

    ui->homeworkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->homeworkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->homeworkTable->setAlternatingRowColors(true);
    ui->homeworkTable->verticalHeader()->setVisible(false);
    ui->homeworkTable->verticalHeader()->setDefaultSectionSize(34);
    ui->homeworkTable->setShowGrid(false);
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->gradeLevelCombo->addItem("A");
    ui->gradeLevelCombo->addItem("B");
    ui->gradeLevelCombo->addItem("C");
    ui->gradeLevelCombo->addItem("D");

    // 按钮样式和图标
    ui->allBtn->setObjectName("tab_active");
    ui->pendingBtn->setObjectName("tab_normal");
    ui->correctedBtn->setObjectName("tab_normal");
    ui->lateBtn->setObjectName("tab_normal");

    ui->downloadBtn->setObjectName("btn_outline");
    setFaIconCorrect(ui->downloadBtn, "download", 11, QColor("#3B82F6"), "下载选中附件");

    ui->uploadCorrectionBtn->setObjectName("btn_outline");
    setFaIconCorrect(ui->uploadCorrectionBtn, "upload", 11, QColor("#3B82F6"), "上传批注");

    ui->submitBtn->setObjectName("btn_outline");
    setFaIconCorrect(ui->submitBtn, "check", 11, QColor("#3B82F6"), "提交评分");

    ui->batchCorrectBtn->setObjectName("btn_outline");
    setFaIconCorrect(ui->batchCorrectBtn, "clipboard-check", 11, QColor("#3B82F6"), "批量批改");

    ui->closeBtn->setObjectName("btn_outline");
    setFaIconCorrect(ui->closeBtn, "times", 11, QColor("#3B82F6"), "关闭");

    // 设置 splitter 比例：表格 60% : 预览 40%
    ui->mainSplitter->setStretchFactor(0, 3);
    ui->mainSplitter->setStretchFactor(1, 2);

    connect(ui->homeworkTable, &QTableWidget::doubleClicked, this, &HomeworkCorrectDialog::onTableDoubleClicked);
    connect(ui->homeworkTable, &QTableWidget::itemSelectionChanged, this, &HomeworkCorrectDialog::onTableSelectionChanged);
    connect(ui->downloadBtn, &QPushButton::clicked, this, &HomeworkCorrectDialog::on_downloadBtn_clicked);
}

HomeworkCorrectDialog::~HomeworkCorrectDialog() {
    delete ui;
}

void HomeworkCorrectDialog::setTeacherId(int teaId) {
    m_teaId = teaId;
    m_hwId = 0;
    m_parentHwId = 0;
    loadTeacherHomeworkList();
}

void HomeworkCorrectDialog::setHomeworkId(int hwId) {
    m_hwId = hwId;
    m_parentHwId = hwId;
    loadStudentSubmissionList();
}

void HomeworkCorrectDialog::loadTeacherHomeworkList() {
    ui->homeworkTable->setRowCount(0);

    QStringList headers = {"作业ID", "课程", "标题", "截止时间", "待批改数", "已批改数"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);

    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getTeacherHomeworkList(m_teaId);

    for (const HomeworkInfo& hw : list) {
        int submitCount = service.getSubmitCount(hw.hw_id);
        int correctedCount = service.getCorrectedCount(hw.hw_id);

        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(hw.hw_id));
        idItem->setData(Qt::UserRole, hw.hw_id);
        ui->homeworkTable->setItem(row, 0, idItem);
        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(hw.deadline));
        ui->homeworkTable->setItem(row, 4, new QTableWidgetItem(QString::number(submitCount - correctedCount)));
        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(QString::number(correctedCount)));
    }

    setWindowTitle(QString("教师作业列表 - 双击查看学生提交"));
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkCorrectDialog::loadStudentSubmissionList() {
    ui->homeworkTable->setRowCount(0);

    QStringList headers = {"提交ID", "作业标题", "学生姓名", "提交时间", "是否迟交", "版本", "分数", "等级", "评语"};
    ui->homeworkTable->setHorizontalHeaderLabels(headers);

    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> list;

    if (m_currentStatus == 0) {
        list = service.getPendingCorrection(m_parentHwId);
    } else if (m_currentStatus == 1) {
        list = service.getCorrectedSubmits(m_parentHwId);
    } else if (m_currentStatus == 2) {
        list = service.getLateSubmissions(m_parentHwId);
    } else {
        list = service.getStudentSubmitStatus(m_parentHwId);
    }

    DaoUser daoUser;
    for (const HomeworkSubmitInfo& submit : list) {
        int row = ui->homeworkTable->rowCount();
        ui->homeworkTable->insertRow(row);

        // submit_id 存 UserRole
        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(submit.submit_id));
        idItem->setData(Qt::UserRole, submit.submit_id);
        idItem->setData(Qt::UserRole + 1, submit.content); // 文字作答内容
        ui->homeworkTable->setItem(row, 0, idItem);

        ui->homeworkTable->setItem(row, 1, new QTableWidgetItem(submit.hw_title));

        QString stuName = submit.stu_name.isEmpty() ? QString::number(submit.stu_id) : submit.stu_name;
        ui->homeworkTable->setItem(row, 2, new QTableWidgetItem(stuName));
        ui->homeworkTable->setItem(row, 3, new QTableWidgetItem(submit.submit_time));

        QTableWidgetItem* lateItem = new QTableWidgetItem(submit.is_late == 1 ? "迟交" : "正常");
        if (submit.is_late == 1) lateItem->setForeground(QBrush(QColor("#F44336")));
        ui->homeworkTable->setItem(row, 4, lateItem);

        ui->homeworkTable->setItem(row, 5, new QTableWidgetItem(QString::number(submit.version)));
        ui->homeworkTable->setItem(row, 6, new QTableWidgetItem(submit.score > 0 ? QString::number(submit.score) : "未批改"));
        ui->homeworkTable->setItem(row, 7, new QTableWidgetItem(submit.level.isEmpty() ? "-" : submit.level));
        ui->homeworkTable->setItem(row, 8, new QTableWidgetItem(submit.teacher_comment.isEmpty() ? "-" : submit.teacher_comment));
    }

    HomeworkInfo parentHw = service.getHomeworkDetail(m_parentHwId);
    setWindowTitle(QString("作业「%1」的学生提交列表").arg(parentHw.hw_title));
    ui->homeworkTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void HomeworkCorrectDialog::onTableSelectionChanged() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        ui->answerPreview->clear();
        ui->attachmentList->clear();
        return;
    }

    QTableWidgetItem* idItem = ui->homeworkTable->item(row, 0);
    if (!idItem) return;

    // 显示学生文字作答
    QString content = idItem->data(Qt::UserRole + 1).toString();
    if (content.isEmpty()) {
        ui->answerPreview->setPlainText("（该学生未提交文字作答）");
    } else {
        ui->answerPreview->setPlainText(content);
    }

    // 加载附件列表
    int submitId = idItem->data(Qt::UserRole).toInt();
    ui->attachmentList->clear();

    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getSubmitFiles(submitId);

    if (files.isEmpty()) {
        ui->attachmentList->addItem("（无附件）");
    } else {
        for (const HomeworkFileInfo& file : files) {
            QString sizeStr;
            if (file.file_size < 1024) sizeStr = QString("%1 B").arg(file.file_size);
            else if (file.file_size < 1024 * 1024) sizeStr = QString("%1 KB").arg(file.file_size / 1024);
            else sizeStr = QString("%1 MB").arg(file.file_size / (1024 * 1024));

            QString display = QString("%1  (%2, %3)").arg(file.file_name, file.file_type, sizeStr);
            QListWidgetItem* item = new QListWidgetItem(display);
            item->setData(Qt::UserRole, file.file_path);
            item->setData(Qt::UserRole + 1, file.file_name);
            ui->attachmentList->addItem(item);
        }
    }
}

void HomeworkCorrectDialog::onTableDoubleClicked(const QModelIndex& index) {
    if (m_parentHwId == 0) {
        int row = index.row();
        int hwId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();
        m_parentHwId = hwId;
        m_currentStatus = -1;
        loadStudentSubmissionList();
    }
}

void HomeworkCorrectDialog::loadHomeworkList() {
    if (m_parentHwId == 0) {
        loadTeacherHomeworkList();
    } else {
        loadStudentSubmissionList();
    }
}

void HomeworkCorrectDialog::loadHomeworkListByStatus(int status) {
    m_currentStatus = status;
    loadHomeworkList();
}

QString HomeworkCorrectDialog::getGradeModeText(int mode) {
    return mode == 0 ? "手动批改" : "系统归档";
}

void HomeworkCorrectDialog::on_downloadBtn_clicked() {
    QListWidgetItem* item = ui->attachmentList->currentItem();
    if (!item || item->text() == "（无附件）") {
        QMessageBox::warning(this, "提示", "请先选择要下载的附件");
        return;
    }

    QString filePath = item->data(Qt::UserRole).toString();
    QString fileName = item->data(Qt::UserRole + 1).toString();

    if (filePath.isEmpty()) {
        QMessageBox::warning(this, "提示", "文件路径无效");
        return;
    }

    QString savePath = QFileDialog::getSaveFileName(this, "保存附件", fileName, "所有文件 (*.*)");
    if (savePath.isEmpty()) return;

    QFile sourceFile(filePath);
    if (!sourceFile.exists()) {
        QMessageBox::warning(this, "提示", "源文件不存在，可能已被移除");
        return;
    }

    if (sourceFile.copy(savePath)) {
        QMessageBox::information(this, "成功", QString("附件已保存至：%1").arg(savePath));
    } else {
        QMessageBox::warning(this, "失败", "下载失败：" + sourceFile.errorString());
    }
}

void HomeworkCorrectDialog::on_submitBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要批改的作业");
        return;
    }

    int submitId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();
    int score = ui->scoreSpin->value();
    QString scoreLevel = ui->gradeLevelCombo->currentText();
    QString comment = ui->commentEdit->toPlainText().trimmed();

    if (comment.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入评语");
        return;
    }

    HomeworkManagerService service;
    if (service.gradeHomework(submitId, score, comment, scoreLevel)) {
        QMessageBox::information(this, "成功", "评分提交成功");
        loadHomeworkList();
        ui->scoreSpin->setValue(0);
        ui->gradeLevelCombo->setCurrentIndex(0);
        ui->commentEdit->clear();
    } else {
        QMessageBox::warning(this, "失败", "评分提交失败");
    }
}

void HomeworkCorrectDialog::on_closeBtn_clicked() {
    accept();
}

void HomeworkCorrectDialog::on_batchCorrectBtn_clicked() {
    QList<QTableWidgetItem*> selectedItems = ui->homeworkTable->selectedItems();
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择要批量批改的作业");
        return;
    }

    QSet<int> selectedRows;
    for (QTableWidgetItem* item : selectedItems) {
        selectedRows.insert(item->row());
    }

    int score = ui->scoreSpin->value();
    QString scoreLevel = ui->gradeLevelCombo->currentText();
    QString comment = ui->commentEdit->toPlainText().trimmed();

    if (comment.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入评语");
        return;
    }

    if (QMessageBox::question(this, "确认批量批改",
        QString("确定要对选中的%1条作业进行批量批改吗？").arg(selectedRows.size())) == QMessageBox::Yes) {

        HomeworkManagerService service;
        int successCount = 0;
        for (int row : selectedRows) {
            int submitId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();
            if (service.gradeHomework(submitId, score, comment, scoreLevel)) {
                successCount++;
            }
        }

        QMessageBox::information(this, "成功", QString("批量批改完成，成功批改%1条").arg(successCount));
        loadHomeworkList();
        ui->scoreSpin->setValue(0);
        ui->gradeLevelCombo->setCurrentIndex(0);
        ui->commentEdit->clear();
    }
}

void HomeworkCorrectDialog::on_uploadCorrectionBtn_clicked() {
    int row = ui->homeworkTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要上传批注的作业");
        return;
    }

    int submitId = ui->homeworkTable->item(row, 0)->data(Qt::UserRole).toInt();

    QStringList filePaths = QFileDialog::getOpenFileNames(this, "选择批注文件", "",
        "所有文件 (*.*);;图片 (*.jpg *.jpeg *.png);;PDF文件 (*.pdf);;Word文档 (*.doc *.docx)");

    if (filePaths.isEmpty()) return;

    QStringList allowedExtensions = {"doc", "docx", "jpg", "jpeg", "png", "pdf", "zip", "rar"};
    for (const QString& filePath : filePaths) {
        QFileInfo fileInfo(filePath);
        QString ext = fileInfo.suffix().toLower();
        if (!allowedExtensions.contains(ext)) {
            QMessageBox::warning(this, "提示", QString("文件格式不支持：%1").arg(fileInfo.fileName()));
            return;
        }
        if (fileInfo.size() > 50 * 1024 * 1024) {
            QMessageBox::warning(this, "提示", QString("文件大小超过50MB限制：%1").arg(fileInfo.fileName()));
            return;
        }
    }

    HomeworkManagerService service;
    if (service.addCorrectionFiles(submitId, filePaths, m_teaId)) {
        QMessageBox::information(this, "成功", "批注文件上传成功");
    } else {
        QMessageBox::warning(this, "失败", "批注文件上传失败");
    }
}

void HomeworkCorrectDialog::on_allBtn_clicked() {
    m_currentStatus = -1;
    updateTabButtons("allBtn");
    loadHomeworkList();
}

void HomeworkCorrectDialog::on_pendingBtn_clicked() {
    updateTabButtons("pendingBtn");
    loadHomeworkListByStatus(0);
}

void HomeworkCorrectDialog::on_correctedBtn_clicked() {
    updateTabButtons("correctedBtn");
    loadHomeworkListByStatus(1);
}

void HomeworkCorrectDialog::on_lateBtn_clicked() {
    updateTabButtons("lateBtn");
    loadHomeworkListByStatus(2);
}

void HomeworkCorrectDialog::updateTabButtons(const QString& activeBtnName) {
    struct { const char* name; QPushButton* btn; } tabs[] = {
        {"allBtn", ui->allBtn},
        {"pendingBtn", ui->pendingBtn},
        {"correctedBtn", ui->correctedBtn},
        {"lateBtn", ui->lateBtn}
    };
    for (auto& tab : tabs) {
        if (QString(tab.name) == activeBtnName) {
            tab.btn->setObjectName("tab_active");
        } else {
            tab.btn->setObjectName("tab_normal");
        }
        tab.btn->style()->unpolish(tab.btn);
        tab.btn->style()->polish(tab.btn);
    }
}
