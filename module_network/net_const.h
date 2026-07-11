#pragma once

#include <cstdint>

// ======================== 网络通信常量定义 ========================

namespace NetConst {

// ---------- 端口定义 ----------
constexpr uint16_t kStreamPort    = 1935;   // 模拟 RTMP 推拉流端口
constexpr uint16_t kMessagePort   = 1936;   // 直播间弹幕/指令消息端口

// ---------- 数据包分隔符 ----------
constexpr char kPacketDelimiter   = '\n';   // 单条消息结束符
constexpr int  kMaxPacketSize     = 65536;  // 单个数据包最大字节数 (64 KB)

// ---------- 流数据帧头魔数 ----------
constexpr uint32_t kStreamFrameMagic = 0x52544D50;  // "RTMP" ASCII

// ---------- 协议指令 (首字段, JSON "cmd") ----------
namespace Cmd {
    // 推流相关
    constexpr const char* PushStart     = "push_start";      // 开始推流 (携带 stream_id)
    constexpr const char* PushStop      = "push_stop";       // 停止推流
    constexpr const char* PushData      = "push_data";       // 推流音视频帧数据

    // 拉流相关
    constexpr const char* PullStart     = "pull_start";      // 请求拉流 (携带 stream_id)
    constexpr const char* PullStop      = "pull_stop";       // 停止拉流
    constexpr const char* PullData      = "pull_data";       // 服务端下发的流数据帧

    // 弹幕 / 聊天
    constexpr const char* Danmaku       = "danmaku";         // 弹幕消息 (携带 nickname, content, color)

    // 房间管理
    constexpr const char* JoinRoom      = "join_room";       // 加入直播间 (携带 room_id, nickname)
    constexpr const char* LeaveRoom     = "leave_room";      // 离开直播间
    constexpr const char* RoomInfo      = "room_info";       // 服务端下发: 房间信息 (在线人数等)
    constexpr const char* UserList      = "user_list";       // 服务端下发: 在线用户列表

    // 系统
    constexpr const char* Heartbeat     = "heartbeat";       // 心跳保活
    constexpr const char* HeartbeatAck  = "heartbeat_ack";   // 心跳回复
    constexpr const char* Error         = "error";           // 错误通知

    // 内部握手 (流通道绑定)
    constexpr const char* StreamBind    = "stream_bind";     // 流 socket 绑定身份 (nickname)
}

// ---------- 心跳参数 (毫秒) ----------
constexpr int kHeartbeatInterval  = 5000;   // 心跳发送间隔
constexpr int kHeartbeatTimeout   = 15000;  // 心跳超时 (3 次未回复)

} // namespace NetConst
