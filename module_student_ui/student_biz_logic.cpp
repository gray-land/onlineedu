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

void StudentBizLogic::enterLiveStream(int courseId) {
    if (!m_tcpClient->isConnected()) {
        qWarning() << "[StudentBizLogic] Not connected to live server, cannot enter stream";
        return;
    }
    QString streamId = QString::number(courseId);
    m_tcpClient->joinRoom(streamId, m_tcpClient->nickname());
    m_tcpClient->startPull(streamId);
    qDebug() << "[StudentBizLogic] Entering live stream for course:" << courseId;
}

void StudentBizLogic::watchReplay(int courseId) {
    Q_UNUSED(courseId)
    qDebug() << "[StudentBizLogic] Watch replay for course:" << courseId;
}

void StudentBizLogic::sendDanmu(const QString& text, const QString& color) {
    if (m_tcpClient->isConnected()) {
        m_tcpClient->sendDanmaku(text, color);
    } else {
        qDebug() << "[StudentBizLogic] Not connected, danmu sent locally only";
    }
}

TcpClient* StudentBizLogic::tcpClient() const {
    return m_tcpClient;
}
