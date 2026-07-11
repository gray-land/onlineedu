#include "net_task.h"
#include <QJsonDocument>
#include <QJsonParseError>

NetTask::NetTask(TaskType type) : type_(type) {}

void NetTask::run() {
    switch (type_) {
    case TaskType::JsonParse: {
        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(raw_data_, &error);
        if (error.error == QJsonParseError::NoError && doc.isObject()) {
            if (json_parse_cb_) json_parse_cb_(true, doc.object());
        } else {
            if (json_parse_cb_) json_parse_cb_(false, QJsonObject{});
        }
        break;
    }
    case TaskType::DanmakuBroadcast: {
        QJsonObject danmakuMsg;
        danmakuMsg["cmd"] = NetConst::Cmd::Danmaku;
        danmakuMsg["nickname"] = nickname_;
        danmakuMsg["content"] = content_;
        danmakuMsg["color"] = color_;
        json_data_ = danmakuMsg;
        if (broadcast_cb_) broadcast_cb_(true, 0);
        break;
    }
    case TaskType::WhiteboardSync: {
        QJsonObject syncMsg;
        syncMsg["cmd"] = "whiteboard_sync";
        syncMsg["data"] = json_data_;
        if (broadcast_cb_) broadcast_cb_(true, 0);
        break;
    }
    case TaskType::RoomEnter: {
        QJsonObject enterMsg;
        enterMsg["cmd"] = NetConst::Cmd::JoinRoom;
        enterMsg["room_id"] = room_id_;
        enterMsg["nickname"] = nickname_;
        if (message_cb_) message_cb_(true, "enter_success");
        break;
    }
    case TaskType::RoomLeave: {
        QJsonObject leaveMsg;
        leaveMsg["cmd"] = NetConst::Cmd::LeaveRoom;
        leaveMsg["room_id"] = room_id_;
        leaveMsg["nickname"] = nickname_;
        if (message_cb_) message_cb_(true, "leave_success");
        break;
    }
    case TaskType::StreamDataProcess: {
        if (data_process_cb_) data_process_cb_(true, raw_data_);
        break;
    }
    case TaskType::MessageDispatch: {
        QString cmd = json_data_.value("cmd").toString();
        if (message_cb_) message_cb_(true, "dispatch_" + cmd);
        break;
    }
    case TaskType::HeartbeatProcess: {
        if (message_cb_) message_cb_(true, "heartbeat_ack");
        break;
    }
    }
}

TaskPtr NetTask::createJsonParseTask(const QByteArray& rawData, const JsonParseCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::JsonParse);
    task->raw_data_ = rawData;
    task->json_parse_cb_ = cb;
    return task;
}

TaskPtr NetTask::createDanmakuBroadcastTask(const QString& nickname, const QString& content,
                                             const QString& color, const BroadcastCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::DanmakuBroadcast);
    task->nickname_ = nickname;
    task->content_ = content;
    task->color_ = color;
    task->broadcast_cb_ = cb;
    return task;
}

TaskPtr NetTask::createWhiteboardSyncTask(const QJsonObject& drawData, const BroadcastCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::WhiteboardSync);
    task->json_data_ = drawData;
    task->broadcast_cb_ = cb;
    return task;
}

TaskPtr NetTask::createRoomEnterTask(const QString& roomId, const QString& nickname,
                                      const MessageCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::RoomEnter);
    task->room_id_ = roomId;
    task->nickname_ = nickname;
    task->message_cb_ = cb;
    return task;
}

TaskPtr NetTask::createRoomLeaveTask(const QString& roomId, const QString& nickname,
                                      const MessageCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::RoomLeave);
    task->room_id_ = roomId;
    task->nickname_ = nickname;
    task->message_cb_ = cb;
    return task;
}

TaskPtr NetTask::createStreamDataProcessTask(const QByteArray& streamData, const DataProcessCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::StreamDataProcess);
    task->raw_data_ = streamData;
    task->data_process_cb_ = cb;
    return task;
}

TaskPtr NetTask::createMessageDispatchTask(const QJsonObject& message, const QString& clientId,
                                            const MessageCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::MessageDispatch);
    task->json_data_ = message;
    task->client_id_ = clientId;
    task->message_cb_ = cb;
    return task;
}

TaskPtr NetTask::createHeartbeatProcessTask(const QString& clientId, const MessageCallback& cb) {
    auto task = std::make_unique<NetTask>(TaskType::HeartbeatProcess);
    task->client_id_ = clientId;
    task->message_cb_ = cb;
    return task;
}