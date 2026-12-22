/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPDVDPlayerPresCtrl.h"

extern const CHBTraceInfo traceResetPlaybackMode __asm__("d_09cf8cc4");
extern const char msgResetPlaybackMode[] __asm__("s_095f7f74");

void CPDVDPlayerPresCtrl::resetPlaybackMode()
{
    CHBTrace trace(&traceResetPlaybackMode);
    trace.info(msgResetPlaybackMode);
    m_stamp = 0;
    m_readyEntryID = 0;
    m_startPosition = 0;
    m_state = 0;
    m_timePos = 0;
    m_playmode = 0;
    CPlaybackMode mode;
    mode.m_12 = 1;
    mode.m_0 = 0;
    mode.m_repeat = 2;
    mode.m_random = 1;
    m_model->vf16(0);
    requestSetVideoFormat(5);
}
