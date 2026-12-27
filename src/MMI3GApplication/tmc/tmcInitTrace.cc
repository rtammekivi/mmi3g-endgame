/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "tmcTrace.h"

enum { TraceModuleTmc = 12 };

extern const char textTmc[] __asm__("s_0942f4a4");
extern char tmcTraceReady __asm__("d_09a32be5");

void navTraceSetup(CTmcTraceLevel *level, int module, const char *name, int output, int severity, int isEnabled, int hasTime,
                   int colour, int flags) __asm__("FUN_08e833b0");

void tmcInitTrace(int restarted)
{
    if (restarted || tmcTraceReady)
        return;
    navTraceSetup(&tmcNotice, TraceModuleTmc, textTmc, 1, 1, 1, 0, 1, 0);
    navTraceSetup(&tmcWarning, TraceModuleTmc, textTmc, 1, 1, 1, 0, 2, 0);
    navTraceSetup(&tmcProblem, TraceModuleTmc, textTmc, 1, 1, 1, 0, 3, 0);
    navTraceSetup(&tmcError, TraceModuleTmc, textTmc, 1, 1, 1, 0, 5, 0);
    navTraceSetup(&tmcDump, TraceModuleTmc, textTmc, 1, 1, 0, 0, 0, 0);
    navTraceSetup(&tmcInfo, TraceModuleTmc, textTmc, 1, 2, 0, 0, 0, 0);
    navTraceSetup(&tmcDebug, TraceModuleTmc, textTmc, 1, 3, 0, 0, 0, 0);
    tmcTraceReady = 0;
}
