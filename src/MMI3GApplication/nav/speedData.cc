/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n) __asm__("FUN_0804b7cc");
extern "C" void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08049910");

class CSpeedStream {
public:
    int isOpen() const __asm__("FUN_08e9e34c");
    int read(char *target, int size) __asm__("FUN_08e9e2f8");
};

struct SSpeedMessage {
    int m_0;
    int m_property;
    int m_8;
    int m_id;
    int m_size;
    char m_data[2044];
};

class CSpeedSender {
public:
    int send(const SSpeedMessage *message) __asm__("FUN_082d1ed0");

    int m_0;
};

struct SSpeedBuffer {
    char m_data[512];
    SSpeedMessage m_message;
    CSpeedSender m_sender;
};

class CSpeedData {
public:
    void send() __asm__("FUN_082bd7bc");

    int m_0;
    short m_id;
    int m_8;
    CSpeedStream m_stream;
};

extern const char s_bytesSent[] __asm__("s_09466c70");

void CSpeedData::send()
{
    SSpeedBuffer buffer;
    int size = 0;
    memset(buffer.m_data, 0, sizeof(buffer.m_data));
    if (m_stream.isOpen())
        size = m_stream.read(buffer.m_data, sizeof(buffer.m_data));
    SSpeedMessage *message = &buffer.m_message;
    message->m_size = size;
    message->m_property = 0x10a;
    message->m_0 = 0;
    message->m_8 = 0;
    message->m_id = m_id;
    if (size)
        memcpy(message->m_data, buffer.m_data, size);
    else
        memset(&message->m_id, 0, 520);
    rgTrace(&traceInfo, s_bytesSent, size);
    buffer.m_sender.send(&buffer.m_message);
}
