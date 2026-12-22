/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBMOSTStreamC1Ev=0x0807dd08 _ZN13CHBMOSTStreamD1Ev=0x0807d524 */
#include "CHBEventHandler.h"

void hbDispatchMOSTError(CHBEventHandler *handler, const CHBMOSTMessage &message)
{
    unsigned short fblockKey = message.m_data.m_header.fblockKey();
    unsigned short functionId = message.m_data.m_header.functionId();
    unsigned char operation = message.m_data.m_header.operation();
    unsigned char error = 0;
    if (operation == 15) {
        CHBMOSTStream &input = (CHBMOSTStream &)message.m_data.m_stream;
        input.readByte(error);
        CHBMOSTStream data;
        unsigned count = input.size() - 1;
        for (unsigned i = 0; i < count; i++) {
            unsigned char value = 0;
            input.readByte(value);
            data.writeByte(value);
        }
        handler->onError(fblockKey, functionId, error, data);
    } else if (operation == 9) {
        unsigned short sender = 0;
        unsigned char high = 0;
        unsigned char low = 0;
        CHBMOSTStream &input = (CHBMOSTStream &)message.m_data.m_stream;
        input.readByte(high);
        input.readByte(low);
        sender = low | high << 8;
        input.readByte(error);
        CHBMOSTStream data;
        unsigned count = input.size() - 3;
        for (unsigned i = 0; i < count; i++) {
            unsigned char value = 0;
            input.readByte(value);
            data.writeByte(value);
        }
        handler->onSenderError(fblockKey, functionId, sender, error, data);
    }
}
