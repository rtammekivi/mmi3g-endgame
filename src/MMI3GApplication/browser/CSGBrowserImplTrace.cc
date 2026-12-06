/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo9cd97cc __asm__("d_09cd97cc");
extern const char text94e8558[] __asm__("s_094e8558");
extern const char text94e85a4[] __asm__("s_094e85a4");

class CSGBrowserImpl {
public:
    void f08398798() __asm__("FUN_08398798");
    void f083987d4() __asm__("FUN_083987d4");
};

void CSGBrowserImpl::f08398798()
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.warning(text94e8558);
}

void CSGBrowserImpl::f083987d4()
{
    CHBTrace trace(&traceInfo9cd97cc);
    trace.warning(text94e85a4);
}
