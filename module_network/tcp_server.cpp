#include "tcp_server.h"
#include <QJsonArray>
#include <QJsonValue>
#include <QDebug>
#include <cstring>

#include "dao_sensitive_word.h"
#include "dao_danmu.h"

// ======================== 构造 / 析构 ========================

TcpServer::TcpServer(QObject *parent)
    : QObject(parent)
    , m_streamServer(new QTcpServer(this))
    , m_messageServer(new QTcpServer(this))
{
}

TcpServer::~TcpServer()
{
    stop();
}

// ======================== 启动 / 停止 ========================

bool TcpServer::start()
{
    if (isRunning()) return true;

    if (!m_streamServer->listen(QHostAddress::Any, NetConst::kStreamPort)) {
        emit errorOccurred(QStringLiteral("流端口 %1 监听失败: %2")
            .arg(NetConst::kStreamPort).arg(m_streamServer->errorString()));
        return false;
    }
    if (!m_messageServer->listen(QHostAddress::Any, NetConst::kMessagePort)) {
        m_streamServer->close();
        emit errorOccurred(QStringLiteral("消息端口 %1 监听失败: %2")
            .arg(NetConst::kMessagePort).arg(m_messageServer->errorString()));
        return false;
    }

    connect(m_streamServer,  &QTcpServer::newConnection, this, &TcpServer::onNewStreamConnection);
    connect(m_messageServer, &QTcpServer::newConnection, this, &TcpServer::onNewMessageConnection);

    qDebug() << "[TcpServer] started — stream:" << NetConst::kStreamPort
             << "message:" << NetConst::kMessagePort;
    emit serverStarted();
    return true;
}

void TcpServer::stop()
{
    if (!isRunning()) return;

    // 断开所有客户端
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if (it->msgSocket)    it->msgSocket->disconnectFromHost();
        if (it->streamSocket) it->streamSocket->disconnectFromHost();
    }
    m_clients.clear();
    m_streamMap.clear();
    m_pushers.clear();
    m_pendingStreamSockets.clear();

    m_streamServer->close();
    m_messageServer->close();

    emit serverStopped();
    qDebug() << "[TcpServer] stopped";
}

bool TcpServer::isRunning() const
{
    return m_streamServer->isListening() && m_messageServer->isListening();
}

// ======================== 房间信息 ========================

int TcpServer::clientCount() const
{
    return m_clients.size();
}

QStringList TcpServer::onlineNicknames() const
{
    QStringList names;
    for (auto it = m_clients.constBegin(); it != m_clients.constEnd(); ++it) {
        if (!it->nickname.isEmpty())
            names.append(it->nickname);
    }
    return names;
}

QJsonObject TcpServer::roomInfo() const
{
    QJsonObject info;
    info[QStringLiteral("online")]  = clientCount();
    info[QStringLiteral("users")]   = QJsonArray::fromStringList(onlineNicknames());
    info[QStringLiteral("streams")] = QJsonArray::fromStringList(m_pushers.keys());
    return info;
}

// ======================== 新连接 ========================

void TcpServer::onNewStreamConnection()
{
    while (m_streamServer->hasPendingConnections()) {
        QTcpSocket *sock = m_streamServer->nextPendingConnection();
        m_pendingStreamSockets.insert(sock);
        connect(sock, &QTcpSocket::readyRead,    this, &TcpServer::onClientReadyRead);
        connect(sock, &QTcpSocket::disconnected,  this, &TcpServer::onClientDisconnected);
        qDebug() << "[TcpServer] stream socket connected:" << sock->peerAddress().toString();
    }
}

void TcpServer::onNewMessageConnection()
{
    while (m_messageServer->hasPendingConnections()) {
        QTcpSocket *sock = m_messageServer->nextPendingConnection();

        ClientInfo info;
        info.msgSocket = sock;
        m_clients.insert(sock, info);

        connect(sock, &QTcpSocket::readyRead,    this, &TcpServer::onClientReadyRead);
        connect(sock, &QTcpSocket::disconnected,  this, &TcpServer::onClientDisconnected);

        emit clientConnected(sock);
        qDebug() << "[TcpServer] message socket connected:" << sock->peerAddress().toString();
    }
}

// ======================== 数据读取 ========================

void TcpServer::onClientReadyRead()
{
    QTcpSocket *sock = qobject_cast<QTcpSocket*>(sender());
    if (!sock) return;

    // 使用 dynamic property 作为 per-socket 读缓冲区
    QByteArray buf = sock->property("readBuf").toByteArray();
    buf.append(sock->readAll());

    int idx;
    while ((idx = buf.indexOf(NetConst::kPacketDelimiter)) != -1) {
        QByteArray packet = buf.left(idx);
        buf.remove(0, idx + 1);

        if (packet.isEmpty()) continue;
        if (packet.size() > NetConst::kMaxPacketSize) {
            sendError(sock, QStringLiteral("packet too large"));
            continue;
        }

        // 判断是流数据 socket 还是消息 socket
        if (m_streamMap.contains(sock)) {
            // 已绑定的流数据帧: [magic 4B][payload]
            if (packet.size() >= 4) {
                quint32 magic = 0;
                std::memcpy(&magic, packet.constData(), 4);
                if (magic == NetConst::kStreamFrameMagic) {
                    QByteArray frameData = packet.mid(4);
                    emit streamDataReceived(sock, frameData);
                    // 转发给所有拉流者
                    ClientInfo *pusher = m_streamMap.value(sock);
                    if (pusher) {
                        for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
                            if (it->streamId == pusher->streamId
                                && !it->isPusher
                                && it->streamSocket) {
                                it->streamSocket->write(packet);
                                it->streamSocket->write(&NetConst::kPacketDelimiter, 1);
                                it->streamSocket->flush();
                            }
                        }
                    }
                }
            }
        } else if (m_pendingStreamSockets.contains(sock)) {
            // 待绑定的流 socket：期望收到 StreamBind JSON 握手包
            QJsonParseError err;
            QJsonDocument doc = QJsonDocument::fromJson(packet, &err);
            if (err.error == QJsonParseError::NoError && doc.isObject()) {
                QJsonObject msg = doc.object();
                if (msg[QStringLiteral("cmd")].toString() == NetConst::Cmd::StreamBind) {
                    handleStreamBind(sock, msg);
                } else {
                    qDebug() << "[TcpServer] unexpected cmd on unbound stream socket";
                }
            } else {
                qDebug() << "[TcpServer] invalid handshake on stream socket, ignoring";
            }
        } else {
            // JSON 消息
            QJsonParseError err;
            QJsonDocument doc = QJsonDocument::fromJson(packet, &err);
            if (err.error != QJsonParseError::NoError || !doc.isObject()) {
                sendError(sock, QStringLiteral("invalid JSON"));
                continue;
            }
            QJsonObject msg = doc.object();
            emit messageReceived(sock, msg);
            dispatchMessage(sock, msg);
        }
    }

    sock->setProperty("readBuf", buf);
}

void TcpServer::onClientDisconnected()
{
    QTcpSocket *sock = qobject_cast<QTcpSocket*>(sender());
    if (!sock) return;

    removeClient(sock);
    emit clientDisconnected(sock);
    sock->deleteLater();
}

// ======================== 协议分发 ========================

void TcpServer::dispatchMessage(QTcpSocket *client, const QJsonObject &msg)
{
    QString cmd = msg[QStringLiteral("cmd")].toString();

    if      (cmd == NetConst::Cmd::JoinRoom)   handleJoinRoom(client, msg);
    else if (cmd == NetConst::Cmd::LeaveRoom)  handleLeaveRoom(client, msg);
    else if (cmd == NetConst::Cmd::Danmaku)    handleDanmaku(client, msg);
    else if (cmd == NetConst::Cmd::PushStart)  handlePushStart(client, msg);
    else if (cmd == NetConst::Cmd::PushStop)   handlePushStop(client, msg);
    else if (cmd == NetConst::Cmd::PushData)   handlePushData(client, msg);
    else if (cmd == NetConst::Cmd::PullStart)  handlePullStart(client, msg);
    else if (cmd == NetConst::Cmd::PullStop)   handlePullStop(client, msg);
    else if (cmd == NetConst::Cmd::Heartbeat)  handleHeartbeat(client);
    else if (cmd == NetConst::Cmd::UserList)   handleUserList(client, msg);
    else sendError(client, QStringLiteral("unknown cmd: %1").arg(cmd));
}

// ---------- JoinRoom ----------
void TcpServer::handleJoinRoom(QTcpSocket *client, const QJsonObject &msg)
{
    if (!m_clients.contains(client)) return;
    ClientInfo &info = m_clients[client];
    info.nickname = msg[QStringLiteral("nickname")].toString();
    info.roomId   = msg[QStringLiteral("room_id")].toString();

    // 回复 RoomInfo
    QJsonObject resp;
    resp[QStringLiteral("cmd")]  = NetConst::Cmd::RoomInfo;
    resp[QStringLiteral("data")] = roomInfo();
    sendToClient(client, resp);

    // 广播更新后的房间信息
    broadcastRoomInfo();
    qDebug() << "[TcpServer]" << info.nickname << "joined room" << info.roomId;
}

// ---------- LeaveRoom ----------
void TcpServer::handleLeaveRoom(QTcpSocket *client, const QJsonObject &)
{
    removeClient(client);
    broadcastRoomInfo();
}

// ---------- Danmaku ----------
void TcpServer::handleDanmaku(QTcpSocket *client, const QJsonObject &msg)
{
    ClientInfo *info = findClient(client);
    if (!info) return;

    // 提取内容与颜色
    QString nickname = info->nickname;
    QString content  = msg[QStringLiteral("content")].toString();
    QString color    = msg[QStringLiteral("color")].toString(QStringLiteral("#FFFFFF"));

    // ---- 敏感词过滤 ----
    {
        DaoSensitiveWord sw;
        if (sw.isSensitive(content)) {
            qDebug() << "[TcpServer] Danmu blocked by sensitive word:" << content;
            QJsonObject err;
            err[QStringLiteral("cmd")]    = NetConst::Cmd::Error;
            err[QStringLiteral("reason")] = QStringLiteral("弹幕包含违禁词，已被拦截");
            sendToClient(client, err);
            return;
        }
    }

    // 构造广播包
    QJsonObject dm;
    dm[QStringLiteral("cmd")]      = NetConst::Cmd::Danmaku;
    dm[QStringLiteral("nickname")] = nickname;
    dm[QStringLiteral("content")]  = content;
    dm[QStringLiteral("color")]    = color;

    broadcastMessage(dm);
    emit danmakuBroadcast(nickname, content, color);

    // ---- 保存弹幕到数据库 ----
    int courseId = info->roomId.toInt();
    int userId   = msg[QStringLiteral("user_id")].toInt(0);
    if (courseId > 0) {
        DaoDanmu daoDanmu;
        daoDanmu.saveDanmu(courseId, userId, content);
        qDebug() << "[TcpServer] Danmu saved to DB: course=" << courseId << "user=" << userId;
    }
}

// ---------- PushStart ----------
void TcpServer::handlePushStart(QTcpSocket *client, const QJsonObject &msg)
{
    ClientInfo *info = findClient(client);
    if (!info) return;

    QString streamId = msg[QStringLiteral("stream_id")].toString();
    if (streamId.isEmpty()) {
        sendError(client, QStringLiteral("missing stream_id"));
        return;
    }
    info->streamId = streamId;
    info->isPusher = true;
    m_pushers[streamId] = info;

    QJsonObject resp;
    resp[QStringLiteral("cmd")]       = NetConst::Cmd::PushStart;
    resp[QStringLiteral("stream_id")] = streamId;
    resp[QStringLiteral("status")]    = QStringLiteral("ok");
    sendToClient(client, resp);

    qDebug() << "[TcpServer] push started:" << streamId << "by" << info->nickname;
}

// ---------- PushStop ----------
void TcpServer::handlePushStop(QTcpSocket *client, const QJsonObject &)
{
    ClientInfo *info = findClient(client);
    if (!info) return;

    if (!info->streamId.isEmpty())
        m_pushers.remove(info->streamId);
    info->isPusher = false;

    QJsonObject resp;
    resp[QStringLiteral("cmd")]    = NetConst::Cmd::PushStop;
    resp[QStringLiteral("status")] = QStringLiteral("ok");
    sendToClient(client, resp);
}

// ---------- PushData (JSON 包裹的帧, 用于非二进制场景) ----------
void TcpServer::handlePushData(QTcpSocket *client, const QJsonObject &msg)
{
    ClientInfo *info = findClient(client);
    if (!info) return;

    QString streamId = info->streamId;
    QJsonValue dataValue = msg[QStringLiteral("data")];

    if (dataValue.isObject()) {
        QJsonObject dataObj = dataValue.toObject();
        QString subCmd = dataObj[QStringLiteral("cmd")].toString();

        if (subCmd == QStringLiteral("whiteboard_data")) {
            QJsonObject frame;
            frame[QStringLiteral("cmd")]       = QStringLiteral("whiteboard_data");
            frame[QStringLiteral("stream_id")] = streamId;
            frame[QStringLiteral("data")]      = dataObj[QStringLiteral("data")];

            for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
                if (it->streamId == streamId && !it->isPusher) {
                    sendToClient(it->msgSocket, frame);
                }
            }
            return;
        }
    }

    QJsonObject frame;
    frame[QStringLiteral("cmd")]       = NetConst::Cmd::PullData;
    frame[QStringLiteral("stream_id")] = streamId;
    frame[QStringLiteral("data")]      = dataValue;

    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if (it->streamId == streamId && !it->isPusher) {
            sendToClient(it->msgSocket, frame);
        }
    }
}

// ---------- PullStart ----------
void TcpServer::handlePullStart(QTcpSocket *client, const QJsonObject &msg)
{
    ClientInfo *info = findClient(client);
    if (!info) return;

    QString streamId = msg[QStringLiteral("stream_id")].toString();
    if (streamId.isEmpty()) {
        sendError(client, QStringLiteral("missing stream_id"));
        return;
    }
    info->streamId = streamId;
    info->isPusher = false;

    QJsonObject resp;
    resp[QStringLiteral("cmd")]       = NetConst::Cmd::PullStart;
    resp[QStringLiteral("stream_id")] = streamId;
    resp[QStringLiteral("status")]    = m_pushers.contains(streamId)
                                        ? QStringLiteral("ok")
                                        : QStringLiteral("no_pusher");
    sendToClient(client, resp);
    qDebug() << "[TcpServer] pull started:" << streamId << "by" << info->nickname;
}

// ---------- PullStop ----------
void TcpServer::handlePullStop(QTcpSocket *client, const QJsonObject &)
{
    ClientInfo *info = findClient(client);
    if (!info) return;

    info->streamId.clear();

    QJsonObject resp;
    resp[QStringLiteral("cmd")]    = NetConst::Cmd::PullStop;
    resp[QStringLiteral("status")] = QStringLiteral("ok");
    sendToClient(client, resp);
}

// ---------- UserList ----------
void TcpServer::handleUserList(QTcpSocket *client, const QJsonObject &msg)
{
    ClientInfo *info = findClient(client);
    if (!info) return;

    QString streamId = info->streamId;
    if (streamId.isEmpty()) {
        streamId = msg[QStringLiteral("stream_id")].toString();
    }

    QJsonArray users;
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if (it->streamId == streamId && !it->isPusher && !it->nickname.isEmpty()) {
            QJsonObject userObj;
            userObj[QStringLiteral("nickname")] = it->nickname;
            users.append(userObj);
        }
    }

    QJsonObject resp;
    resp[QStringLiteral("cmd")]  = NetConst::Cmd::UserList;
    resp[QStringLiteral("data")] = users;
    sendToClient(client, resp);
}

// ---------- Heartbeat ----------
void TcpServer::handleHeartbeat(QTcpSocket *client)
{
    QJsonObject ack;
    ack[QStringLiteral("cmd")] = NetConst::Cmd::HeartbeatAck;
    sendToClient(client, ack);
}

// ---------- StreamBind (流通道握手) ----------
void TcpServer::handleStreamBind(QTcpSocket *streamSocket, const QJsonObject &msg)
{
    QString nickname = msg[QStringLiteral("nickname")].toString();
    if (nickname.isEmpty()) {
        qDebug() << "[TcpServer] stream_bind: missing nickname";
        return;
    }

    // 查找已加入房间且 nickname 匹配的客户端
    ClientInfo *bound = nullptr;
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if (it->nickname == nickname && it->streamSocket == nullptr) {
            it->streamSocket = streamSocket;
            bound = &(*it);
            break;
        }
    }

    if (bound) {
        m_streamMap.insert(streamSocket, bound);
        m_pendingStreamSockets.remove(streamSocket);
        qDebug() << "[TcpServer] stream socket bound to client:" << nickname;
    } else {
        qDebug() << "[TcpServer] stream_bind: no matching client for nickname:" << nickname;
    }
}

// ======================== 发送工具 ========================

void TcpServer::sendToClient(QTcpSocket *client, const QJsonObject &msg)
{
    if (!client || client->state() != QAbstractSocket::ConnectedState) return;
    QByteArray data = QJsonDocument(msg).toJson(QJsonDocument::Compact);
    data.append(NetConst::kPacketDelimiter);
    client->write(data);
    client->flush();
}

void TcpServer::broadcastMessage(const QJsonObject &msg, QTcpSocket *exclude)
{
    for (auto it = m_clients.begin(); it != m_clients.end(); ++it) {
        if (it.key() != exclude)
            sendToClient(it->msgSocket, msg);
    }
}

void TcpServer::broadcastRoomInfo()
{
    QJsonObject info;
    info[QStringLiteral("cmd")]  = NetConst::Cmd::RoomInfo;
    info[QStringLiteral("data")] = roomInfo();
    broadcastMessage(info);
}

void TcpServer::sendError(QTcpSocket *client, const QString &reason)
{
    QJsonObject err;
    err[QStringLiteral("cmd")]    = NetConst::Cmd::Error;
    err[QStringLiteral("reason")] = reason;
    sendToClient(client, err);
}

// ======================== 辅助 ========================

TcpServer::ClientInfo* TcpServer::findClient(QTcpSocket *socket)
{
    auto it = m_clients.find(socket);
    return (it != m_clients.end()) ? &(*it) : nullptr;
}

TcpServer::ClientInfo* TcpServer::findPusher(const QString &streamId)
{
    auto it = m_pushers.find(streamId);
    return (it != m_pushers.end()) ? it.value() : nullptr;
}

void TcpServer::removeClient(QTcpSocket *socket)
{
    // 清理待绑定流 socket
    m_pendingStreamSockets.remove(socket);

    auto it = m_clients.find(socket);
    if (it == m_clients.end()) {
        // 可能是流 socket
        m_streamMap.remove(socket);
        return;
    }

    ClientInfo &info = *it;
    if (info.isPusher && !info.streamId.isEmpty())
        m_pushers.remove(info.streamId);

    if (info.streamSocket)
        m_streamMap.remove(info.streamSocket);

    qDebug() << "[TcpServer] client removed:" << info.nickname;
    m_clients.erase(it);
}
