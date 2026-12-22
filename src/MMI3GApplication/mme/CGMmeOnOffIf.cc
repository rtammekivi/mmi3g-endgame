/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 _ZN9CMmeEventC1Eiy=0x083e31bc _ZN9CMmeEventD1Ev=0x083e33e8 */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"

extern const CHBTraceInfo traceRequest __asm__("d_09cda124");
extern const char sChangeState[] __asm__("s_094f9360");

const char *mmeStateName(int state) __asm__("FUN_08f73d14");

void CGMmeOnOffIf::changeState(const int &newState)
{
    CHBTrace trace(&traceRequest);
    if (trace.isEnabled(64))
        trace.debug(sChangeState, mmeStateName(newState));
    m_devCtrl->requestState(newState);
}
