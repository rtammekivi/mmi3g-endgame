/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c time=0x0804ba6c */
#include "CHBTrace.h"

extern "C" long time(long *t);

extern const CHBTraceInfo clockShmTrace __asm__("d_09d08c4c");
extern const char noShm[] __asm__("s_0971d084");

struct SGTimeClockShmData {
    unsigned short m_major;
    unsigned short m_minor;
    int m_offset;
    int m_8;
    int m_c;
};

extern SGTimeClockShmData *clockShm __asm__("d_09d08c48");

int createClockShm() __asm__("FUN_089c6018");

class CSGTimeClock {
public:
    int setTime(long now) __asm__("FUN_089c61a4");
};

int CSGTimeClock::setTime(const long now)
{
    int result = 0;
    CHBTrace trace(&clockShmTrace);
    if (!clockShm) {
        result = createClockShm();
        if (result == -1 || !clockShm)
            trace.error(noShm);
    }
    if (clockShm) {
        long offset = now - time(0);
        clockShm->m_offset = offset;
    }
    return result;
}
