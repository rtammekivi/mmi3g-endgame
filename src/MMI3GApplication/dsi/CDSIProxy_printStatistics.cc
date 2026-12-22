/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c __sdivsi3_i4=0x08048e3c */
#include "CHBTrace.h"

extern const CHBTraceInfo s_statisticsTrace __asm__("d_09cf5d18");
extern const char s_setNotifications[] __asm__("s_095d35a8");
extern const char s_clearNotifications[] __asm__("s_095d35c0");
extern const char s_asyncException[] __asm__("s_095d35dc");
extern const char s_line[] __asm__("s_095d35f4");
extern char s_exception[] __asm__("d_09cf5e04");
int catchException(void *exception) __asm__("FUN_086fb6d4");
void clearException(void *exception) __asm__("FUN_086fb854");

struct CDSICallTime {
    int m_count;
    int m_duration;
    unsigned m_shortest;
    unsigned m_longest;
    unsigned m_total;
};

struct CDSICallTimes {
    short *keyAt(int index) __asm__("FUN_086fa014");
    CDSICallTime *at(int index) __asm__("FUN_086fa04c");
    int m_count;
};

struct CDSIProxy {
    void printStatistics() __asm__("FUN_086fa064");
    const char *interfaceName() __asm__("FUN_086fd11c");
    const char *version() __asm__("FUN_086fd3e8");
    const char *functionName(short function) __asm__("FUN_086fd104");
    int m_0[18];
    CDSICallTimes m_callTimes;
};

void CDSIProxy::printStatistics()
{
    CHBTrace trace(&s_statisticsTrace);
    CDSICallTimes &times = m_callTimes;
    int count = times.m_count;
    for (int i = 0; i < count; i++) {
        short function = *times.keyAt(i);
        CDSICallTime *time = times.at(i);
        const char *name = function == -28672 ? s_setNotifications
                           : function == -28671 ? s_clearNotifications
                           : function == -26224 ? s_asyncException : functionName(function);
        int average = time->m_count > 0 ? time->m_duration / time->m_count : 0;
        int ratio = time->m_shortest ? time->m_longest / time->m_shortest : 0;
        if (trace.isEnabled(64))
            trace.debug(s_line, interfaceName(), version(), name, time->m_count, time->m_duration, average,
                        time->m_shortest, time->m_longest, time->m_total, ratio);
        if (catchException(s_exception) != -1)
            clearException(s_exception);
    }
}
