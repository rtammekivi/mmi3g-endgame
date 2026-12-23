/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
#include "CHBTrace.h"

class CHBMutex {
public:
    void lock() __asm__("FUN_080470d0");
    void unlock() __asm__("FUN_08047128");

private:
    int m_0[2];
};

extern CHBMutex timerCountMutex __asm__("d_080807f0");
extern const CHBTraceInfo traceTimerUsage __asm__("d_08080814");
extern unsigned timerCount __asm__("d_0807fafc");
extern unsigned timerCountMaximum __asm__("d_0807fb00");

int hbReportTimerUsage() __asm__("FUN_0805f768");

int hbReportTimerUsage()
{
    CHBTrace trace(&traceTimerUsage);
    timerCountMutex.lock();
    unsigned count = timerCount;
    unsigned maximum = timerCountMaximum;
    timerCountMutex.unlock();
    trace.info("number of currently allocated CHBTimer objects: %u", count);
    trace.info("max. number of allocated CHBTimer objects: %u", maximum);
    return 0;
}
