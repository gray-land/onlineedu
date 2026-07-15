#pragma once

#include <QObject>
#include <QTcpSocket>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QTimer>
#include <QByteArray>

#include "net_const.h"

// ======================== 客户端网络对象 ========================
// 功能：连接服务端、发送推流数据、拉取直播流、发送弹幕/指令

class TcpClient : public QObject
{
    Q_OBJECT
public:
    explicit TcpClient(QObject *parent = nullptr);
    ~TcpClient();

    // 连接 / 断开
    bool connectToServer(const QString &host = QStringLiteral("127.0.0.1"));
    void disconnectFromServer();
    bool isConnected() const;

    // 房间操作
    void joinRoom(const QString &roomId, const QString &nickname);
    void leaveRoom();

    void sendDanmaku(const QString &nickname, const QString &content, const QString &color = QStringLiteral("#FFFFFF"));

    void requestUserList(const QString &streamId);

    // 设置用户ID（用于弹幕保存等场景）
    void setUserId(int id);

    // 推流
    void startPush(const QString &streamId);
    void stopPush();
    void pushFrame(const QByteArray &frameData);             // 二进制帧 (流通道)
    void pushFrameJson(const QJsonObject &framePayload);      // JSON 帧 (消息通道)

    // 拉流
    void startPull(const QString &streamId);
    void stopPull();

    // 通用消息发送 (消息通道)
    void sendMessage(const QJsonObject &msg);

    // 发送原始流数据 (流通道)
    void sendStreamData(const QByteArray &rawData);

    // 状态
    QString nickname() const;
    QString roomId() const;
    QString streamId() const;
    bool isPusher() const;

signals:
    void connected();
    void disconnected();
    void connectionError(const QString &error);

    // 服务端响应
    void roomInfoReceived(const QJsonObject &data);
    void userListReceived(const QJsonArray &users);
    void danmakuReceived(const QString &nickname, const QString &content, const QString &color);
    void streamFrameReceived(const QByteArray &frameData);
    void streamFrameJsonReceived(const QJsonObject &framePayload);
    void whiteboardDataReceived(const QString &data);
    void pushAck(const QString &streamId, const QString &status);
    void pullAck(const QString &streamId, const QString &status);
    void serverError(const QString &reason);

private slots:
    void onMsgConnected();
    void onMsgDisconnected();
    void onMsgReadyRead();
    void onStreamConnected();
    void onStreamReadyRead();
    void onHeartbeatTick();

private:
    void dispatchMessage(const QJsonObject &msg);
    void processMessagePacket(const QByteArray &packet);
    void processStreamPacket(const QByteArray &packet);

    QTcpSocket *m_msgSocket    = nullptr;   // 消息通道
    QTcpSocket *m_streamSocket = nullptr;   // 流数据通道
    QTimer     *m_heartbeatTimer = nullptr;

    QString m_nickname;
    QString m_roomId;
    QString m_streamId;
    bool    m_isPusher = false;
    int     m_userId   = 0;
};
