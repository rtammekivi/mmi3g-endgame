/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "tmcTrace.h"

struct STmcServiceNameEvent {
    unsigned short m_code;
    char m_service;
    char m_table;
    char m_source;
    char m_5[5];
    unsigned char m_country;
    unsigned char m_resolvedTable;
    unsigned char m_resolvedService;
};

struct STmcServiceNameMessage {
    int m_0;
    int m_kind;
    char m_name[276];
};

extern const char textEvent[] __asm__("s_09431f10");
extern const char textRegion[] __asm__("s_09431f40");
extern const char textName[] __asm__("s_09431f58");
extern char tmcMainQueue[] __asm__("d_09c906c0");

int tmcServiceRegion(int source, int country, int table, int service, const unsigned char *key) __asm__("FUN_08252fac");
int tmcServiceName(int region, char *name, int size) __asm__("FUN_0825084c");
int tmcSendMessage(void *queue, const void *message, int size, int priority) __asm__("FUN_0825f024");
void tmcServiceNameEvent(const void *context, const STmcServiceNameEvent *const event) __asm__("FUN_0826f210");

void tmcServiceNameEvent(const void *context, const STmcServiceNameEvent *const event)
{
    navTrace(&tmcDebug, textEvent, event->m_code, event->m_service, event->m_table, event->m_country, event->m_resolvedTable,
             event->m_resolvedService);
    int region = tmcServiceRegion(event->m_source, (event->m_code >> 12) & 15, event->m_table, event->m_service, &event->m_country);
    navTrace(&tmcDebug, textRegion, region);
    if (region >= 0) {
        STmcServiceNameMessage message;
        int length = tmcServiceName(region, message.m_name, 16);
        navTrace(&tmcInfo, textName, message.m_name);
        if (length > 0) {
            message.m_0 = 0;
            message.m_kind = 0x15b3;
            tmcSendMessage(tmcMainQueue, &message, 16, 1);
        }
    }
}
