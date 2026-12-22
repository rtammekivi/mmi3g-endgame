/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08049910");
extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");

struct STmcMessage {
    int m_0;
    unsigned short m_location;
    unsigned short m_6[5];
};

struct STmcRecord {
    STmcMessage m_message;
    int m_16[36];
};

class CTmcMessages;

extern const char s_relevant[] __asm__("s_094668c8");
extern const char s_location[] __asm__("s_094668f0");
extern const char s_noneFound[] __asm__("s_09466914");

CTmcMessages *tmcMessages() __asm__("FUN_0825f94c");
int tmcMessageCount(CTmcMessages *messages, int kinds) __asm__("FUN_08f475fc");
int readTmcMessage(CTmcMessages *messages, int kinds, STmcRecord *record, int count) __asm__("FUN_08f47628");

class CRerouteInfo {
public:
    void readMessage() __asm__("FUN_082bb978");

    int m_0[7];
    STmcMessage m_message;
    int m_hasMessage;
};

void CRerouteInfo::readMessage()
{
    STmcRecord record;
    if (tmcMessageCount(tmcMessages(), 5) > 0) {
        m_hasMessage = 1;
        readTmcMessage(tmcMessages(), 5, &record, 1);
        memcpy(&m_message, &record, sizeof(m_message));
        rgTrace(&traceInfo, s_relevant);
        rgTrace(&traceInfo, s_location, m_message.m_location);
    } else {
        m_hasMessage = 0;
        memset(&m_message, 0, sizeof(m_message));
        rgTrace(&traceInfo, s_noneFound);
    }
}
