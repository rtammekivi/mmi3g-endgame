/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CMMEDSyncAutoplay.h"

extern const CHBTraceInfo traceSetState __asm__("d_09cf8fa4");
extern const char sStatusChanged[] __asm__("s_095fb45c");

const char *syncStatusName(int state) __asm__("FUN_08796f74") __attribute__((const));

void CPMMEDirectedSyncData::setControlStatus(int state)
{
    CHBTrace trace(&traceSetState);
    if (trace.isEnabled(64))
        trace.debug(sStatusChanged, syncStatusName(state), state, syncStatusName(m_state), m_state);
    m_state = state;
}
