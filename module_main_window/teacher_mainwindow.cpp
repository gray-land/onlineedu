#include "teacher_mainwindow.h"
#include "font_awesome.h"
#include "course_service.h"
#include "course_create_dialog.h"
#include "dao_course.h"
#include "dao_live_stream.h"
#include "db_manager.h"
#include "homework_manage_dialog.h"
#include "tcp_server.h"
#include "live_stream_dialog.h"
#include "profile_dialog.h"
#include "class_manage_dialog.h"
#include "replay_dialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QInputDialog>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QFileInfo>
#include <QPainter>
#include <QPainterPath>
#include <QDebug>

// ── 辅助：将 FontAwesome 字符渲染为 QPixmap ──
static QPixmap renderFaPixmap(const QString& iconName, int pixelSize, const QColor& color) {
    QString iconChar = FontAwesome::instance().icon(iconName);
    if (iconChar.isEmpty()) return QPixmap();

    QFont faFont = FontAwesome::instance().font(pixelSize);
    QFontMetrics fm(faFont);
    int w = fm.horizontalAdvance(iconChar);
    int h = fm.ascent() + fm.descent();

    QPixmap pixmap(w + 2, h + 2);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setFont(faFont);
    painter.setPen(color);
    painter.drawText(pixmap.rect(), Qt::AlignCenter, iconChar);
    painter.end();

    return pixmap;
}

// ── 辅助：给 QPushButton 设置 FontAwesome 图标 + 正常文字 ──
static void setFaIcon(QPushButton* btn, const QString& iconName, int iconSize,
                      const QColor& color, const QString& text) {
    btn->setIcon(QIcon(renderFaPixmap(iconName, iconSize, color)));
    btn->setIconSize(QSize(iconSize + 2, iconSize + 2));
    btn->setText(text);
    // 不设置 FontAwesome 字体，保持默认字体以正确显示中文
}

// ── 辅助：给 QToolButton 设置 FontAwesome 图标 + 正常文字 ──
static void setFaIcon(QToolButton* btn, const QString& iconName, int iconSize,
                      const QColor& color, const QString& text) {
    btn->setIcon(QIcon(renderFaPixmap(iconName, iconSize, color)));
    btn->setIconSize(QSize(iconSize + 2, iconSize + 2));
    btn->setText(text);
    btn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
}

// ── 导航按钮统一样式 ──
static const char* kNavBtnStyle =
    "QPushButton, QToolButton {"
    "  border: none;"
    "  border-radius: 16px;"
    "  background-color: transparent;"
    "  color: #4A5568;"
    "  font-size: 13px;"
    "  font-weight: 500;"
    "  padding: 6px 12px;"
    "}"
    "QPushButton:hover, QToolButton:hover {"
    "  background-color: rgba(59, 130, 246, 0.08);"
    "  color: #2563EB;"
    "}"
    "QPushButton:pressed, QToolButton:pressed {"
    "  background-color: rgba(59, 130, 246, 0.15);"
    "}"
    "QPushButton#nav_active, QToolButton#nav_active {"
    "  background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
    "    stop:0 #3B82F6, stop:1 #10B981);"
    "  color: #FFFFFF;"
    "}"
    "QPushButton#nav_active:hover, QToolButton#nav_active:hover {"
    "  background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
    "    stop:0 #2563EB, stop:1 #059669);"
    "  color: #FFFFFF;"
    "}"
    "QToolButton::menu-indicator { image: none; }"
    "QToolButton::menu-button { border: none; }";

TeacherMainWindow::TeacherMainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_tcpServer(nullptr)
    , m_notificationTimer(nullptr)
    , m_statusBar(nullptr)
    , m_navBar(nullptr)
    , m_scrollArea(nullptr)
    , m_cardGrid(nullptr)
{
    FontAwesome::instance().init();
    setWindowTitle("JiAplusEdu - 教师端");
    resize(1000, 720);
    setMinimumSize(900, 600);

    setupUi();

    m_tcpServer = new TcpServer(this);
    if (m_tcpServer->start()) {
        qDebug() << "[TeacherMainWindow] TCP server started";
    }
}

TeacherMainWindow::~TeacherMainWindow() {
}

void TeacherMainWindow::setupUi() {
    QWidget *central = new QWidget(this);
    central->setObjectName("teacher_central");
    central->setStyleSheet("background-color: #F7F8FA;");
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    setupStatusBar();
    setupNavBar();
    setupCourseArea();

    // 状态栏固定高度，导航栏上下各留 5% 空白，内容区自适应
    int sideMargin = qRound(720 * 0.05); // ~36px
    mainLayout->addWidget(m_statusBar);
    mainLayout->addSpacing(sideMargin);
    mainLayout->addWidget(m_navBar);
    mainLayout->addSpacing(sideMargin);
    mainLayout->addWidget(m_scrollArea, 1);

    setCentralWidget(central);
}

void TeacherMainWindow::setupStatusBar() {
    m_statusBar = new QWidget(this);
    m_statusBar->setObjectName("teacher_statusbar");
    m_statusBar->setFixedHeight(40);
    m_statusBar->setStyleSheet(
        "QWidget#teacher_statusbar {"
        "  background-color: #FFFFFF;"
        "  border-bottom: 1px solid #E5E7EB;"
        "}"
        "QWidget#teacher_statusbar QPushButton {"
        "  min-height: 0px;"
        "  padding: 2px 12px;"
        "}");

    QHBoxLayout *layout = new QHBoxLayout(m_statusBar);
    layout->setContentsMargins(24, 6, 24, 6);
    layout->setSpacing(8);

    // 左侧：用户图标 + 欢迎文字
    QLabel *userIcon = new QLabel();
    userIcon->setPixmap(renderFaPixmap("user-circle", 16, QColor("#6C757D")));
    userIcon->setFixedSize(20, 20);
    userIcon->setAlignment(Qt::AlignCenter);
    layout->addWidget(userIcon);

    QLabel *welcomeLabel = new QLabel("欢迎使用 JiAplusEdu");
    welcomeLabel->setObjectName("welcomeLabel");
    welcomeLabel->setStyleSheet("font-size: 13px; color: #4A5568; background: transparent;");
    layout->addWidget(welcomeLabel);

    layout->addStretch();

    // 右侧：刷新 + 个人中心（高度不超过状态栏）
    QPushButton *refreshBtn = new QPushButton("刷新");
    refreshBtn->setObjectName("btn_outline");
    refreshBtn->setCursor(Qt::PointingHandCursor);
    refreshBtn->setFixedHeight(24);
    refreshBtn->setMaximumHeight(24);
    connect(refreshBtn, &QPushButton::clicked, this, &TeacherMainWindow::onRefreshCourses);
    layout->addWidget(refreshBtn);

    QPushButton *profileBtn = new QPushButton();
    profileBtn->setObjectName("btn_outline");
    setFaIcon(profileBtn, "user-circle", 14, QColor("#6C757D"), "个人中心");
    profileBtn->setCursor(Qt::PointingHandCursor);
    profileBtn->setFixedHeight(24);
    profileBtn->setMaximumHeight(24);
    connect(profileBtn, &QPushButton::clicked, this, &TeacherMainWindow::onProfileClicked);
    layout->addWidget(profileBtn);
}

void TeacherMainWindow::setupNavBar() {
    // 导航栏外层 — 白底透明
    m_navBar = new QWidget(this);
    m_navBar->setObjectName("teacher_navbar");
    m_navBar->setFixedHeight(56);
    m_navBar->setStyleSheet(
        "QWidget#teacher_navbar {"
        "  background-color: transparent;"
        "}");

    QHBoxLayout *navLayout = new QHBoxLayout(m_navBar);
    navLayout->setContentsMargins(0, 0, 0, 0);
    navLayout->setSpacing(0);

    // ── 一体化圆角导航容器（类似搜索栏的椭圆外框） ──
    QFrame *navContainer = new QFrame();
    navContainer->setObjectName("nav_container");
    navContainer->setFixedHeight(40);
    navContainer->setStyleSheet(
        "QFrame#nav_container {"
        "  background-color: #F3F4F6;"
        "  border-radius: 20px;"
        "  border: 1px solid #E5E7EB;"
        "}");

    QHBoxLayout *containerLayout = new QHBoxLayout(navContainer);
    containerLayout->setContentsMargins(4, 2, 4, 2);
    containerLayout->setSpacing(4);

    navContainer->setStyleSheet(QString(navContainer->styleSheet()) + kNavBtnStyle);

    // ── 课程管理（下拉菜单） ──
    QToolButton *courseMgrBtn = new QToolButton(navContainer);
    courseMgrBtn->setObjectName("nav_active");
    setFaIcon(courseMgrBtn, "book", 14, QColor("#FFFFFF"), "课程管理");
    courseMgrBtn->setPopupMode(QToolButton::InstantPopup);
    courseMgrBtn->setCursor(Qt::PointingHandCursor);
    courseMgrBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QMenu *courseMenu = new QMenu(courseMgrBtn);
    courseMenu->setStyleSheet(
        "QMenu { background-color: #FFFFFF; border: 1px solid #E5E7EB;"
        "  border-radius: 8px; padding: 4px; }"
        "QMenu::item { padding: 8px 32px 8px 16px; border-radius: 4px; }"
        "QMenu::item:selected { background-color: #EFF6FF; color: #2563EB; }");

    QAction *newCourseAct = courseMenu->addAction("新建课程");
    QAction *editCourseAct = courseMenu->addAction("修改课程");
    QAction *deleteCourseAct = courseMenu->addAction("删除课程");
    connect(newCourseAct, &QAction::triggered, this, &TeacherMainWindow::onNewCourse);
    connect(editCourseAct, &QAction::triggered, this, &TeacherMainWindow::onEditCourse);
    connect(deleteCourseAct, &QAction::triggered, this, &TeacherMainWindow::onDeleteCourse);
    courseMgrBtn->setMenu(courseMenu);
    containerLayout->addWidget(courseMgrBtn, 1);

    // ── 作业管理 ──
    QPushButton *hwBtn = new QPushButton(navContainer);
    setFaIcon(hwBtn, "clipboard-list", 14, QColor("#4A5568"), "作业管理");
    hwBtn->setCursor(Qt::PointingHandCursor);
    hwBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    connect(hwBtn, &QPushButton::clicked, this, &TeacherMainWindow::onManageHomework);
    containerLayout->addWidget(hwBtn, 1);

    // ── 开启直播 ──
    QPushButton *liveBtn = new QPushButton(navContainer);
    setFaIcon(liveBtn, "video", 14, QColor("#4A5568"), "开启直播");
    liveBtn->setCursor(Qt::PointingHandCursor);
    liveBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    connect(liveBtn, &QPushButton::clicked, this, &TeacherMainWindow::onStartLive);
    containerLayout->addWidget(liveBtn, 1);

    // 导航容器占 60% 宽度，水平居中（stretch 2:3:2 → 3/7≈43% 不对，改 1:3:1 → 3/5=60%）
    navLayout->addStretch(1);
    navLayout->addWidget(navContainer, 3);
    navLayout->addStretch(1);
}

void TeacherMainWindow::setupCourseArea() {
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setStyleSheet(
        "QScrollArea { background-color: #F7F8FA; border: none; }"
        "QScrollArea > QWidget > QWidget { background-color: #F7F8FA; }");

    QWidget *scrollContent = new QWidget();
    scrollContent->setStyleSheet("background-color: #F7F8FA;");
    m_cardGrid = new QGridLayout(scrollContent);
    m_cardGrid->setContentsMargins(24, 20, 24, 20);
    m_cardGrid->setSpacing(16);
    m_cardGrid->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    m_scrollArea->setWidget(scrollContent);
}

void TeacherMainWindow::setUserInfo(const UserInfo& user) {
    m_user = user;

    QLabel *welcomeLabel = m_statusBar->findChild<QLabel*>("welcomeLabel");
    if (welcomeLabel) {
        welcomeLabel->setText(QString("欢迎, %1 (教师)").arg(user.real_name));
    }

    loadCourses();
}

int TeacherMainWindow::getStudentCount(int courseId) {
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) return 0;

    QSqlQuery q(db);
    q.prepare("SELECT COUNT(DISTINCT ce.stu_id) FROM course_enrollment ce "
              "JOIN course_class cc ON ce.class_id = cc.class_id "
              "WHERE cc.course_id = ?");
    q.addBindValue(courseId);
    if (q.exec() && q.next()) {
        int count = q.value(0).toInt();
        q.finish();
        return count;
    }
    q.finish();
    return 0;
}

void TeacherMainWindow::loadCourses() {
    QLayoutItem *item;
    while ((item = m_cardGrid->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    m_courses.clear();

    DaoLiveStream daoLive;
    m_activeLiveCourseIds = daoLive.queryActiveLiveCourseIds();

    CourseService service;
    m_courses = service.getTeacherCourseList(m_user.user_id);

    if (m_courses.isEmpty()) {
        QLabel *emptyLabel = new QLabel("暂无课程，请点击「课程管理」创建新课程");
        emptyLabel->setAlignment(Qt::AlignCenter);
        emptyLabel->setStyleSheet(
            "color: #9CA3AF; font-size: 15px; padding: 60px;"
            "background: transparent;");
        m_cardGrid->addWidget(emptyLabel, 0, 0);
        return;
    }

    const int cols = 3;
    for (int i = 0; i < m_courses.size(); ++i) {
        const CourseInfo& course = m_courses[i];
        int studentCount = getStudentCount(course.course_id);
        QWidget *card = createCourseCard(course, studentCount);
        int row = i / cols;
        int col = i % cols;
        m_cardGrid->addWidget(card, row, col);
    }
}

QWidget* TeacherMainWindow::createCourseCard(const CourseInfo& course, int studentCount) {
    QFrame *card = new QFrame();
    card->setObjectName("teacher_course_card");
    card->setMinimumSize(280, 210);
    card->setMaximumSize(400, 260);
    card->setStyleSheet(
        "QFrame#teacher_course_card {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #E5E7EB;"
        "  border-radius: 12px;"
        "}"
        "QFrame#teacher_course_card:hover {"
        "  border-color: #3B82F6;"
        "  background-color: #FAFCFF;"
        "}");

    QVBoxLayout *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(10);

    // ── 顶部：课程名称 + 状态 ──
    QHBoxLayout *headerLayout = new QHBoxLayout();
    headerLayout->setSpacing(8);

    QLabel *nameLabel = new QLabel(course.course_name);
    nameLabel->setWordWrap(true);
    nameLabel->setStyleSheet(
        "font-size: 16px; font-weight: bold; color: #1F2937; background: transparent;");
    headerLayout->addWidget(nameLabel, 1);
    headerLayout->addStretch();

    bool isLive = m_activeLiveCourseIds.contains(course.course_id);
    QString statusText;
    QString statusColor;
    if (isLive) {
        statusText = "直播中";
        statusColor = "#EF4444";
    } else {
        switch (course.status) {
        case 0: statusText = "待审核"; statusColor = "#F59E0B"; break;
        case 1: statusText = "已上架"; statusColor = "#10B981"; break;
        case 2: statusText = "已驳回"; statusColor = "#EF4444"; break;
        default: statusText = "未知"; statusColor = "#9CA3AF"; break;
        }
    }
    QLabel *statusLabel = new QLabel(statusText);
    statusLabel->setStyleSheet(QString(
        "font-size: 11px; font-weight: bold; color: %1;"
        "background: transparent;").arg(statusColor));
    headerLayout->addWidget(statusLabel);

    layout->addLayout(headerLayout);

    // ── 课程描述 ──
    if (!course.course_desc.isEmpty()) {
        QLabel *descLabel = new QLabel(course.course_desc);
        descLabel->setWordWrap(true);
        descLabel->setStyleSheet(
            "font-size: 12px; color: #6B7280; background: transparent;");
        descLabel->setMaximumHeight(36);
        layout->addWidget(descLabel);
    }

    // ── 学生人数 + 课时 ──
    QHBoxLayout *infoLayout = new QHBoxLayout();
    infoLayout->setSpacing(6);

    QLabel *usersIconLabel = new QLabel();
    usersIconLabel->setPixmap(renderFaPixmap("users", 12, QColor("#9CA3AF")));
    usersIconLabel->setFixedSize(16, 16);
    usersIconLabel->setAlignment(Qt::AlignCenter);
    infoLayout->addWidget(usersIconLabel);

    QLabel *countLabel = new QLabel(QString("学生人数: %1").arg(studentCount));
    countLabel->setStyleSheet("font-size: 12px; color: #6B7280; background: transparent;");
    infoLayout->addWidget(countLabel);
    infoLayout->addSpacing(12);

    QLabel *hourLabel = new QLabel(QString("课时: %1").arg(course.total_hour));
    hourLabel->setStyleSheet("font-size: 12px; color: #6B7280; background: transparent;");
    infoLayout->addWidget(hourLabel);
    infoLayout->addStretch();

    layout->addLayout(infoLayout);

    layout->addStretch();

    // ── 底部操作按钮 ──
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton *playbackBtn = new QPushButton();
    playbackBtn->setObjectName("btn_outline");
    setFaIcon(playbackBtn, "play-circle", 12, QColor("#6C757D"), "回放录播");
    playbackBtn->setCursor(Qt::PointingHandCursor);
    playbackBtn->setFixedHeight(32);
    playbackBtn->setProperty("courseId", course.course_id);
    connect(playbackBtn, &QPushButton::clicked, this, &TeacherMainWindow::onPlaybackClicked);
    btnLayout->addWidget(playbackBtn, 1);

    QPushButton *classBtn = new QPushButton();
    classBtn->setObjectName("btn_outline");
    setFaIcon(classBtn, "chalkboard", 12, QColor("#6C757D"), "管理班级");
    classBtn->setCursor(Qt::PointingHandCursor);
    classBtn->setFixedHeight(32);
    classBtn->setProperty("courseId", course.course_id);
    classBtn->setProperty("courseName", course.course_name);
    connect(classBtn, &QPushButton::clicked, this, &TeacherMainWindow::onClassManageClicked);
    btnLayout->addWidget(classBtn, 1);

    layout->addLayout(btnLayout);

    return card;
}

// ── 业务逻辑 ──

void TeacherMainWindow::onNewCourse() {
    CourseCreateDialog dialog(this);
    dialog.setTeacherId(m_user.user_id);
    if (dialog.exec() == QDialog::Accepted) {
        loadCourses();
    }
}

void TeacherMainWindow::onEditCourse() {
    if (m_courses.isEmpty()) {
        QMessageBox::warning(this, "提示", "暂无可修改的课程");
        return;
    }

    QStringList courseNames;
    for (const auto& c : m_courses) {
        courseNames.append(c.course_name);
    }

    bool ok;
    QString selected = QInputDialog::getItem(this, "选择课程",
        "请选择要修改的课程:", courseNames, 0, false, &ok);
    if (!ok || selected.isEmpty()) return;

    int index = courseNames.indexOf(selected);
    if (index < 0 || index >= m_courses.size()) return;

    int courseId = m_courses[index].course_id;

    CourseService service;
    CourseInfo course = service.getCourseById(courseId);
    if (course.course_id == 0) {
        QMessageBox::warning(this, "提示", "课程不存在");
        return;
    }

    CourseCreateDialog dialog(this);
    dialog.setTeacherId(m_user.user_id);
    if (dialog.exec() == QDialog::Accepted) {
        loadCourses();
    }
}

void TeacherMainWindow::onDeleteCourse() {
    if (m_courses.isEmpty()) {
        QMessageBox::warning(this, "提示", "暂无可删除的课程");
        return;
    }

    QStringList courseNames;
    for (const auto& c : m_courses) {
        courseNames.append(c.course_name);
    }

    bool ok;
    QString selected = QInputDialog::getItem(this, "选择课程",
        "请选择要删除的课程:", courseNames, 0, false, &ok);
    if (!ok || selected.isEmpty()) return;

    int index = courseNames.indexOf(selected);
    if (index < 0 || index >= m_courses.size()) return;

    int courseId = m_courses[index].course_id;
    QString courseName = m_courses[index].course_name;

    if (QMessageBox::question(this, "确认删除",
        QString("确定要删除课程「%1」吗？").arg(courseName)) == QMessageBox::Yes) {
        CourseService service;
        if (service.deleteCourse(courseId)) {
            QMessageBox::information(this, "成功", "课程删除成功");
            loadCourses();
        } else {
            QMessageBox::warning(this, "失败", "课程删除失败");
        }
    }
}

void TeacherMainWindow::onManageHomework() {
    HomeworkManageDialog dialog(this);
    dialog.setTeacherId(m_user.user_id);
    dialog.exec();
}

void TeacherMainWindow::onStartLive() {
    if (m_user.role != UserRole::Teacher) {
        QMessageBox::warning(this, "无权限", "只有教师可以开启直播课堂");
        return;
    }
    openLiveStreamDialog(LiveStreamDialog::TeacherLiveMode, QString(), m_user.user_id);
}

void TeacherMainWindow::onPlaybackClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int courseId = btn->property("courseId").toInt();

    CourseService service;
    QList<RecordFileInfo> records = service.getCourseRecords(courseId);

    if (records.isEmpty()) {
        QMessageBox::information(this, "提示", "该课程暂无录播文件");
        return;
    }

    QStringList fileNames;
    for (const RecordFileInfo &record : records) {
        QFileInfo fileInfo(record.file_path);
        QString displayName = QString("%1 (%2)").arg(fileInfo.fileName()).arg(record.create_time);
        fileNames.append(displayName);
    }

    bool ok;
    QString selected = QInputDialog::getItem(this, "选择录播文件",
        "课程录播列表", fileNames, 0, false, &ok);

    if (!ok || selected.isEmpty()) return;

    int index = fileNames.indexOf(selected);
    if (index >= 0 && index < records.size()) {
        CourseInfo course = service.getCourseById(courseId);
        ReplayDialog dialog(courseId, course.course_name, records[index], m_user, this);
        dialog.exec();
    }
}

void TeacherMainWindow::onClassManageClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int courseId = btn->property("courseId").toInt();
    QString courseName = btn->property("courseName").toString();

    ClassManageDialog dialog(courseId, courseName, m_user.user_id, this);
    dialog.exec();
    loadCourses();
}

void TeacherMainWindow::onProfileClicked() {
    ProfileDialog dialog(this);
    dialog.setUserInfo(m_user);
    connect(&dialog, &ProfileDialog::logoutRequested, this, &TeacherMainWindow::logoutRequested);
    dialog.exec();
}

void TeacherMainWindow::onRefreshCourses() {
    loadCourses();
}

void TeacherMainWindow::openLiveStreamDialog(LiveStreamDialog::StreamMode mode,
                                              const QString &source, int teacherId) {
    LiveStreamDialog dialog(m_user.role, mode, teacherId, source, this);
    dialog.exec();
    loadCourses();
}
