#include "msg_encode.h"
#include <QStringList>

QString MsgEncode::serialize(const NetPacket& packet) {
    QString result;
    result += QString::number(static_cast<int>(packet.msg_type)) + "|";
    result += packet.sender + "|";
    result += packet.receiver + "|";
    result += packet.data;
    return result;
}

NetPacket MsgEncode::deserialize(const QString& data) {
    NetPacket packet;
    QStringList parts = data.split("|");
    if (parts.size() >= 4) {
        packet.msg_type = static_cast<MsgType>(parts[0].toInt());
        packet.sender = parts[1];
        packet.receiver = parts[2];
        packet.data = parts.mid(3).join("|");
    }
    return packet;
}
