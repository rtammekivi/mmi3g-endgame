/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN19SMrdSegmentsMessageC1ERKS_=0x081e6624 _ZN19SMrdSegmentsMessageC1Ev=0x081e6a78 _ZN19SMrdSegmentsMessageD1Ev=0x081e6aa8 _ZN14CNavDataBufferC1ERKS_=0x081e65e8 */
#include "CSNCNavMapRouteDisplayImpl.h"

enum {
    FUNC_GET_SEGMENTS = 3962,
    MAX_MESSAGE_SIZE = 32767
};

int storeSegmentsMessage(const SMrdClient *client, const void *data, int size) __asm__("FUN_081e6724");
void sendSegmentsMessage(const SMrdSegmentsMessage &message, unsigned short threadId) __asm__("FUN_081e66e4");

SMrdSegmentsMessage::SMrdSegmentsMessage(const SMrdSegmentsMessage &other)
    : m_funcId(other.m_funcId), m_client(other.m_client), m_data(other.m_data)
{
}

int storeSegmentsMessage(const SMrdClient *client, const void *data, int size)
{
    int isStored = 0;
    bool isInvalid = !client || !data;
    if (!isInvalid) {
        int length = size + 2;
        bool isTooLong = length > MAX_MESSAGE_SIZE || size < 0;
        if (!isTooLong) {
            SMrdSegmentsMessage message;
            message.m_funcId = FUNC_GET_SEGMENTS;
            message.m_client.m_address = client->m_address;
            message.m_client.m_sequence = client->m_sequence;
            message.m_data.assign(data, size);
            sendSegmentsMessage(message, mrdThreadId);
            isStored = 1;
        }
    }
    return isStored;
}
