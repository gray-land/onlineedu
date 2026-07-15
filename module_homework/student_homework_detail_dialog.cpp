#include "student_homework_detail_dialog.h"
#include "ui_student_homework_detail_dialog.h"
#include "db_manager.h"
#include "homework_manager_service.h"
#include "dao_homework.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QTimer>
#include <QDateTime>
#include <QSettings>
#include <QUrl>
#include <QDir>
#include <QFileInfo>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QDesktopServices>

StudentHomeworkDetailDialog::StudentHomeworkDetailDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::StudentHomeworkDetailDialog),
      m_stuId(0), m_hasSubmitted(false), m_isLate(false), m_reminderShown(false),
      m_countdownTimer(new QTimer(this)), m_viewMode(HomeworkViewMode::NewSubmit) {
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    m_countdownTimer->start(1000);
    connect(m_countdownTimer, &QTimer::timeout, this, &StudentHomeworkDetailDialog::updateCountdown);
    connect(ui->textEdit, &QTextEdit::textChanged, this, &StudentHomeworkDetailDialog::saveLocalDraft);

    ui->correctionGroup->setVisible(false);
    ui->versionCombo->setVisible(false);
}

StudentHomeworkDetailDialog::~StudentHomeworkDetailDialog() {
    delete ui;
}

void StudentHomeworkDetailDialog::setHomeworkInfo(const HomeworkInfo& hw, int stuId) {
    m_homework = hw;
    m_stuId = stuId;
    m_localCacheKey = QString("homework_draft_%1_%2").arg(hw.hw_id).arg(stuId);

    ui->hwTitleLabel->setText(hw.hw_title);
    ui->courseNameLabel->setText(hw.course_name);
    ui->deadlineValueLabel->setText(hw.deadline);
    ui->allowLateValueLabel->setText(hw.allow_late == 1 ? "允许" : "不允许");
    ui->gradeModeValueLabel->setText(hw.correct_type == 0 ? "手动批改" : "系统归档");
    ui->contentTextEdit->setPlainText(hw.hw_content);

    loadTeacherAttachments();
    loadLocalDraft();
    checkDeadlineStatus();
    updateSubmitButtonState();
    loadVersionHistory();
}

void StudentHomeworkDetailDialog::setSubmissionInfo(const HomeworkSubmitInfo& submission) {
    m_submission = submission;
    m_hasSubmitted = true;
    m_isLate = submission.is_late == 1;

    if (!submission.content.isEmpty()) {
        ui->textEdit->setPlainText(submission.content);
    }

    loadSubmissionFiles();
}

void StudentHomeworkDetailDialog::setViewMode(HomeworkViewMode mode) {
    m_viewMode = mode;

    switch (mode) {
    case HomeworkViewMode::NewSubmit:
        ui->answerGroup->setVisible(true);
        ui->correctionGroup->setVisible(false);
        ui->submitBtn->setVisible(true);
        ui->resubmitBtn->setVisible(false);
        ui->textEdit->setReadOnly(false);
        ui->versionCombo->setVisible(false);
        break;
    case HomeworkViewMode::Resubmit:
        ui->answerGroup->setVisible(true);
        ui->correctionGroup->setVisible(false);
        ui->submitBtn->setVisible(false);
        ui->resubmitBtn->setVisible(true);
        ui->textEdit->setReadOnly(false);
        ui->versionCombo->setVisible(true);
        break;
    case HomeworkViewMode::ViewCorrected:
        ui->answerGroup->setVisible(false);
        ui->correctionGroup->setVisible(true);
        ui->submitBtn->setVisible(false);
        ui->resubmitBtn->setVisible(false);
        ui->textEdit->setReadOnly(true);
        ui->versionCombo->setVisible(true);
        break;
    }
}

void StudentHomeworkDetailDialog::loadTeacherAttachments() {
    ui->teacherFileList->clear();
    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getHomeworkFiles(m_homework.hw_id);
    for (const HomeworkFileInfo& file : files) {
        if (file.is_correction == 0) {
            ui->teacherFileList->addItem(QString("%1 (%2)").arg(file.file_name).arg(formatFileSize(file.file_size)));
        }
    }
}

void StudentHomeworkDetailDialog::loadSubmissionFiles() {
    ui->fileList->clear();
    if (m_submission.submit_id > 0) {
        HomeworkManagerService service;
        QList<HomeworkFileInfo> files = service.getSubmitFiles(m_submission.submit_id);
        for (const HomeworkFileInfo& file : files) {
            ui->fileList->addItem(QString("%1 (%2)").arg(file.file_name).arg(formatFileSize(file.file_size)));
        }
    }
}

void StudentHomeworkDetailDialog::loadCorrectionFiles() {
    ui->correctionFileList->clear();
    if (m_submission.submit_id > 0) {
        HomeworkManagerService service;
        QList<HomeworkFileInfo> files = service.getCorrectionFiles(m_submission.submit_id);
        for (const HomeworkFileInfo& file : files) {
            ui->correctionFileList->addItem(QString("%1 (%2)").arg(file.file_name).arg(formatFileSize(file.file_size)));
        }
    }
}

void StudentHomeworkDetailDialog::loadLocalDraft() {
    QSettings settings("OnlineEduPlatform", "Homework");
    QString draft = settings.value(m_localCacheKey).toString();
    if (!draft.isEmpty()) {
        ui->textEdit->setPlainText(draft);
    }
}

void StudentHomeworkDetailDialog::saveLocalDraft() {
    QSettings settings("OnlineEduPlatform", "Homework");
    settings.setValue(m_localCacheKey, ui->textEdit->toPlainText());
}

QDateTime StudentHomeworkDetailDialog::parseDeadline(const QString& deadlineStr) {
    QString str = deadlineStr.trimmed();
    
    QStringList formats = {
        "yyyy-MM-dd HH:mm:ss",
        "yyyy-MM-dd hh:mm:ss",
        "yyyy-MM-ddTHH:mm:ss",
        "yyyy-MM-ddTHH:mm:ss.zzz",
        "yyyy/MM/dd HH:mm:ss",
        "yyyy-MM-dd HH:mm",
        "yyyy-MM-dd"
    };
    
    for (const QString& fmt : formats) {
        QDateTime dt = QDateTime::fromString(str, fmt);
        if (dt.isValid()) {
            if (fmt == "yyyy-MM-dd") {
                dt = dt.addDays(1).addSecs(-1);
            }
            return dt;
        }
    }
    
    return QDateTime();
}

void StudentHomeworkDetailDialog::checkDeadlineStatus() {
    QDateTime now = QDateTime::currentDateTime();
    QDateTime deadline = parseDeadline(m_homework.deadline);

    if (!deadline.isValid()) {
        ui->statusLabel->setText("⚠ 截止时间格式错误");
        ui->submitBtn->setEnabled(true);
        ui->resubmitBtn->setEnabled(true);
        return;
    }

    if (now > deadline) {
        m_isLate = true;
        if (m_homework.allow_late != 1) {
            ui->statusLabel->setText("⚠ 作业已截止，教师未开启迟交，无法提交");
            ui->submitBtn->setEnabled(false);
            ui->resubmitBtn->setEnabled(false);
        } else {
            ui->statusLabel->setText("⚠ 作业已截止，但教师允许迟交，提交将标记为迟交");
        }
    } else {
        qint64 secondsLeft = now.secsTo(deadline);
        if (secondsLeft <= 1800 && secondsLeft > 0) {
            ui->statusLabel->setText("⏰ 距离截止时间不足30分钟，请尽快提交！");
        } else {
            ui->statusLabel->setText("");
        }
    }
}

void StudentHomeworkDetailDialog::updateSubmitButtonState() {
    if (m_viewMode == HomeworkViewMode::NewSubmit || m_viewMode == HomeworkViewMode::Resubmit) {
        QDateTime now = QDateTime::currentDateTime();
        QDateTime deadline = parseDeadline(m_homework.deadline);
        
        if (!deadline.isValid()) {
            ui->submitBtn->setEnabled(true);
            ui->resubmitBtn->setEnabled(true);
            return;
        }
        
        if (now > deadline && m_homework.allow_late != 1) {
            ui->submitBtn->setEnabled(false);
            ui->resubmitBtn->setEnabled(false);
        } else {
            ui->submitBtn->setEnabled(true);
            ui->resubmitBtn->setEnabled(true);
        }
    }
}

void StudentHomeworkDetailDialog::updateCountdown() {
    QDateTime now = QDateTime::currentDateTime();
    QDateTime deadline = parseDeadline(m_homework.deadline);

    if (!deadline.isValid()) {
        ui->countdownValueLabel->setText("未知");
        return;
    }

    if (now >= deadline) {
        ui->countdownValueLabel->setText("已截止");
        ui->countdownValueLabel->setStyleSheet("color: red; font-weight: bold;");
        checkDeadlineStatus();
        return;
    }

    qint64 secondsLeft = now.secsTo(deadline);

    int days = secondsLeft / 86400;
    int hours = (secondsLeft % 86400) / 3600;
    int minutes = (secondsLeft % 3600) / 60;
    int seconds = secondsLeft % 60;

    QString countdownText;
    if (days > 0) {
        countdownText = QString("%1天 %2时 %3分 %4秒").arg(days).arg(hours).arg(minutes).arg(seconds);
    } else if (hours > 0) {
        countdownText = QString("%1时 %2分 %3秒").arg(hours).arg(minutes).arg(seconds);
    } else if (minutes > 0) {
        countdownText = QString("%1分 %2秒").arg(minutes).arg(seconds);
    } else {
        countdownText = QString("%1秒").arg(seconds);
    }

    ui->countdownValueLabel->setText(countdownText);

    if (secondsLeft <= 1800) {
        ui->countdownValueLabel->setStyleSheet("color: red; font-weight: bold; font-size: 14px;");
        if (!m_reminderShown && secondsLeft <= 1800 && secondsLeft > 1795) {
            QMessageBox::warning(this, "⏰ 截止提醒", QString("作业「%1」距离截止时间不足30分钟，请尽快提交！").arg(m_homework.hw_title));
            m_reminderShown = true;
        }
    } else {
        ui->countdownValueLabel->setStyleSheet("color: green; font-weight: bold; font-size: 14px;");
    }
}

void StudentHomeworkDetailDialog::on_addFileBtn_clicked() {
    QStringList files = QFileDialog::getOpenFileNames(this, "选择提交文件", QDir::homePath(),
        "所有文件 (*.*);;Word文档 (*.doc *.docx);;图片 (*.jpg *.jpeg *.png);;PDF文件 (*.pdf);;压缩文件 (*.zip *.rar)");
    for (const QString& file : files) {
        if (isValidFile(file)) {
            m_pendingFiles.append(file);
            QFileInfo fileInfo(file);
            ui->fileList->addItem(QString("%1 (%2)").arg(fileInfo.fileName()).arg(formatFileSize(fileInfo.size())));
        }
    }
}

void StudentHomeworkDetailDialog::on_removeFileBtn_clicked() {
    QListWidgetItem* item = ui->fileList->currentItem();
    if (item) {
        int row = ui->fileList->row(item);
        m_pendingFiles.removeAt(row);
        delete item;
    }
}

void StudentHomeworkDetailDialog::on_downloadFileBtn_clicked() {
    QListWidgetItem* item = ui->teacherFileList->currentItem();
    if (!item) {
        QMessageBox::warning(this, "提示", "请先选择要下载的文件");
        return;
    }

    QString fileName = item->text().split(" ").first();
    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getHomeworkFiles(m_homework.hw_id);
    QString filePath;
    for (const HomeworkFileInfo& f : files) {
        if (f.file_name == fileName && f.is_correction == 0) {
            filePath = f.file_path;
            break;
        }
    }

    if (filePath.isEmpty()) {
        QMessageBox::warning(this, "错误", "找不到文件路径");
        return;
    }

    QString savePath = QFileDialog::getSaveFileName(this, "保存文件", QDir::homePath() + "/" + fileName, "*.*");
    if (!savePath.isEmpty()) {
        QFile sourceFile(filePath);
        if (sourceFile.copy(savePath)) {
            QMessageBox::information(this, "成功", "文件下载成功");
        } else {
            QMessageBox::warning(this, "错误", "文件下载失败");
        }
    }
}

void StudentHomeworkDetailDialog::on_downloadCorrectionFileBtn_clicked() {
    QListWidgetItem* item = ui->correctionFileList->currentItem();
    if (!item) {
        QMessageBox::warning(this, "提示", "请先选择要下载的文件");
        return;
    }

    QString fileName = item->text().split(" ").first();
    HomeworkManagerService service;
    QList<HomeworkFileInfo> files = service.getCorrectionFiles(m_submission.submit_id);
    QString filePath;
    for (const HomeworkFileInfo& f : files) {
        if (f.file_name == fileName) {
            filePath = f.file_path;
            break;
        }
    }

    if (filePath.isEmpty()) {
        QMessageBox::warning(this, "错误", "找不到文件路径");
        return;
    }

    QString savePath = QFileDialog::getSaveFileName(this, "保存文件", QDir::homePath() + "/" + fileName, "*.*");
    if (!savePath.isEmpty()) {
        QFile sourceFile(filePath);
        if (sourceFile.copy(savePath)) {
            QMessageBox::information(this, "成功", "文件下载成功");
        } else {
            QMessageBox::warning(this, "错误", "文件下载失败");
        }
    }
}

void StudentHomeworkDetailDialog::on_fileList_itemDoubleClicked(QListWidgetItem *item) {
    QString fileName = item->text().split(" ").first();
    QString filePath;
    for (const QString& f : m_pendingFiles) {
        if (f.endsWith(fileName)) {
            filePath = f;
            break;
        }
    }
    if (!filePath.isEmpty()) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
    }
}

void StudentHomeworkDetailDialog::on_submitBtn_clicked() {
    if (submitHomework(false)) {
        QSettings settings("OnlineEduPlatform", "Homework");
        settings.remove(m_localCacheKey);
        accept();
    }
}

void StudentHomeworkDetailDialog::on_resubmitBtn_clicked() {
    if (submitHomework(true)) {
        QSettings settings("OnlineEduPlatform", "Homework");
        settings.remove(m_localCacheKey);
        accept();
    }
}

void StudentHomeworkDetailDialog::on_retrySubmitBtn_clicked() {
    on_submitBtn_clicked();
}

void StudentHomeworkDetailDialog::on_textEdit_textChanged() {
    saveLocalDraft();
}

void StudentHomeworkDetailDialog::on_versionCombo_currentIndexChanged(int index) {
    if (index >= 0 && index < m_versionHistory.size()) {
        applyVersion(m_versionHistory[index]);
    }
}

bool StudentHomeworkDetailDialog::submitHomework(bool isResubmit) {
    QString content = ui->textEdit->toPlainText();
    if (content.trimmed().isEmpty() && m_pendingFiles.isEmpty()) {
        QMessageBox::warning(this, "提示", "请填写作答内容或上传文件");
        return false;
    }

    QDateTime now = QDateTime::currentDateTime();
    QDateTime deadline = parseDeadline(m_homework.deadline);
    bool isLate = (deadline.isValid() && now > deadline);

    if (isLate && m_homework.allow_late != 1) {
        QMessageBox::warning(this, "提示", "作业已截止，教师未开启迟交，无法提交");
        return false;
    }

    HomeworkManagerService service;
    int version = service.getMaxVersion(m_homework.hw_id, m_stuId) + 1;

    QVariant result = service.submitHomework(m_homework.hw_id, m_stuId, content, version, isLate);

    if (result.isValid() && result.toInt() > 0) {
        int submitId = result.toInt();

        for (const QString& filePath : m_pendingFiles) {
            QFileInfo fileInfo(filePath);
            QString targetPath = QString("uploads/homework/%1_%2").arg(submitId).arg(fileInfo.fileName());
            QDir().mkpath("uploads/homework");
            QFile::copy(filePath, targetPath);

            HomeworkFileInfo file;
            file.hw_id = m_homework.hw_id;
            file.submit_id = submitId;
            file.file_name = fileInfo.fileName();
            file.file_path = targetPath;
            file.file_size = fileInfo.size();
            file.file_type = getFileType(fileInfo.suffix());
            file.uploader_id = m_stuId;
            file.uploader_type = 0;
            file.is_correction = 0;
            DaoHomeworkSubmit dao;
            dao.addSubmitFile(file);
        }

        QMessageBox::information(this, "成功", isResubmit ? "作业重新提交成功" : "作业提交成功");
        return true;
    } else {
        ui->retrySubmitBtn->setVisible(true);
        QMessageBox::warning(this, "错误", "作业提交失败，请检查网络连接或点击重试");
        return false;
    }
}

QString StudentHomeworkDetailDialog::formatFileSize(qint64 size) {
    if (size < 1024) return QString("%1 B").arg(size);
    if (size < 1024 * 1024) return QString("%1 KB").arg(double(size) / 1024, 0, 'f', 1);
    return QString("%1 MB").arg(double(size) / (1024 * 1024), 0, 'f', 1);
}

bool StudentHomeworkDetailDialog::isValidFile(const QString& filePath) {
    QFileInfo fileInfo(filePath);
    if (!fileInfo.exists()) {
        QMessageBox::warning(this, "错误", "文件不存在");
        return false;
    }
    if (fileInfo.size() > 50 * 1024 * 1024) {
        QMessageBox::warning(this, "错误", "单个文件大小不能超过50MB");
        return false;
    }
    QStringList allowedExtensions = {"doc", "docx", "jpg", "jpeg", "png", "pdf", "zip", "rar"};
    QString ext = fileInfo.suffix().toLower();
    if (!allowedExtensions.contains(ext)) {
        QMessageBox::warning(this, "错误", QString("文件格式不支持：%1，仅支持Word/PNG/JPG/PDF/ZIP/RAR").arg(fileInfo.fileName()));
        return false;
    }
    return true;
}

QString StudentHomeworkDetailDialog::getFileType(const QString& extension) {
    QString ext = extension.toLower();
    if (ext == "doc" || ext == "docx") return "Word文档";
    if (ext == "pdf") return "PDF文档";
    if (ext == "jpg" || ext == "jpeg" || ext == "png") return "图片";
    if (ext == "zip" || ext == "rar") return "压缩包";
    return "其他文件";
}

void StudentHomeworkDetailDialog::loadVersionHistory() {
    m_versionHistory.clear();
    ui->versionCombo->clear();

    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> submits = service.getSubmissionsByHomeworkAndStudent(m_homework.hw_id, m_stuId);

    for (const HomeworkSubmitInfo& submit : submits) {
        m_versionHistory.append(submit);
        ui->versionCombo->addItem(QString("版本 %1 (%2)").arg(submit.version).arg(submit.submit_time));
    }

    if (m_viewMode == HomeworkViewMode::ViewCorrected && !m_versionHistory.isEmpty()) {
        applyVersion(m_versionHistory.first());
    }
}

void StudentHomeworkDetailDialog::applyVersion(const HomeworkSubmitInfo& version) {
    ui->textEdit->setPlainText(version.content);
    ui->scoreValueLabel->setText(version.score > 0 ? QString::number(version.score) : "-");
    ui->levelValueLabel->setText(version.level.isEmpty() ? "-" : version.level);
    ui->commentTextEdit->setPlainText(version.teacher_comment);
    m_submission = version;
    loadCorrectionFiles();
}

void StudentHomeworkDetailDialog::dragEnterEvent(QDragEnterEvent *event) {
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void StudentHomeworkDetailDialog::dropEvent(QDropEvent *event) {
    const QMimeData* mimeData = event->mimeData();
    if (mimeData->hasUrls()) {
        foreach (const QUrl& url, mimeData->urls()) {
            QString filePath = url.toLocalFile();
            if (!filePath.isEmpty() && isValidFile(filePath)) {
                m_pendingFiles.append(filePath);
                QFileInfo fileInfo(filePath);
                ui->fileList->addItem(QString("%1 (%2)").arg(fileInfo.fileName()).arg(formatFileSize(fileInfo.size())));
            }
        }
        event->acceptProposedAction();
    }
}