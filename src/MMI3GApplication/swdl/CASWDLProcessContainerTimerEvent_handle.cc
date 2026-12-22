/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "libcImports.h"

#pragma interface

extern const char s_containerTimerEvent[] __asm__("s_095cecf4");

struct CSwdlTimerMessage {
    int m_0[5];
    CHBString m_name;
};

struct CSwdlTimerProcess {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int handles(const CSwdlTimerMessage &message);
};

struct CSwdlTimerListener {
    virtual void v0();
    virtual void v1();
    virtual void startExpired();
    virtual void crcExpired(int id);
    virtual void resetExpired();
    virtual void pollExpired();
    virtual void waitExpired();
};

class CASWDLProcessContainerTimerEvent {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void stopPoll();
    void handle(const CSwdlTimerMessage &message) __asm__("FUN_086eabc4");
    void stop(CSwdlTimerProcess *process) __asm__("FUN_086ea618");
    int handles(const CSwdlTimerMessage &message) __asm__("FUN_086ea8fc");
    CSwdlTimerProcess *find(const CSwdlTimerMessage &message) __asm__("FUN_086ea890");
    int idOf(CSwdlTimerProcess *process) __asm__("FUN_086eab68");
    int m_4[4];
    CSwdlTimerListener *m_listener;
    CSwdlTimerProcess *m_start;
    CSwdlTimerProcess *m_wait;
    CSwdlTimerProcess *m_reset;
    int m_24[7];
    CSwdlTimerProcess *m_poll;
};

static inline int hasText(const CHBString &text)
{
    return text.length() != 0;
}

void CASWDLProcessContainerTimerEvent::handle(const CSwdlTimerMessage &message)
{
    if (!hasText(message.m_name))
        return;
    if (m_start && m_start->handles(message)) {
        stop(m_start);
        m_listener->startExpired();
    } else if (m_wait && m_wait->handles(message)) {
        stop(m_wait);
        m_listener->waitExpired();
    } else if (m_reset && m_reset->handles(message)) {
        stop(m_reset);
        m_listener->resetExpired();
    } else if (handles(message)) {
        CSwdlTimerProcess *process = find(message);
        if (!process)
            hbAssertFailed(119, s_containerTimerEvent);
        stop(process);
        m_listener->crcExpired(idOf(process));
    } else if (m_poll && m_poll->handles(message)) {
        stopPoll();
        m_listener->pollExpired();
    }
}
