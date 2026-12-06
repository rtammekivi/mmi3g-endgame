/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoManager __asm__("d_09cdbed8");
extern const char msgWatchdogError[] __asm__("s_09511f94");
extern const char msgWatchdogDriverError[] __asm__("s_09511fe0");
extern const char msgUnhandledEvent[] __asm__("s_09512034");

struct CVideoWorkerEvent {
    char m_0[20];
    unsigned m_type;
    unsigned m_mask;
};

class CVideoManager {
public:
    void processEvent(const CVideoWorkerEvent &event) __asm__("FUN_0842aec4");
    void handleWatchdogError(const unsigned &mask) __asm__("FUN_0842adcc");
};

void CVideoManager::processEvent(const CVideoWorkerEvent &event)
{
    CHBTrace trace(&traceVideoManager);
    switch (event.m_type) {
    case 0:
    case 1:
        break;
    case 2: {
        trace.info(msgWatchdogError);
        unsigned mask = event.m_mask;
        handleWatchdogError(mask);
        break;
    }
    case 3: {
        trace.info(msgWatchdogDriverError);
        unsigned mask = event.m_mask;
        handleWatchdogError(mask);
        break;
    }
    default:
        trace.info(msgUnhandledEvent);
        break;
    }
}
