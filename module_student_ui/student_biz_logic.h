#ifndef STUDENT_BIZ_LOGIC_H
#define STUDENT_BIZ_LOGIC_H

#include <QObject>
#include <QList>
#include "global_def.h"

class TcpClient;

class StudentBizLogic : public QObject {
    Q_OBJECT

public:
    explicit StudentBizLogic(QObject *parent = nullptr);
    ~StudentBizLogic();

    // 课程相关
    QList<CourseInfo> fetchMyCourses();

    // 直播/录播
    void connectLiveServer(const QString& host = QStringLiteral("192.168.18.179"));
    void disconnectLiveServer();
    bool isLiveConnected() const;
    void enterLiveStream(int courseId);
    void watchReplay(int courseId);

    // 弹幕
    void sendDanmu(const QString& text, const QString& color = QStringLiteral("#FFFFFF"));

    // 获取TCP客户端（供QmlEngineWrap绑定使用）
    TcpClient* tcpClient() const;

signals:
    void liveConnected();
    void liveDisconnected();
    void liveError(const QString& error);
    void danmuReceived(const QString& nickname, const QString& content, const QString& color);

private:
    TcpClient* m_tcpClient;
};

#endif // STUDENT_BIZ_LOGIC_H
