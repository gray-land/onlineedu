#include "tcp_client.h"
#include <QDebug>
#include <cstring>


// ======================== 构造 / 析构 ========================

TcpClient::TcpClient(QObject *parent)
    : QObject(parent)
    , m_msgSocket(new QTcpSocket(this))
    , m_streamSocket(new QTcpSocket(this))
    , m_heartbeatTimer(new QTimer(this))
{
    // 消息通道信号
    connect(m_msgSocket, &QTcpSocket::connected,    this, &TcpClient::onMsgConnected);
    connect(m_msgSocket, &QTcpSocket::disconnected,  this, &TcpClient::onMsgDisconnected);
    connect(m_msgSocket, &QTcpSocket::readyRead,     this, &TcpClient::onMsgReadyRead);
    connect(m_msgSocket, &QAbstractSocket::errorOccurred, this, [this](QAbstractSocket::SocketError) {
        emit connectionError(m_msgSocket->errorString());
    });

    // 流通道信号
    connect(m_streamSocket, &QTcpSocket::connected,   this, &TcpClient::onStreamConnected);
    connect(m_streamSocket, &QTcpSocket::readyRead,    this, &TcpClient::onStreamReadyRead);

    // 心跳
    m_heartbeatTimer->setInterval(NetConst::kHeartbeatInterval);
    connect(m_heartbeatTimer, &QTimer::timeout, this, &TcpClient::onHeartbeatTick);
}

TcpClient::~TcpClient()
{
    disconnectFromServer();
}

// ======================== 连接 / 断开 ========================

bool TcpClient::connectToServer(const QString &host)
{
    if (isConnected()) return true;

    m_msgSocket->connectToHost(host, NetConst::kMessagePort);
    m_streamSocket->connectToHost(host, NetConst::kStreamPort);

    return true;
}

void TcpClient::disconnectFromServer()
{
    m_heartbeatTimer->stop();
    m_streamId.clear();
    m_isPusher = false;

    if (m_msgSocket->state() != QAbstractSocket::UnconnectedState)
        m_msgSocket->disconnectFromHost();
    if (m_streamSocket->state() != QAbstractSocket::UnconnectedState)
        m_streamSocket->disconnectFromHost();
}

bool TcpClient::isConnected() const
{
    return m_msgSocket->state() == QAbstractSocket::ConnectedState
        && m_streamSocket->state() == QAbstractSocket::ConnectedState;
}

// ======================== 房间操作 ========================

void TcpClient::joinRoom(const QString &roomId, const QString &nickname)
{
    m_roomId   = roomId;
    m_nickname = nickname;

    QJsonObject msg;
    msg[QStringLiteral("cmd")]      = NetConst::Cmd::JoinRoom;
    msg[QStringLiteral("room_id")]  = roomId;
    msg[QStringLiteral("nickname")] = nickname;
    sendMessage(msg);

    // 流通道握手：延迟发送，等待服务端先处理 JoinRoom
    if (m_streamSocket->state() == QAbstractSocket::ConnectedState) {
        QTimer::singleShot(100, this, [this, nickname]() {
            if (m_streamSocket->state() != QAbstractSocket::ConnectedState) return;
            QJsonObject bind;
            bind[QStringLiteral("cmd")]      = NetConst::Cmd::StreamBind;
            bind[QStringLiteral("nickname")] = nickname;
            QByteArray data = QJsonDocument(bind).toJson(QJsonDocument::Compact);
            data.append(NetConst::kPacketDelimiter);
            m_streamSocket->write(data);
            m_streamSocket->flush();
        });
    }
}

void TcpClient::leaveRoom()
{
    QJsonObject msg;
    msg[QStringLiteral("cmd")] = NetConst::Cmd::LeaveRoom;
    sendMessage(msg);
    m_roomId.clear();
    m_nickname.clear();
}

void TcpClient::requestUserList(const QString &streamId)
{
    QJsonObject msg;
    msg[QStringLiteral("cmd")]       = NetConst::Cmd::UserList;
    msg[QStringLiteral("stream_id")] = streamId;
    sendMessage(msg);
}

void TcpClient::sendDanmaku(const QString &nickname, const QString &content, const QString &color)
{
    QJsonObject msg;
    msg[QStringLiteral("cmd")]      = NetConst::Cmd::Danmaku;
    msg[QStringLiteral("nickname")] = nickname;
    msg[QStringLiteral("content")]  = content;
    msg[QStringLiteral("color")]    = color;
    sendMessage(msg);
}

void TcpClient::setUserId(int id) {
    m_userId = id;
}

// ======================== 推流 ========================

void TcpClient::startPush(const QString &streamId)
{
    m_streamId = streamId;
    m_isPusher = true;

    QJsonObject msg;
    msg[QStringLiteral("cmd")]       = NetConst::Cmd::PushStart;
    msg[QStringLiteral("stream_id")] = streamId;
    sendMessage(msg);
}

void TcpClient::stopPush()
{
    QJsonObject msg;
    msg[QStringLiteral("cmd")] = NetConst::Cmd::PushStop;
    sendMessage(msg);
    m_isPusher = false;
}

void TcpClient::pushFrame(const QByteArray &frameData)
{
    // 二进制帧: [magic 4B][payload] + delimiter
    QByteArray packet;
    packet.reserve(4 + frameData.size() + 1);
    quint32 magic = NetConst::kStreamFrameMagic;
    packet.append(reinterpret_cast<const char*>(&magic), 4);
    packet.append(frameData);
    packet.append(NetConst::kPacketDelimiter);
    sendStreamData(packet);
}

void TcpClient::pushFrameJson(const QJsonObject &framePayload)
{
    QJsonObject msg;
    msg[QStringLiteral("cmd")]  = NetConst::Cmd::PushData;
    msg[QStringLiteral("data")] = framePayload;
    sendMessage(msg);
}

// ======================== 拉流 ========================

void TcpClient::startPull(const QString &streamId)
{
    m_streamId = streamId;
    m_isPusher = false;

    QJsonObject msg;
    msg[QStringLiteral("cmd")]       = NetConst::Cmd::PullStart;
    msg[QStringLiteral("stream_id")] = streamId;
    sendMessage(msg);
}

void TcpClient::stopPull()
{
    QJsonObject msg;
    msg[QStringLiteral("cmd")] = NetConst::Cmd::PullStop;
    sendMessage(msg);
    m_streamId.clear();
}

// ======================== 通用发送 ========================

void TcpClient::sendMessage(const QJsonObject &msg)
{
    if (m_msgSocket->state() != QAbstractSocket::ConnectedState) return;
    QByteArray data = QJsonDocument(msg).toJson(QJsonDocument::Compact);
    data.append(NetConst::kPacketDelimiter);
    m_msgSocket->write(data);
    m_msgSocket->flush();
}

void TcpClient::sendStreamData(const QByteArray &rawData)
{
    if (m_streamSocket->state() != QAbstractSocket::ConnectedState) return;
    m_streamSocket->write(rawData);
    m_streamSocket->flush();
}

// ======================== 状态查询 ========================

QString TcpClient::nickname() const { return m_nickname; }
QString TcpClient::roomId()   const { return m_roomId;   }
QString TcpClient::streamId() const { return m_streamId; }
bool    TcpClient::isPusher() const { return m_isPusher;  }

// ======================== 消息通道回调 ========================

void TcpClient::onMsgConnected()
{
    m_heartbeatTimer->start();
    emit connected();
    qDebug() << "[TcpClient] message channel connected";
}

void TcpClient::onMsgDisconnected()
{
    m_heartbeatTimer->stop();
    emit disconnected();
    qDebug() << "[TcpClient] message channel disconnected";
}

void TcpClient::onMsgReadyRead()
{
    QByteArray buf = m_msgSocket->property("readBuf").toByteArray();
    buf.append(m_msgSocket->readAll());

    int idx;
    while ((idx = buf.indexOf(NetConst::kPacketDelimiter)) != -1) {
        QByteArray packet = buf.left(idx);
        buf.remove(0, idx + 1);
        if (!packet.isEmpty())
            processMessagePacket(packet);
    }

    m_msgSocket->setProperty("readBuf", buf);
}

void TcpClient::onStreamConnected()
{
    qDebug() << "[TcpClient] stream channel connected";
}

void TcpClient::onStreamReadyRead()
{
    QByteArray buf = m_streamSocket->property("readBuf").toByteArray();
    buf.append(m_streamSocket->readAll());

    int idx;
    while ((idx = buf.indexOf(NetConst::kPacketDelimiter)) != -1) {
        QByteArray packet = buf.left(idx);
        buf.remove(0, idx + 1);
        if (!packet.isEmpty())
            processStreamPacket(packet);
    }

    m_streamSocket->setProperty("readBuf", buf);
}

void TcpClient::onHeartbeatTick()
{
    QJsonObject hb;
    hb[QStringLiteral("cmd")] = NetConst::Cmd::Heartbeat;
    sendMessage(hb);
}

// ======================== 消息分发 ========================

void TcpClient::processMessagePacket(const QByteArray &packet)
{
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(packet, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "[TcpClient] invalid JSON packet";
        return;
    }
    dispatchMessage(doc.object());
}

void TcpClient::dispatchMessage(const QJsonObject &msg)
{
    QString cmd = msg[QStringLiteral("cmd")].toString();

    if (cmd == NetConst::Cmd::RoomInfo) {
        emit roomInfoReceived(msg[QStringLiteral("data")].toObject());

    } else if (cmd == NetConst::Cmd::UserList) {
        emit userListReceived(msg[QStringLiteral("data")].toArray());

    } else if (cmd == NetConst::Cmd::Danmaku) {
        emit danmakuReceived(
            msg[QStringLiteral("nickname")].toString(),
            msg[QStringLiteral("content")].toString(),
            msg[QStringLiteral("color")].toString()
        );

    } else if (cmd == NetConst::Cmd::PushStart) {
        emit pushAck(
            msg[QStringLiteral("stream_id")].toString(),
            msg[QStringLiteral("status")].toString()
        );

    } else if (cmd == NetConst::Cmd::PushStop) {
        m_streamId.clear();
        m_isPusher = false;

    } else if (cmd == NetConst::Cmd::PullStart) {
        emit pullAck(
            msg[QStringLiteral("stream_id")].toString(),
            msg[QStringLiteral("status")].toString()
        );

    } else if (cmd == NetConst::Cmd::PullStop) {
        // 服务端确认停止拉流
        m_streamId.clear();

    } else if (cmd == NetConst::Cmd::PullData) {
        emit streamFrameJsonReceived(msg[QStringLiteral("data")].toObject());

    } else if (cmd == QStringLiteral("whiteboard_data")) {
        emit whiteboardDataReceived(msg[QStringLiteral("data")].toString());

    } else if (cmd == NetConst::Cmd::HeartbeatAck) {
        // 心跳正常，无需额外处理

    } else if (cmd == NetConst::Cmd::Error) {
        emit serverError(msg[QStringLiteral("reason")].toString());

    } else {
        qWarning() << "[TcpClient] unknown cmd:" << cmd;
    }
}

void TcpClient::processStreamPacket(const QByteArray &packet)
{
    // 流帧: [magic 4B][payload]
    if (packet.size() < 4) return;

    quint32 magic = 0;
    std::memcpy(&magic, packet.constData(), 4);
    if (magic == NetConst::kStreamFrameMagic) {
        emit streamFrameReceived(packet.mid(4));
    } else {
        // 未知格式，原样发出
        emit streamFrameReceived(packet);
    }
}