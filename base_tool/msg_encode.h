#ifndef MSG_ENCODE_H
#define MSG_ENCODE_H

#include "global_def.h"
#include <QString>

class MsgEncode {
public:
    static QString serialize(const NetPacket& packet);
    static NetPacket deserialize(const QString& data);
};

#endif // MSG_ENCODE_H
