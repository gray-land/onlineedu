#ifndef LIVE_SESSION_DIALOG_H
#define LIVE_SESSION_DIALOG_H

#include <QDialog>
#include <QString>
#include "global_def.h"

class StudentBizLogic;
class QmlEngineWrap;
class QLabel;
class QLineEdit;
class QPushButton;
class QPlainTextEdit;
class QCloseEvent;

// ======================== 直播会话窗口 ========================
// 选中课程点击"进入直播"后打开的独立窗口，包含：
// - QML弹幕区域（上侧，占2/5）
// - 直播画面（下侧，占3/5）
// - 网络连接控制 + 弹幕输入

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

private:
    void setupUi();
    void setupConnections();
    void enterLiveRoom();

    StudentBizLogic* m_bizLogic;
    QmlEngineWrap*   m_qmlEngine;
    int     m_courseId;
    QString m_courseName;
    UserInfo m_user;

    // UI elements
    QLabel*         m_playerTitleLabel;
    QLineEdit*      m_danmuInput;
    QPushButton*    m_sendDanmuBtn;
    QPushButton*    m_connectServerBtn;
    QPushButton*    m_disconnectServerBtn;
    QPlainTextEdit* m_danmuLog;
    QLabel*         m_networkStatusLabel;
};

#endif // LIVE_SESSION_DIALOG_H
