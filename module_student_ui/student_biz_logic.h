#ifndef STUDENT_BIZ_LOGIC_H
#define STUDENT_BIZ_LOGIC_H

#include <QObject>
#include <QList>
#include <QMap>
#include "global_def.h"

class TcpClient;
struct LiveStreamInfo;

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
    void enterLiveStream(int courseId, const QString& nickname);
    void leaveCurrentRoom();
    void watchReplay(int courseId);

    // 直播状态查询
    QMap<int, LiveStreamInfo> fetchCoursesLiveStatus(const QList<int>& courseIds);
    bool fetchHasLiveHistory(int courseId);

    // 弹幕
    void sendDanmu(const QString& text, const QString& color = QStringLiteral("#FFFFFF"));

    // 获取TCP客户端（供QmlEngineWrap绑定使用）
    TcpClient* tcpClient() const;

signals:
    void liveConnected();
    void liveDisconnected();
    void liveError(const QString& error);
    void danmuReceived(const QString& nickname, const QString& content, const QString& color);
    void whiteboardDataReceived(const QString& data);

private:
    TcpClient* m_tcpClient;
    QString m_nickname;
};

#endif // STUDENT_BIZ_LOGIC_H
