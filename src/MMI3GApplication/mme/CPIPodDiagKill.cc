/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceDiagKill __asm__("d_09ce1f3c");
extern const char msgDiagKillA[] __asm__("s_09594b7c");
extern const char msgDiagKillB[] __asm__("s_09594b9c");
extern const char msgDiagKillC[] __asm__("s_09594bc0");

int diagKill(int pid, int sig) __asm__("FUN_0804a80c");

struct CPIPodDiagKill {
    int findPid() __asm__("FUN_085e5344");
    void stop() __asm__("FUN_085e5478");
};

void CPIPodDiagKill::stop()
{
    CHBTrace trace(&traceDiagKill);
    trace.info(msgDiagKillA);
    int pid = findPid();
    if (pid > 0) {
        trace.info(msgDiagKillB);
        diagKill(pid, 9);
    } else {
        trace.info(msgDiagKillC);
    }
}
