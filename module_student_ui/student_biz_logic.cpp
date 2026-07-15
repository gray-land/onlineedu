#include "student_biz_logic.h"
#include "module_network/tcp_client.h"
#include "module_course_mgr/course_service.h"
#include <QDebug>

StudentBizLogic::StudentBizLogic(QObject *parent)
    : QObject(parent)
    , m_tcpClient(new TcpClient(this))
{
    connect(m_tcpClient, &TcpClient::connected, this, &StudentBizLogic::liveConnected);
    connect(m_tcpClient, &TcpClient::disconnected, this, &StudentBizLogic::liveDisconnected);
    connect(m_tcpClient, &TcpClient::connectionError, this, &StudentBizLogic::liveError);
    connect(m_tcpClient, &TcpClient::danmakuReceived, this, &StudentBizLogic::danmuReceived);
    connect(m_tcpClient, &TcpClient::whiteboardDataReceived, this, &StudentBizLogic::whiteboardDataReceived);
}

StudentBizLogic::~StudentBizLogic() {
    disconnectLiveServer();
}

QList<CourseInfo> StudentBizLogic::fetchMyCourses() {
    CourseService service;
    return service.getStuCourseList();
}

void StudentBizLogic::connectLiveServer(const QString& host) {
    m_tcpClient->connectToServer(host);
}

void StudentBizLogic::disconnectLiveServer() {
    if (m_tcpClient->isConnected()) {
        m_tcpClient->leaveRoom();
        m_tcpClient->disconnectFromServer();
    }
}

bool StudentBizLogic::isLiveConnected() const {
    return m_tcpClient->isConnected();
}

void StudentBizLogic::enterLiveStream(int courseId, const QString& nickname) {
    if (!m_tcpClient->isConnected()) {
        qWarning() << "[StudentBizLogic] Not connected to live server, cannot enter stream";
        return;
    }
    m_nickname = nickname;
    QString streamId = QString("course_%1").arg(courseId);
    m_tcpClient->joinRoom(streamId, nickname);
    m_tcpClient->startPull(streamId);
    qDebug() << "[StudentBizLogic] Entering live stream for course:" << courseId;

    // 递增在线人数
    CourseService service;
    service.incrementCourseViewerCount(courseId);
}

void StudentBizLogic::watchReplay(int courseId) {
    Q_UNUSED(courseId)
    qDebug() << "[StudentBizLogic] Watch replay for course:" << courseId;
}

void StudentBizLogic::leaveCurrentRoom() {
    if (m_tcpClient->isConnected()) {
        int courseId = m_tcpClient->roomId().toInt();
        m_tcpClient->leaveRoom();
        m_tcpClient->stopPull();
        qDebug() << "[StudentBizLogic] Left current room, TCP connection kept alive";

        if (courseId > 0) {
            CourseService service;
            service.decrementCourseViewerCount(courseId);
        }
    }
}

QMap<int, LiveStreamInfo> StudentBizLogic::fetchCoursesLiveStatus(const QList<int>& courseIds) {
    CourseService service;
    return service.getCoursesLiveStatus(courseIds);
}

bool StudentBizLogic::fetchHasLiveHistory(int courseId) {
    CourseService service;
    return service.hasLiveHistory(courseId);
}

void StudentBizLogic::sendDanmu(const QString& text, const QString& color) {
    if (m_tcpClient->isConnected()) {
        m_tcpClient->sendDanmaku(m_nickname, text, color);
    } else {
        qDebug() << "[StudentBizLogic] Not connected, danmu sent locally only";
    }
}

TcpClient* StudentBizLogic::tcpClient() const {
    return m_tcpClient;
}
