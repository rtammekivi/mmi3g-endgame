/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceResponse __asm__("d_09d02f6c");
extern const char textResponse[] __asm__("s_096b2ce8");
extern const char textWrongFunction[] __asm__("s_096b2d08");
extern const char textErrorFunction[] __asm__("s_096b2d40");

void CRACPresCtrl::processResponse(const CHBLogDevInfoEvent *event, int error)
{
    CHBTrace trace(&traceResponse);
    trace.info(textResponse);
    if (error == 0) {
        if (trace.isEnabled(64))
            trace.debug(textWrongFunction, event->function());
    } else {
        trace.warning(textErrorFunction, event->function());
    }
}
