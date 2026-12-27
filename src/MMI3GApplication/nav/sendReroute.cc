/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 strcpy=0x08048cd0 strlen=0x0804cc08 */
#include "rgTrace.h"

extern "C" unsigned strlen(const char *text);
extern "C" char *strcpy(char *target, const char *source);
int formatText(char *target, const char *format, ...) __asm__("FUN_08e85900");

struct SRerouteEvent {
    int m_0;
    unsigned short m_code;
    short m_6;
    int m_8;
    int m_c;
};

struct SReroute {
    int m_link;
    int m_length;
    int m_targetX;
    int m_targetY;
    int m_startX;
    int m_startY;
    int m_24;
    SRerouteEvent m_event;
    int m_hasEvent;
};

struct SRerouteMessage {
    int m_0;
    int m_property;
    int m_8;
    char m_text[2052];
};

class CRerouteSender {
public:
    int send(const SRerouteMessage *message) __asm__("FUN_082d1ed0");

    int m_0;
};

unsigned eventKey(SRerouteEvent event) __asm__("FUN_08f4763c");
void sendReroute(const SReroute *reroute) __asm__("FUN_082bba4c");

extern const char s_link[] __asm__("s_0946693c");
extern const char s_event[] __asm__("s_09466954");
extern const char s_sent[] __asm__("s_09466960");
extern const char s_failed[] __asm__("s_0946697c");

void sendReroute(const SReroute *reroute)
{
    char text[128];
    CRerouteSender sender;
    int yes = 1;
    int no = 0;
    formatText(text, s_link, reroute->m_link, reroute->m_startX, reroute->m_startY, reroute->m_targetX,
               reroute->m_targetY, reroute->m_hasEvent ? yes : no);
    if (reroute->m_hasEvent)
        formatText(text + strlen(text), s_event, reroute->m_event.m_code, eventKey(reroute->m_event),
                   reroute->m_length);
    SRerouteMessage message;
    message.m_property = 0x10d;
    message.m_0 = 0;
    message.m_8 = 0;
    strcpy(message.m_text, text);
    if (sender.send(&message))
        rgTrace(&traceInfo, s_sent, text);
    else
        rgTrace(&traceInfo, s_failed);
}
