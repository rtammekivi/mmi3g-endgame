/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CSGTimeImpl.h"

extern const CHBTraceInfo traceSetTime __asm__("d_09d08c4c");
extern const char sNoShm[] __asm__("s_0971d084");

struct STimeShm {
    int m_0;
    int m_offset;
};

extern STimeShm *timeShm __asm__("d_09d08c48");

int currentTime(int *time) __asm__("FUN_0804ba6c");
int attachTimeShm() __asm__("FUN_089c6018");

static inline void setTimeOffset(int offset)
{
    timeShm->m_offset = offset;
}

int CSGTimeClockHBTime::setTime(const int seconds)
{
    int result = 0;
    CHBTrace trace(&traceSetTime);
    if (!timeShm) {
        result = attachTimeShm();
        if (result == -1 || !timeShm)
            trace.error(sNoShm);
    }
    if (timeShm)
        setTimeOffset(seconds - currentTime(0));
    return result;
}
