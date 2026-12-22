/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBGWavePlayer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceJob __asm__("d_09cdff00");
extern const char sDummyAccess[] __asm__("s_0955729c");

CHBWaveStream *CHBWPLJobData::getSoundData()
{
    CHBTrace trace(&traceJob);
    if (!m_soundData) {
        trace.error(sDummyAccess);
        return &m_dummy;
    }
    return m_soundData;
}
