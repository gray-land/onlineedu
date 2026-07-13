#include "student_homework_overview_dialog.h"
#include "ui_student_homework_overview_dialog.h"
#include "homework_manager_service.h"
#include "student_homework_detail_dialog.h"
#include "db_manager.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QDateTime>
#include <QSettings>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QHeaderView>

StudentHomeworkOverviewDialog::StudentHomeworkOverviewDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::StudentHomeworkOverviewDialog),
    m_stuId(0),
    m_timer(nullptr) {
    ui->setupUi(this);

    QStringList pendingHeaders = {"作业ID", "课程名称", "作业标题", "截止时间", "剩余时间", "允许迟交"};
    ui->pendingTable->setHorizontalHeaderLabels(pendingHeaders);
    ui->pendingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->pendingTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->pendingTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QStringList submittedHeaders = {"作业ID", "课程名称", "作业标题", "提交时间", "版本", "状态"};
    ui->submittedTable->setHorizontalHeaderLabels(submittedHeaders);
    ui->submittedTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->submittedTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->submittedTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QStringList correctedHeaders = {"作业ID", "课程名称", "作业标题", "提交时间", "分数", "等级", "评语", "批改时间"};
    ui->correctedTable->setHorizontalHeaderLabels(correctedHeaders);
    ui->correctedTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->correctedTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->correctedTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &StudentHomeworkOverviewDialog::updateCountdown);
    m_timer->start(60000);
}

StudentHomeworkOverviewDialog::~StudentHomeworkOverviewDialog() {
    delete ui;
}

void StudentHomeworkOverviewDialog::setStudentId(int stuId) {
    m_stuId = stuId;
    loadPendingHomework();
    loadSubmittedHomework();
    loadCorrectedHomework();
    checkDeadlineWarning();
}

void StudentHomeworkOverviewDialog::loadPendingHomework() {
    ui->pendingTable->setRowCount(0);
    m_pendingList.clear();

    bool dbAvailable = DbManager::getInstance().isConnected();
    if (!dbAvailable) {
        ui->networkStatusLabel->setText("⚠ 网络异常，显示缓存数据");
        ui->networkStatusLabel->setStyleSheet("color: orange;");
    } else {
        ui->networkStatusLabel->setText("✓ 网络正常");
        ui->networkStatusLabel->setStyleSheet("color: green;");
    }

    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getStudentAvailableHomework(m_stuId);

    qDebug() << "[StudentHomework] Query returned" << list.size() << "homeworks for stu_id" << m_stuId;

    QList<HomeworkInfo> pendingList;
    for (const HomeworkInfo& hw : list) {
        QDateTime deadline = QDateTime::fromString(hw.deadline, "yyyy-MM-ddTHH:mm:ss.zzz");
        if (!deadline.isValid()) {
            deadline = QDateTime::fromString(hw.deadline, "yyyy-MM-dd HH:mm:ss");
        }
        if (!deadline.isValid()) {
            deadline = QDateTime::fromString(hw.deadline, "yyyy-MM-dd");
        }
        qDebug() << "[StudentHomework] Deadline parsing:" << hw.deadline << "-> valid:" << deadline.isValid() << "parsed:" << deadline.toString();
        if (deadline.isValid() && QDateTime::currentDateTime() <= deadline) {
            pendingList.append(hw);
        } else {
            qDebug() << "[StudentHomework] Skipping homework" << hw.hw_title << "- deadline invalid or expired";
        }
    }
    qDebug() << "[StudentHomework] Pending list size:" << pendingList.size();

    if (pendingList.isEmpty() && !dbAvailable) {
        QSettings settings("OnlineEduPlatform", "Homework");
        QString cachedData = settings.value(QString("pending_cache_%1").arg(m_stuId)).toString();
        if (!cachedData.isEmpty()) {
            QJsonDocument doc = QJsonDocument::fromJson(cachedData.toUtf8());
            QJsonArray arr = doc.array();
            for (const QJsonValue& val : arr) {
                QJsonObject obj = val.toObject();
                HomeworkInfo hw;
                hw.hw_id = obj["hw_id"].toInt();
                hw.course_id = obj["course_id"].toInt();
                hw.hw_title = obj["hw_title"].toString();
                hw.deadline = obj["deadline"].toString();
                hw.allow_late = obj["allow_late"].toInt();
                pendingList.append(hw);
            }
        }
    } else if (dbAvailable) {
        QJsonArray arr;
        for (const HomeworkInfo& hw : pendingList) {
            QJsonObject obj;
            obj["hw_id"] = hw.hw_id;
            obj["course_id"] = hw.course_id;
            obj["hw_title"] = hw.hw_title;
            obj["deadline"] = hw.deadline;
            obj["allow_late"] = hw.allow_late;
            arr.append(obj);
        }
        QSettings settings("OnlineEduPlatform", "Homework");
        settings.setValue(QString("pending_cache_%1").arg(m_stuId), QJsonDocument(arr).toJson());
    }

    for (const HomeworkInfo& hw : pendingList) {
        m_pendingList.append(hw);
        int row = ui->pendingTable->rowCount();
        ui->pendingTable->insertRow(row);

        ui->pendingTable->setItem(row, 0, new QTableWidgetItem(QString::number(hw.hw_id)));
        ui->pendingTable->setItem(row, 1, new QTableWidgetItem(hw.course_name));
        ui->pendingTable->setItem(row, 2, new QTableWidgetItem(hw.hw_title));
        ui->pendingTable->setItem(row, 3, new QTableWidgetItem(hw.deadline));
        
        QString countdown = calculateCountdown(hw.deadline);
        QTableWidgetItem* countdownItem = new QTableWidgetItem(countdown);
        if (countdown.contains("仅剩") || countdown.contains("不足")) {
            countdownItem->setForeground(Qt::red);
        }
        ui->pendingTable->setItem(row, 4, countdownItem);
        
        ui->pendingTable->setItem(row, 5, new QTableWidgetItem(hw.allow_late == 1 ? "允许" : "不允许"));
    }

    ui->pendingTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void StudentHomeworkOverviewDialog::loadSubmittedHomework() {
    ui->submittedTable->setRowCount(0);
    m_submittedList.clear();

    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> list = service.getStudentSubmittedUncorrected(m_stuId);

    for (const HomeworkSubmitInfo& submit : list) {
        m_submittedList.append(submit);
        int row = ui->submittedTable->rowCount();
        ui->submittedTable->insertRow(row);

        ui->submittedTable->setItem(row, 0, new QTableWidgetItem(QString::number(submit.homework_id)));
        ui->submittedTable->setItem(row, 1, new QTableWidgetItem(submit.course_name));
        ui->submittedTable->setItem(row, 2, new QTableWidgetItem(submit.hw_title));
        ui->submittedTable->setItem(row, 3, new QTableWidgetItem(submit.submit_time));
        ui->submittedTable->setItem(row, 4, new QTableWidgetItem(QString::number(submit.version)));

        QString statusText = submit.is_late == 1 ? "<span style='color:red'>迟交</span>" : "已提交待批改";
        ui->submittedTable->setItem(row, 5, new QTableWidgetItem(statusText));
    }

    ui->submittedTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void StudentHomeworkOverviewDialog::loadCorrectedHomework() {
    ui->correctedTable->setRowCount(0);
    m_correctedList.clear();

    HomeworkManagerService service;
    QList<HomeworkSubmitInfo> list = service.getStudentCorrected(m_stuId);

    for (const HomeworkSubmitInfo& submit : list) {
        m_correctedList.append(submit);
        int row = ui->correctedTable->rowCount();
        ui->correctedTable->insertRow(row);

        ui->correctedTable->setItem(row, 0, new QTableWidgetItem(QString::number(submit.homework_id)));
        ui->correctedTable->setItem(row, 1, new QTableWidgetItem(submit.course_name));
        ui->correctedTable->setItem(row, 2, new QTableWidgetItem(submit.hw_title));
        ui->correctedTable->setItem(row, 3, new QTableWidgetItem(submit.submit_time));
        ui->correctedTable->setItem(row, 4, new QTableWidgetItem(submit.score > 0 ? QString::number(submit.score) : "-"));
        ui->correctedTable->setItem(row, 5, new QTableWidgetItem(submit.level.isEmpty() ? "-" : submit.level));
        ui->correctedTable->setItem(row, 6, new QTableWidgetItem(submit.teacher_comment.isEmpty() ? "-" : submit.teacher_comment));
        ui->correctedTable->setItem(row, 7, new QTableWidgetItem(submit.correct_time));
    }

    ui->correctedTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

QDateTime StudentHomeworkOverviewDialog::parseDeadline(const QString& deadlineStr) {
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

QString StudentHomeworkOverviewDialog::calculateCountdown(const QString& deadlineStr) {
    QDateTime deadline = parseDeadline(deadlineStr);
    if (!deadline.isValid()) {
        return "未知";
    }

    QDateTime now = QDateTime::currentDateTime();
    qint64 seconds = now.secsTo(deadline);

    if (seconds <= 0) {
        return "已截止";
    }

    if (seconds < 30 * 60) {
        int minutes = seconds / 60;
        int secs = seconds % 60;
        return QString("仅剩 %1分%2秒").arg(minutes).arg(secs, 2, 10, QChar('0'));
    }

    if (seconds < 60 * 60) {
        return QString("剩余 %1分钟").arg(seconds / 60);
    }

    if (seconds < 24 * 60 * 60) {
        int hours = seconds / (60 * 60);
        int minutes = (seconds % (60 * 60)) / 60;
        return QString("剩余 %1小时%2分钟").arg(hours).arg(minutes);
    }

    int days = seconds / (24 * 60 * 60);
    int hours = (seconds % (24 * 60 * 60)) / (60 * 60);
    return QString("剩余 %1天%2小时").arg(days).arg(hours);
}

void StudentHomeworkOverviewDialog::checkDeadlineWarning() {
    HomeworkManagerService service;
    QList<HomeworkInfo> list = service.getStudentAvailableHomework(m_stuId);

    for (const HomeworkInfo& hw : list) {
        QDateTime deadline = parseDeadline(hw.deadline);
        if (!deadline.isValid()) {
            continue;
        }

        QDateTime now = QDateTime::currentDateTime();
        qint64 seconds = now.secsTo(deadline);

        if (seconds > 0 && seconds <= 30 * 60) {
            QMessageBox::warning(this, "作业截止提醒",
                QString("作业「%1」距离截止时间仅剩 %2 分钟，请尽快提交！")
                .arg(hw.hw_title).arg(seconds / 60));
        }
    }
}

void StudentHomeworkOverviewDialog::updateCountdown() {
    if (ui->tabWidget->currentIndex() == 0) {
        loadPendingHomework();
    }
    checkDeadlineWarning();
}

void StudentHomeworkOverviewDialog::on_refreshBtn_clicked() {
    loadPendingHomework();
    loadSubmittedHomework();
    loadCorrectedHomework();
}

void StudentHomeworkOverviewDialog::on_closeBtn_clicked() {
    accept();
}

void StudentHomeworkOverviewDialog::on_viewDetailBtn_clicked() {
    int row = ui->pendingTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择作业");
        return;
    }
    showHomeworkDetail(m_pendingList[row].hw_id, 0, HomeworkViewMode::NewSubmit);
}

void StudentHomeworkOverviewDialog::on_submitBtn_clicked() {
    int row = ui->pendingTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要提交的作业");
        return;
    }
    showHomeworkDetail(m_pendingList[row].hw_id, 0, HomeworkViewMode::NewSubmit);
}

void StudentHomeworkOverviewDialog::on_resubmitBtn_clicked() {
    int row = ui->pendingTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要重新提交的作业");
        return;
    }
    showHomeworkDetail(m_pendingList[row].hw_id, 0, HomeworkViewMode::Resubmit);
}

void StudentHomeworkOverviewDialog::on_viewSubmittedDetailBtn_clicked() {
    int row = ui->submittedTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择作业");
        return;
    }
    showHomeworkDetail(m_submittedList[row].homework_id, m_submittedList[row].submit_id, HomeworkViewMode::Resubmit);
}

void StudentHomeworkOverviewDialog::on_resubmitSubmittedBtn_clicked() {
    int row = ui->submittedTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要重新提交的作业");
        return;
    }
    showHomeworkDetail(m_submittedList[row].homework_id, m_submittedList[row].submit_id, HomeworkViewMode::Resubmit);
}

void StudentHomeworkOverviewDialog::on_viewCorrectedDetailBtn_clicked() {
    int row = ui->correctedTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择作业");
        return;
    }
    showHomeworkDetail(m_correctedList[row].homework_id, m_correctedList[row].submit_id, HomeworkViewMode::ViewCorrected);
}

void StudentHomeworkOverviewDialog::showHomeworkDetail(int hwId, int submissionId, HomeworkViewMode mode) {
    HomeworkManagerService service;
    HomeworkInfo hw = service.getHomeworkDetail(hwId);

    if (hw.hw_id == 0) {
        QMessageBox::warning(this, "提示", "作业不存在");
        return;
    }

    StudentHomeworkDetailDialog dialog(this);
    dialog.setHomeworkInfo(hw, m_stuId);

    if (submissionId > 0) {
        HomeworkSubmitInfo submission;
        QList<HomeworkSubmitInfo> submits = service.getSubmissionsByHomeworkAndStudent(hwId, m_stuId);
        for (const HomeworkSubmitInfo& s : submits) {
            if (s.submit_id == submissionId) {
                submission = s;
                break;
            }
        }
        if (submission.submit_id > 0) {
            dialog.setSubmissionInfo(submission);
        }
    }

    dialog.setViewMode(mode);
    if (dialog.exec() == QDialog::Accepted) {
        loadPendingHomework();
        loadSubmittedHomework();
        loadCorrectedHomework();
    }
}

void StudentHomeworkOverviewDialog::on_pendingTable_cellDoubleClicked(int row, int column) {
    showHomeworkDetail(m_pendingList[row].hw_id, 0, HomeworkViewMode::NewSubmit);
}

void StudentHomeworkOverviewDialog::on_submittedTable_cellDoubleClicked(int row, int column) {
    showHomeworkDetail(m_submittedList[row].homework_id, m_submittedList[row].submit_id, HomeworkViewMode::Resubmit);
}

void StudentHomeworkOverviewDialog::on_correctedTable_cellDoubleClicked(int row, int column) {
    showHomeworkDetail(m_correctedList[row].homework_id, m_correctedList[row].submit_id, HomeworkViewMode::ViewCorrected);
}

void StudentHomeworkOverviewDialog::on_tabWidget_currentChanged(int index) {
    if (index == 0) {
        loadPendingHomework();
    } else if (index == 1) {
        loadSubmittedHomework();
    } else if (index == 2) {
        loadCorrectedHomework();
    }
}