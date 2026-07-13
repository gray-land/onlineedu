#ifndef LIVE_SESSION_DIALOG_H
#define LIVE_SESSION_DIALOG_H

#include <QDialog>
#include <QString>
#include "global_def.h"
#include "media_stream/stream_player.h"

class StudentBizLogic;
class QmlEngineWrap;
class QLabel;
class QLineEdit;
class QPushButton;
class QPlainTextEdit;
class QCloseEvent;
class QVideoWidget;

// ======================== 直播会话窗口 ========================
// 选中课程点击"进入直播"后打开的独立窗口，包含：
// - QML白板（左侧）
// - 直播画面 + 弹幕叠加层（右侧）
// - 网络连接控制 + 弹幕输入
// - 全屏切换

class LiveSessionDialog : public QDialog {
    Q_OBJECT

public:
    explicit LiveSessionDialog(StudentBizLogic* bizLogic,
                                int courseId,
                                const QString& courseName,
                                const UserInfo& user,
                                QWidget *parent = nullptr);
    ~LiveSessionDialog();

protected:
    void closeEvent(QCloseEvent* event) override;
    bool event(QEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void on_sendDanmuBtn_clicked();
    void on_connectServerBtn_clicked();
    void on_disconnectServerBtn_clicked();
    void onNetworkConnected();
    void onNetworkDisconnected();
    void onNetworkError(const QString& error);
    void onDanmuReceived(const QString& nickname,
                         const QString& content,
                         const QString& color);
    void onToggleFullscreen();
    void onToggleDanmu();
    void addDanmuOverlay(const QString& text, const QString& nickname = QString());

private:
    void setupUi();
    void setupConnections();
    void enterLiveRoom();
    void startVideoPlayer(const QString& streamUrl);
    void updateFullscreenButton();

    StudentBizLogic* m_bizLogic;
    QmlEngineWrap*   m_qmlWhiteboard;   // 左侧白板
    QmlEngineWrap*   m_qmlDanmu;        // 视频上方的弹幕叠加层
    StreamPlayer*    m_streamPlayer;     // 视频播放器
    int     m_courseId;
    QString m_courseName;
    UserInfo m_user;
    QString m_streamUrl;

    // UI elements
    QLabel*         m_videoStatusLabel;
    QLineEdit*      m_danmuInput;
    QPushButton*    m_sendDanmuBtn;
    QPushButton*    m_connectServerBtn;
    QPushButton*    m_disconnectServerBtn;
    QPlainTextEdit* m_danmuLog;
    QLabel*         m_networkStatusLabel;
    QPushButton*    m_fullscreenBtn;
    QPushButton*    m_toggleDanmuBtn;
    QVideoWidget*   m_videoWidget;
    bool            m_isFullscreen;
    bool            m_danmuEnabled;
    bool            m_isCleaningUp = false;  // 防止重复清理
};

#endif // LIVE_SESSION_DIALOG_H
