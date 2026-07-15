#pragma once

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QHash>
#include <QSet>
#include <QStringList>
#include <QTimer>
#include <QByteArray>

#include "net_const.h"

// ======================== 直播间服务端 ========================
// 功能：监听端口、接入多客户端、转发音视频流、广播弹幕消息

class TcpServer : public QObject
{
    Q_OBJECT
public:
    explicit TcpServer(QObject *parent = nullptr);
    ~TcpServer();

    // 启动 / 停止
    bool start();
    void stop();
    bool isRunning() const;

    // 房间信息
    int clientCount() const;
    QStringList onlineNicknames() const;
    QJsonObject roomInfo() const;

signals:
    void serverStarted();
    void serverStopped();
    void clientConnected(QTcpSocket *client);
    void clientDisconnected(QTcpSocket *client);
    void messageReceived(QTcpSocket *from, const QJsonObject &msg);
    void streamDataReceived(QTcpSocket *from, const QByteArray &frameData);
    void danmakuBroadcast(const QString &nickname, const QString &content, const QString &color);
    void errorOccurred(const QString &error);

private slots:
    void onNewStreamConnection();
    void onNewMessageConnection();
    void onClientReadyRead();
    void onClientDisconnected();

private:
    // 协议分发
    void dispatchMessage(QTcpSocket *client, const QJsonObject &msg);
    void handleJoinRoom(QTcpSocket *client, const QJsonObject &msg);
    void handleLeaveRoom(QTcpSocket *client, const QJsonObject &msg);
    void handleDanmaku(QTcpSocket *client, const QJsonObject &msg);
    void handlePushStart(QTcpSocket *client, const QJsonObject &msg);
    void handlePushStop(QTcpSocket *client, const QJsonObject &msg);
    void handlePushData(QTcpSocket *client, const QJsonObject &msg);
    void handlePullStart(QTcpSocket *client, const QJsonObject &msg);
    void handlePullStop(QTcpSocket *client, const QJsonObject &msg);
    void handleHeartbeat(QTcpSocket *client);
    void handleUserList(QTcpSocket *client, const QJsonObject &msg);
    void handleStreamBind(QTcpSocket *streamSocket, const QJsonObject &msg);

    // 发送工具
    void sendToClient(QTcpSocket *client, const QJsonObject &msg);
    void broadcastMessage(const QJsonObject &msg, QTcpSocket *exclude = nullptr);
    void broadcastRoomInfo();
    void sendError(QTcpSocket *client, const QString &reason);

    // 客户端元数据
    struct ClientInfo {
        QString nickname;
        QString roomId;
        QString streamId;       // 当前推/拉的流 ID
        bool    isPusher = false;
        QTcpSocket *msgSocket  = nullptr;   // 消息通道
        QTcpSocket *streamSocket = nullptr;  // 流数据通道
    };

    ClientInfo* findClient(QTcpSocket *socket);
    void removeClient(QTcpSocket *socket);

    // 流推送者 (stream_id -> ClientInfo*)
    ClientInfo* findPusher(const QString &streamId);

    QTcpServer *m_streamServer  = nullptr;  // 流数据端口 (1935)
    QTcpServer *m_messageServer = nullptr;  // 消息端口   (1936)

    QHash<QTcpSocket*, ClientInfo> m_clients;       // 消息 socket -> info
    QHash<QTcpSocket*, ClientInfo*> m_streamMap;     // 流 socket -> info ptr
    QHash<QString, ClientInfo*> m_pushers;           // stream_id -> pusher info
    QSet<QTcpSocket*> m_pendingStreamSockets;        // 等待绑定的流 socket
};
