#include "replay_dialog.h"
#include "ui_replay_dialog.h"
#include "module_course_mgr/course_service.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDir>
#include <QSettings>
#include <QDebug>
#include <QCoreApplication>

ReplayDialog::ReplayDialog(int courseId, const QString& courseName,
                           const RecordFileInfo& record, const UserInfo& user,
                           QWidget *parent)
    : QDialog(parent),
      ui(new Ui::ReplayDialog),
      m_courseId(courseId),
      m_courseName(courseName),
      m_record(record),
      m_user(user),
      m_player(nullptr),
      m_audioOutput(nullptr),
      m_videoWidget(nullptr),
      m_progressSlider(nullptr),
      m_playPauseBtn(nullptr),
      m_speedCombo(nullptr),
      m_timeLabel(nullptr),
      m_skipBackwardBtn(nullptr),
      m_skipForwardBtn(nullptr),
      m_progressTimer(nullptr),
      m_isPlaying(false) {
    ui->setupUi(this);
    setupUi();
}

ReplayDialog::~ReplayDialog() {
    // Stop timer first to prevent callback during teardown
    if (m_progressTimer) {
        m_progressTimer->stop();
        delete m_progressTimer;
        m_progressTimer = nullptr;
    }

    if (m_player) {
        m_player->stop();
        // Disconnect all signals to prevent callbacks during destruction
        m_player->disconnect();
        delete m_player;
        m_player = nullptr;
    }

    // Delete audio output after player
    if (m_audioOutput) {
        delete m_audioOutput;
        m_audioOutput = nullptr;
    }

    delete ui;
}

void ReplayDialog::setupUi() {
    setWindowTitle(QString("课程回放 - %1").arg(m_courseName));
    setMinimumSize(960, 640);
    resize(1280, 720);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    m_videoWidget = new QVideoWidget(this);
    m_videoWidget->setStyleSheet("background-color: black;");
    m_videoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_videoWidget->setAspectRatioMode(Qt::KeepAspectRatio);
    mainLayout->addWidget(m_videoWidget, 1);

    QHBoxLayout* controlLayout = new QHBoxLayout();

    m_skipBackwardBtn = new QPushButton("⏮ 10s", this);
    controlLayout->addWidget(m_skipBackwardBtn);

    m_playPauseBtn = new QPushButton("▶ 播放", this);
    m_playPauseBtn->setStyleSheet("font-size: 16px; padding: 8px 20px;");
    controlLayout->addWidget(m_playPauseBtn);

    m_skipForwardBtn = new QPushButton("10s ⏭", this);
    controlLayout->addWidget(m_skipForwardBtn);

    controlLayout->addStretch();

    m_speedCombo = new QComboBox(this);
    m_speedCombo->addItem("0.5x");
    m_speedCombo->addItem("0.75x");
    m_speedCombo->addItem("1.0x");
    m_speedCombo->addItem("1.25x");
    m_speedCombo->addItem("1.5x");
    m_speedCombo->addItem("2.0x");
    m_speedCombo->setCurrentIndex(2);
    controlLayout->addWidget(m_speedCombo);

    mainLayout->addLayout(controlLayout);

    m_progressSlider = new QSlider(Qt::Horizontal, this);
    m_progressSlider->setStyleSheet(
        "QSlider::groove:horizontal { height: 6px; background: #ddd; border-radius: 3px; }"
        "QSlider::handle:horizontal { width: 16px; background: #4CAF50; border-radius: 8px; margin: -4px 0; }"
    );
    mainLayout->addWidget(m_progressSlider);

    m_timeLabel = new QLabel("00:00 / 00:00", this);
    m_timeLabel->setAlignment(Qt::AlignCenter);
    m_timeLabel->setStyleSheet("font-size: 12px; color: #666;");
    mainLayout->addWidget(m_timeLabel);

    m_player = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    m_player->setAudioOutput(m_audioOutput);
    m_player->setVideoOutput(m_videoWidget);

    QString filePath = m_record.file_path;
    qDebug() << "[Replay] record file_path from DB:" << filePath;

    QUrl sourceUrl;
    QString fileName = QFileInfo(filePath).fileName();
    qDebug() << "[Replay] Extracted file name:" << fileName;

    if (filePath.startsWith("http://") || filePath.startsWith("https://")) {
        qDebug() << "[Replay] Using remote URL";
        sourceUrl = QUrl(filePath);
    } else {
        // First try: local recordings directory
        QString localRecordDir = QCoreApplication::applicationDirPath() + "/recordings";
        QString localFilePath = QDir(localRecordDir).absoluteFilePath(fileName);

        if (QFileInfo::exists(localFilePath)) {
            qDebug() << "[Replay] File exists locally:" << localFilePath;
            sourceUrl = QUrl::fromLocalFile(localFilePath);
        } else if (QFileInfo::exists(filePath)) {
            // Second try: original full path
            qDebug() << "[Replay] File exists at original path:" << filePath;
            sourceUrl = QUrl::fromLocalFile(filePath);
        } else {
            // Third try: HTTP server
            qDebug() << "[Replay] File not found locally, trying HTTP server";
            QString httpUrl = QString("http://127.0.0.1:8080/%1").arg(fileName);
            sourceUrl = QUrl(httpUrl);
        }
    }

    qDebug() << "[Replay] Setting media source:" << sourceUrl;
    m_player->setSource(sourceUrl);

    m_progressTimer = new QTimer(this);
    m_progressTimer->setInterval(1000);
    connect(m_progressTimer, &QTimer::timeout, this, &ReplayDialog::saveProgress);

    connect(m_playPauseBtn, &QPushButton::clicked, this, &ReplayDialog::onPlayPauseClicked);
    connect(m_progressSlider, &QSlider::sliderMoved, this, &ReplayDialog::onSeekSliderMoved);
    connect(m_speedCombo, &QComboBox::currentIndexChanged, this, &ReplayDialog::onSpeedChanged);
    connect(m_player, &QMediaPlayer::positionChanged, this, &ReplayDialog::updatePosition);
    connect(m_player, &QMediaPlayer::durationChanged, this, &ReplayDialog::updateDuration);
    connect(m_player, &QMediaPlayer::mediaStatusChanged, this, &ReplayDialog::onMediaStatusChanged);
    connect(m_player, &QMediaPlayer::errorOccurred, this,
        [this](QMediaPlayer::Error error, const QString &errorStr) {
            qDebug() << "[Replay] Player error:" << error << errorStr;
            QMessageBox::warning(this, "播放错误",
                QString("无法播放视频：\n%1\n\n错误代码: %2")
                    .arg(errorStr).arg(static_cast<int>(error)));
        });
    connect(m_skipBackwardBtn, &QPushButton::clicked, this, &ReplayDialog::onSkipBackwardClicked);
    connect(m_skipForwardBtn, &QPushButton::clicked, this, &ReplayDialog::onSkipForwardClicked);

    onSpeedChanged(2);
}

void ReplayDialog::loadProgress() {
    QSettings settings("OnlineEduPlatform", "StudentProgress");
    QString key = progressKey();
    qint64 savedPos = settings.value(key, 0).toLongLong();

    if (savedPos > 0) {
        m_player->setPosition(savedPos);
        m_timeLabel->setText(QString("%1 / %2")
            .arg(formatTime(savedPos))
            .arg("00:00"));
    }
}

void ReplayDialog::saveProgress() {
    if (!m_player || !m_isPlaying) return;
    QSettings settings("OnlineEduPlatform", "StudentProgress");
    QString key = progressKey();
    settings.setValue(key, m_player->position());
}

QString ReplayDialog::progressKey() const {
    return QString("course_%1_record_%2_user_%3").arg(
        m_courseId).arg(m_record.record_id).arg(m_user.user_id);
}

void ReplayDialog::onPlayPauseClicked() {
    if (m_player->playbackState() == QMediaPlayer::PlayingState) {
        m_player->pause();
        m_playPauseBtn->setText("▶ 播放");
        m_progressTimer->stop();
        m_isPlaying = false;
    } else {
        m_player->play();
        m_playPauseBtn->setText("⏸ 暂停");
        m_progressTimer->start();
        m_isPlaying = true;
    }
}

void ReplayDialog::onSeekSliderMoved(int position) {
    if (m_player) {
        m_player->setPosition(position);
    }
}

void ReplayDialog::onSpeedChanged(int index) {
    qreal speeds[] = {0.5, 0.75, 1.0, 1.25, 1.5, 2.0};
    if (m_player) {
        m_player->setPlaybackRate(speeds[index]);
    }
}

void ReplayDialog::updatePosition(qint64 position) {
    m_progressSlider->setValue(position);
    m_timeLabel->setText(QString("%1 / %2")
        .arg(formatTime(position))
        .arg(formatTime(m_player->duration())));
}

void ReplayDialog::updateDuration(qint64 duration) {
    m_progressSlider->setRange(0, duration);
    m_timeLabel->setText(QString("%1 / %2")
        .arg(formatTime(m_player->position()))
        .arg(formatTime(duration)));
}

void ReplayDialog::onMediaStatusChanged(QMediaPlayer::MediaStatus status) {
    qDebug() << "[Replay] Media status changed:" << status;

    if (status == QMediaPlayer::LoadedMedia) {
        qDebug() << "[Replay] Media loaded, duration:" << m_player->duration();
        loadProgress();
        m_player->play();
        m_playPauseBtn->setText("⏸ 暂停");
        m_progressTimer->start();
        m_isPlaying = true;
    } else if (status == QMediaPlayer::EndOfMedia) {
        m_playPauseBtn->setText("▶ 播放");
        m_progressTimer->stop();
        m_isPlaying = false;
        QSettings settings("OnlineEduPlatform", "StudentProgress");
        QString key = progressKey();
        settings.remove(key);
    } else if (status == QMediaPlayer::InvalidMedia) {
        QMessageBox::warning(this, "播放错误",
            QString("无法加载视频文件，文件可能已损坏或格式不支持。\n路径: %1").arg(m_record.file_path));
    }
}

void ReplayDialog::onSkipBackwardClicked() {
    if (m_player) {
        qint64 current = m_player->position();
        m_player->setPosition(qMax(0LL, current - 10000));
    }
}

void ReplayDialog::onSkipForwardClicked() {
    if (m_player) {
        qint64 current = m_player->position();
        qint64 duration = m_player->duration();
        m_player->setPosition(qMin(duration, current + 10000));
    }
}

void ReplayDialog::closeEvent(QCloseEvent *event) {
    // Stop timer and player first to prevent callbacks during close
    if (m_progressTimer) {
        m_progressTimer->stop();
    }
    m_isPlaying = false;

    if (m_player) {
        m_player->disconnect();  // Disconnect all signals
        m_player->stop();
    }

    saveProgress();
    QDialog::closeEvent(event);
}

QString ReplayDialog::formatTime(qint64 milliseconds) {
    if (milliseconds < 0) return "00:00";
    qint64 seconds = milliseconds / 1000;
    int minutes = seconds / 60;
    int secs = seconds % 60;
    return QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(secs, 2, 10, QChar('0'));
}