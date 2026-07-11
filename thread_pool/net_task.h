#pragma once

#include "task_base.h"
#include "net_const.h"

#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include <QByteArray>
#include <functional>
#include <memory>

class NetTask : public TaskBase {
public:
    using JsonParseCallback = std::function<void(bool success, const QJsonObject& result)>;
    using BroadcastCallback = std::function<void(bool success, int broadcastCount)>;
    using MessageCallback = std::function<void(bool success, const QString& message)>;
    using DataProcessCallback = std::function<void(bool success, const QByteArray& data)>;

    enum class TaskType {
        JsonParse,
        DanmakuBroadcast,
        WhiteboardSync,
        RoomEnter,
        RoomLeave,
        StreamDataProcess,
        MessageDispatch,
        HeartbeatProcess
    };

    NetTask(TaskType type);

    void run() override;

    static TaskPtr createJsonParseTask(const QByteArray& rawData, const JsonParseCallback& cb);
    static TaskPtr createDanmakuBroadcastTask(const QString& nickname, const QString& content,
                                               const QString& color, const BroadcastCallback& cb);
    static TaskPtr createWhiteboardSyncTask(const QJsonObject& drawData, const BroadcastCallback& cb);
    static TaskPtr createRoomEnterTask(const QString& roomId, const QString& nickname,
                                        const MessageCallback& cb);
    static TaskPtr createRoomLeaveTask(const QString& roomId, const QString& nickname,
                                        const MessageCallback& cb);
    static TaskPtr createStreamDataProcessTask(const QByteArray& streamData, const DataProcessCallback& cb);
    static TaskPtr createMessageDispatchTask(const QJsonObject& message, const QString& clientId,
                                              const MessageCallback& cb);
    static TaskPtr createHeartbeatProcessTask(const QString& clientId, const MessageCallback& cb);

private:
    TaskType type_;

    QByteArray raw_data_;
    QString nickname_;
    QString content_;
    QString color_;
    QString room_id_;
    QString client_id_;
    QJsonObject json_data_;

    JsonParseCallback json_parse_cb_;
    BroadcastCallback broadcast_cb_;
    MessageCallback message_cb_;
    DataProcessCallback data_process_cb_;
};