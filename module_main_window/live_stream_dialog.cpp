#include "live_stream_dialog.h"
#include "ui_live_stream_dialog.h"
#include "audio_video_capture.h"
#include "stream_recorder.h"
#include "stream_player.h"
#include "course_service.h"
#include <QMessageBox>
#include <QDateTime>
#include <QDir>
#include <QVideoWidget>

LiveStreamDialog::LiveStreamDialog(UserRole role, StreamMode mode,
                                   int teacherId, const QString &source,
                                   QWidget *parent)
    : QDialog(parent),
      ui(new Ui::LiveStreamDialog),
      m_role(role),
      m_mode(mode),
      m_source(source),
      m_teacherId(teacherId),
      m_capture(nullptr),
      m_recorder(nullptr),
      m_player(nullptr),
      m_isLiving(false),
      m_isRecording(false) {
    ui->setupUi(this);

    connect(ui->toggleLiveBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onToggleLiveClicked);
    connect(ui->toggleRecordBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onToggleRecordClicked);
    connect(ui->closeBtn, &QPushButton::clicked,
            this, &LiveStreamDialog::onCloseClicked);

    setupUiByMode();
}

LiveStreamDialog::~LiveStreamDialog() {
    if (m_recorder) {
        m_recorder->stopRecording();
        delete m_recorder;
    }
    if (m_capture) {
        m_capture->stopCapture();
        delete m_capture;
    }
    if (m_player) {
        m_player->stop();
        delete m_player;
    }
    delete ui;
}

void LiveStreamDialog::setupUiByMode() {
    switch (m_mode) {
    case TeacherLiveMode:
        setWindowTitle("直播课堂 - 教师端");
        ui->courseLabel->setVisible(true);
        ui->courseComboBox->setVisible(true);
        ui->toggleLiveBtn->setVisible(true);
        ui->toggleRecordBtn->setVisible(true);
        ui->toggleLiveBtn->setText("开始直播");
        ui->toggleRecordBtn->setText("开始录课");
        ui->toggleRecordBtn->setEnabled(false);
        loadTeacherCourses();
        break;

    case StudentWatchMode:
        setWindowTitle("直播课堂 - 观看");
        ui->courseLabel->setVisible(false);
        ui->courseComboBox->setVisible(false);
        ui->toggleLiveBtn->setVisible(false);
        ui->toggleRecordBtn->setVisible(false);
        startPlayer(m_source, true);
        break;

    case PlaybackMode:
        setWindowTitle("录播回放");
        ui->courseLabel->setVisible(false);
        ui->courseComboBox->setVisible(false);
        ui->toggleLiveBtn->setVisible(false);
        ui->toggleRecordBtn->setVisible(false);
        startPlayer(m_source, false);
        break;
    }
}

void LiveStreamDialog::loadTeacherCourses() {
    if (m_teacherId <= 0) {
        return;
    }

    CourseService service;
    QList<CourseInfo> courses = service.getTeacherCourseList(m_teacherId);

    ui->courseComboBox->clear();
    for (const CourseInfo &course : courses) {
        ui->courseComboBox->addItem(course.course_name, course.course_id);
    }

    if (courses.isEmpty()) {
        ui->courseComboBox->addItem("无课程", -1);
    }
}

void LiveStreamDialog::startPlayer(const QString &source, bool isNetwork) {
    if (source.isEmpty()) {
        QMessageBox::warning(this, "提示", "未指定播放源");
        return;
    }

    m_player = new StreamPlayer(this);
    m_player->setVideoOutput(ui->videoWidget);
    connect(m_player, &StreamPlayer::errorOccurred,
            this, &LiveStreamDialog::onPlayerError);

    if (isNetwork) {
        m_player->playNetworkStream(source);
    } else {
        m_player->playLocalFile(source);
    }
}

int LiveStreamDialog::currentCourseId() const {
    return ui->courseComboBox->currentData().toInt();
}

void LiveStreamDialog::onToggleLiveClicked() {
    if (m_role != UserRole::Teacher) {
        QMessageBox::warning(this, "无权限", "只有教师可以开启直播采集");
        return;
    }

    if (!m_isLiving) {
        if (!m_capture) {
            m_capture = new AudioVideoCapture(this);
            connect(m_capture, &AudioVideoCapture::errorOccurred,
                    this, &LiveStreamDialog::onCaptureError);
        }

        if (m_capture->startCapture()) {
            m_isLiving = true;
            ui->toggleLiveBtn->setText("停止直播");
            ui->toggleRecordBtn->setEnabled(true);
        }
    } else {
        if (m_recorder && m_isRecording) {
            m_recorder->stopRecording();
            m_isRecording = false;
            ui->toggleRecordBtn->setText("开始录课");
        }
        if (m_capture) {
            m_capture->stopCapture();
        }
        m_isLiving = false;
        ui->toggleLiveBtn->setText("开始直播");
        ui->toggleRecordBtn->setEnabled(false);
    }
}

void LiveStreamDialog::onToggleRecordClicked() {
    if (m_role != UserRole::Teacher) {
        QMessageBox::warning(this, "无权限", "只有教师可以录课");
        return;
    }

    if (!m_isRecording) {
        if (!m_capture || !m_capture->isCapturing()) {
            QMessageBox::warning(this, "提示", "请先开始直播采集");
            return;
        }

        int courseId = currentCourseId();
        if (courseId <= 0) {
            QMessageBox::warning(this, "提示", "请先选择要录制的课程");
            return;
        }

        if (!m_recorder) {
            m_recorder = new StreamRecorder(m_capture, this);
            connect(m_recorder, &StreamRecorder::errorOccurred,
                    this, &LiveStreamDialog::onRecorderError);
        }

        QString filePath = generateRecordFilePath();
        if (m_recorder->startRecording(filePath)) {
            m_isRecording = true;
            ui->toggleRecordBtn->setText("停止录课");
        }
    } else {
        m_recorder->stopRecording();
        m_isRecording = false;
        ui->toggleRecordBtn->setText("开始录课");

        int courseId = currentCourseId();
        if (courseId > 0) {
            CourseService service;
            if (service.updateCourseVideoPath(courseId, generateRecordFilePath())) {
                QMessageBox::information(this, "完成",
                    "录课已保存，并已关联到所选课程");
            } else {
                QMessageBox::warning(this, "完成",
                    "录课已保存，但关联课程记录失败");
            }
        } else {
            QMessageBox::information(this, "完成", "录课已保存");
        }
    }
}

void LiveStreamDialog::onCloseClicked() {
    if (m_recorder && m_isRecording) {
        m_recorder->stopRecording();
    }
    if (m_capture && m_capture->isCapturing()) {
        m_capture->stopCapture();
    }
    if (m_player) {
        m_player->stop();
    }
    reject();
}

QString LiveStreamDialog::generateRecordFilePath() const {
    QString dirPath = QDir::currentPath() + "/records";
    QDir dir(dirPath);
    if (!dir.exists()) {
        dir.mkpath(dirPath);
    }
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    return dirPath + "/record_" + timestamp + ".mp4";
}

void LiveStreamDialog::onCaptureError(const QString &error) {
    QMessageBox::warning(this, "采集错误", error);
    m_isLiving = false;
    ui->toggleLiveBtn->setText("开始直播");
    ui->toggleRecordBtn->setEnabled(false);
}

void LiveStreamDialog::onRecorderError(const QString &error) {
    QMessageBox::warning(this, "录制错误", error);
    m_isRecording = false;
    ui->toggleRecordBtn->setText("开始录课");
}

void LiveStreamDialog::onPlayerError(const QString &error) {
    QMessageBox::warning(this, "播放错误", error);
}
