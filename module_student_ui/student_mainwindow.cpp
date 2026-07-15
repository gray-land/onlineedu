#include "student_mainwindow.h"
#include "ui_student_mainwindow.h"
#include "student_biz_logic.h"
#include "live_session_dialog.h"
#include "module_homework/student_homework_overview_dialog.h"
#include "module_course_mgr/course_service.h"
#include "live_stream_dialog.h"
#include "replay_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QInputDialog>
#include <QFileInfo>
#include <QDebug>
#include <QDateTime>
#include <QApplication>
#include <QEvent>

// ======================== 卡片样式 ========================
static const char* kCardStyle = R"(
    QFrame#CourseCard {
        background-color: #ffffff;
        border: 1px solid #e0e0e0;
        border-radius: 8px;
        padding: 0px;
    }
    QFrame#CourseCard:hover {
        border: 1px solid #4a90d9;
        background-color: #f5f8ff;
    }
    QFrame#CourseCard[selected="true"] {
        border: 2px solid #4a90d9;
        background-color: #eef4fc;
    }
)";

static const char* kStatusLiveStyle = "color: #27ae60; font-size: 12px; font-weight: bold;";
static const char* kStatusEndedStyle = "color: #95a5a6; font-size: 12px;";
static const char* kStatusPendingStyle = "color: #3498db; font-size: 12px;";

// ======================== 构造 / 析构 ========================

StudentMainWindow::StudentMainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::StudentMainWindow),
    m_bizLogic(new StudentBizLogic(this)),
    m_liveStatusTimer(new QTimer(this))
{
    ui->setupUi(this);

    // 全局卡片样式
    qApp->setStyleSheet(qApp->styleSheet() + kCardStyle);

    // 设置滚动区属性
    ui->courseScrollArea->setWidgetResizable(true);
    ui->courseScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // 定时刷新直播状态
    m_liveStatusTimer->setInterval(5000);
    connect(m_liveStatusTimer, &QTimer::timeout, this, &StudentMainWindow::refreshLiveStatus);
}

StudentMainWindow::~StudentMainWindow() {
    // 关闭所有打开的课堂
    for (auto it = m_openSessions.begin(); it != m_openSessions.end(); ++it) {
        if (it.value()) {
            it.value()->close();
            it.value()->deleteLater();
        }
    }
    m_openSessions.clear();
    delete ui;
}

// ======================== 用户信息 ========================

void StudentMainWindow::setUserInfo(const UserInfo& user) {
    m_user = user;
    ui->welcomeLabel->setText(QString("欢迎, %1 (学生)").arg(user.real_name));
    loadCourseCards();
    m_liveStatusTimer->start();
}

// ======================== 加载课程卡片 ========================

void StudentMainWindow::loadCourseCards() {
    // 清除旧卡片
    QGridLayout* grid = ui->cardGridLayout;
    QLayoutItem* item;
    while ((item = grid->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    m_courses.clear();
    m_courseCards.clear();
    m_statusLabels.clear();
    m_onlineLabels.clear();
    m_timeLabels.clear();
    m_liveIndicators.clear();

    // 查询课程
    m_courses = m_bizLogic->fetchMyCourses();

    if (m_courses.isEmpty()) {
        QLabel* emptyLabel = new QLabel("暂无已上架的课程");
        emptyLabel->setAlignment(Qt::AlignCenter);
        emptyLabel->setStyleSheet("color: #999; font-size: 14px; padding: 40px;");
        grid->addWidget(emptyLabel, 0, 0);
        return;
    }

    // 创建卡片，每行3列
    const int cols = 3;
    for (int i = 0; i < m_courses.size(); ++i) {
        const CourseInfo& course = m_courses[i];
        QWidget* card = createCourseCard(course);
        int row = i / cols;
        int col = i % cols;
        grid->addWidget(card, row, col);
        m_courseCards[course.course_id] = card;
    }
}

// ======================== 创建课程卡片 ========================

QWidget* StudentMainWindow::createCourseCard(const CourseInfo& course) {
    QFrame* card = new QFrame();
    card->setObjectName("CourseCard");
    card->setMinimumSize(280, 160);
    card->setMaximumSize(400, 200);
    card->setCursor(Qt::PointingHandCursor);
    card->setProperty("courseId", course.course_id);
    card->installEventFilter(this);

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->setSpacing(6);

    // ── 课程名称 ──
    QLabel* nameLabel = new QLabel(course.course_name);
    nameLabel->setWordWrap(true);
    nameLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50;");
    layout->addWidget(nameLabel);

    // ── 授课老师 ──
    QString teacherText = course.teacher_name.isEmpty()
        ? QString("教师ID: %1").arg(course.teacher_id)
        : course.teacher_name;
    QLabel* teacherLabel = new QLabel(QString("授课老师: %1").arg(teacherText));
    teacherLabel->setStyleSheet("font-size: 13px; color: #7f8c8d;");
    layout->addWidget(teacherLabel);

    // ── 上课时间（可隐藏） ──
    QLabel* timeLabel = new QLabel();
    timeLabel->setStyleSheet("font-size: 12px; color: #95a5a6;");
    timeLabel->hide();
    layout->addWidget(timeLabel);
    m_timeLabels[course.course_id] = timeLabel;

    // ── 底部：状态 + 在线人数 ──
    QHBoxLayout* bottomLayout = new QHBoxLayout();
    bottomLayout->setSpacing(8);

    // 状态指示容器（圆点 + 文字）
    QWidget* indicator = new QWidget();
    QHBoxLayout* indicatorLayout = new QHBoxLayout(indicator);
    indicatorLayout->setContentsMargins(0, 0, 0, 0);
    indicatorLayout->setSpacing(4);

    QLabel* statusDot = new QLabel(QString::fromUtf8("\xe2\x97\x8f"));
    statusDot->setStyleSheet("font-size: 10px; color: #3498db;");
    indicatorLayout->addWidget(statusDot);

    QLabel* statusLabel = new QLabel("未开始");
    statusLabel->setStyleSheet("font-size: 12px; color: #3498db;");
    indicatorLayout->addWidget(statusLabel);
    indicatorLayout->addStretch();
    m_statusLabels[course.course_id] = statusLabel;
    m_liveIndicators[course.course_id] = indicator;
    bottomLayout->addWidget(indicator);

    bottomLayout->addStretch();

    // 在线人数（可隐藏）
    QLabel* onlineLabel = new QLabel();
    onlineLabel->setStyleSheet("font-size: 12px; color: #e74c3c;");
    onlineLabel->hide();
    bottomLayout->addWidget(onlineLabel);
    m_onlineLabels[course.course_id] = onlineLabel;

    layout->addLayout(bottomLayout);
    layout->addStretch();

    return card;
}

// ======================== 事件过滤器（卡片点击） ========================

bool StudentMainWindow::eventFilter(QObject* obj, QEvent* event) {
    if (event->type() == QEvent::MouseButtonPress) {
        QWidget* widget = qobject_cast<QWidget*>(obj);
        if (widget) {
            bool ok = false;
            int courseId = widget->property("courseId").toInt(&ok);
            if (ok && courseId > 0) {
                onCardClicked(courseId);
                return true;
            }
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

// ======================== 卡片点击 - 进入课堂 ========================

void StudentMainWindow::onCardClicked(int courseId) {
    // 查找课程
    const CourseInfo* found = nullptr;
    for (const auto& c : m_courses) {
        if (c.course_id == courseId) {
            found = &c;
            break;
        }
    }
    if (!found) return;

    // 检查是否已打开该课程的课堂
    if (m_openSessions.contains(courseId) && m_openSessions[courseId] != nullptr) {
        LiveSessionDialog* existing = m_openSessions[courseId];
        existing->raise();
        existing->activateWindow();
        return;
    }

    // 检查课程是否正在直播中
    QMap<int, LiveStreamInfo> activeLives = m_bizLogic->fetchCoursesLiveStatus(QList<int>() << courseId);
    if (!activeLives.contains(courseId)) {
        QMessageBox::warning(this, "无法进入", QString("课程「%1」当前没有直播，无法进入直播间").arg(found->course_name));
        return;
    }

    // 打开新的课堂窗口
    LiveSessionDialog* dialog = new LiveSessionDialog(
        m_bizLogic, courseId, found->course_name, m_user, this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);

    // 窗口关闭时清理记录
    connect(dialog, &QDialog::finished, this, [this, courseId]() {
        m_openSessions[courseId] = nullptr;
    });

    m_openSessions[courseId] = dialog;
    dialog->show();
}

// ======================== 刷新直播状态 ========================

void StudentMainWindow::refreshLiveStatus() {
    if (m_courses.isEmpty()) return;

    // 获取所有课程的 course_id
    QList<int> courseIds;
    for (const auto& c : m_courses) {
        courseIds.append(c.course_id);
    }

    // 批量查询活跃直播
    QMap<int, LiveStreamInfo> activeLives = m_bizLogic->fetchCoursesLiveStatus(courseIds);

    // 更新每张卡片的状态
    for (const auto& c : m_courses) {
        int cid = c.course_id;
        if (activeLives.contains(cid)) {
            // 直播中
            updateCardStatus(cid, &activeLives[cid], false);
        } else {
            // 非直播中：检查是否有历史记录
            bool hasHistory = m_bizLogic->fetchHasLiveHistory(cid);
            updateCardStatus(cid, nullptr, hasHistory);
        }
    }
}

// ======================== 更新卡片状态 ========================

void StudentMainWindow::updateCardStatus(int courseId, const LiveStreamInfo* live, bool hasHistory) {
    QLabel* statusLabel = m_statusLabels.value(courseId, nullptr);
    QLabel* onlineLabel = m_onlineLabels.value(courseId, nullptr);
    QLabel* timeLabel = m_timeLabels.value(courseId, nullptr);
    QWidget* indicator = m_liveIndicators.value(courseId, nullptr);

    if (!statusLabel || !indicator) return;

    // 找到指示圆点
    QLabel* statusDot = nullptr;
    auto children = indicator->findChildren<QLabel*>();
    for (QLabel* child : children) {
        statusDot = child;
        break;
    }

    if (live) {
        // ── 直播中 ──
        statusLabel->setText("直播中");
        statusLabel->setStyleSheet(kStatusLiveStyle);
        if (statusDot)
            statusDot->setStyleSheet("font-size: 10px; color: #27ae60;");

        // 显示上课时间
        if (timeLabel) {
            QString startTime = live->start_time;
            if (!startTime.isEmpty()) {
                QDateTime dt = QDateTime::fromString(startTime, "yyyy-MM-dd HH:mm:ss");
                if (dt.isValid()) {
                    timeLabel->setText(QString("上课时间: %1").arg(dt.toString("HH:mm")));
                } else {
                    timeLabel->setText(QString("上课时间: %1").arg(startTime));
                }
            } else {
                timeLabel->setText("上课时间: 直播中");
            }
            timeLabel->show();
        }

        // 显示在线人数
        if (onlineLabel) {
            onlineLabel->setText(QString("\xe2\x9d\xb5 在线: %1").arg(live->viewer_count));
            onlineLabel->show();
        }
    } else if (hasHistory) {
        // ── 已结束 ──
        statusLabel->setText("已结束");
        statusLabel->setStyleSheet(kStatusEndedStyle);
        if (statusDot)
            statusDot->setStyleSheet("font-size: 10px; color: #95a5a6;");
        if (timeLabel) timeLabel->hide();
        if (onlineLabel) onlineLabel->hide();
    } else {
        // ── 未开始 ──
        statusLabel->setText("未开始");
        statusLabel->setStyleSheet(kStatusPendingStyle);
        if (statusDot)
            statusDot->setStyleSheet("font-size: 10px; color: #3498db;");
        if (timeLabel) timeLabel->hide();
        if (onlineLabel) onlineLabel->hide();
    }
}

// ======================== 进入课堂（按钮） ========================

void StudentMainWindow::on_enterLiveBtn_clicked() {
    if (m_courses.isEmpty()) {
        QMessageBox::warning(this, "提示", "暂无可用课程");
        return;
    }

    QStringList courseNames;
    QList<int> courseIds;
    for (const auto& c : m_courses) {
        courseNames.append(c.course_name);
        courseIds.append(c.course_id);
    }

    bool ok = false;
    QString selected = QInputDialog::getItem(this, "选择课程",
        "请选择要进入的课程:", courseNames, 0, false, &ok);

    if (!ok || selected.isEmpty()) return;

    int index = courseNames.indexOf(selected);
    if (index >= 0) {
        onCardClicked(courseIds[index]);
    }
}

// ======================== 回看录播 ========================

void StudentMainWindow::on_watchReplayBtn_clicked() {
    if (m_courses.isEmpty()) {
        QMessageBox::warning(this, "提示", "暂无可用课程");
        return;
    }

    QStringList courseNames;
    QList<int> courseIds;
    for (const auto& c : m_courses) {
        courseNames.append(c.course_name);
        courseIds.append(c.course_id);
    }

    bool ok = false;
    QString selected = QInputDialog::getItem(this, "选择课程",
        "请选择要回看录播的课程:", courseNames, 0, false, &ok);

    if (!ok || selected.isEmpty()) return;

    int index = courseNames.indexOf(selected);
    if (index < 0) return;

    int courseId = courseIds[index];
    QString courseName = selected;

    CourseService service;
    QList<RecordFileInfo> records = service.getCourseRecords(courseId);

    if (records.isEmpty()) {
        QMessageBox::information(this, "提示",
            QString("课程「%1」暂无录播文件").arg(courseName));
        return;
    }

    QStringList fileNames;
    QStringList filePaths;
    for (const RecordFileInfo& record : records) {
        QFileInfo fileInfo(record.file_path);
        QString displayName = QString("%1 (%2)").arg(fileInfo.fileName(), record.create_time);
        fileNames.append(displayName);
        filePaths.append(record.file_path);
    }

    bool ok2;
    QString selectedFile = QInputDialog::getItem(this, "选择录播文件",
        QString("课程「%1」的录播列表").arg(courseName),
        fileNames, 0, false, &ok2);

    if (!ok2 || selectedFile.isEmpty()) return;

    int fileIndex = fileNames.indexOf(selectedFile);
    if (fileIndex >= 0 && fileIndex < records.size()) {
        ReplayDialog dialog(courseId, courseName, records[fileIndex], m_user, this);
        dialog.exec();
    }
}

// ======================== 其他槽 ========================

void StudentMainWindow::on_logoutBtn_clicked() {
    if (QMessageBox::question(this, "退出登录",
        "确定要退出当前账号吗？") == QMessageBox::Yes) {
        m_liveStatusTimer->stop();
        // 关闭所有课堂窗口
        for (auto it = m_openSessions.begin(); it != m_openSessions.end(); ++it) {
            if (it.value()) {
                it.value()->close();
            }
        }
        m_bizLogic->disconnectLiveServer();
        emit logoutRequested();
        close();
    }
}

void StudentMainWindow::on_refreshCourseBtn_clicked() {
    loadCourseCards();
    refreshLiveStatus();
}

void StudentMainWindow::on_homeworkManageBtn_clicked() {
    StudentHomeworkOverviewDialog dialog(this);
    dialog.setStudentId(m_user.user_id);
    dialog.exec();
}
