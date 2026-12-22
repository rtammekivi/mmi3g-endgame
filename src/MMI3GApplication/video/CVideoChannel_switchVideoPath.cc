/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CVideoChannel.h"

extern const char msgSwitchVideoPath[] __asm__("s_09517328");

enum { SWITCH_FAILED = 5 };

const char *switchModeName(const int &mode) __asm__("FUN_084297dc");

int CVideoChannel::switchVideoPath(const unsigned char &source, const unsigned char &sink, const int &mode, const unsigned char &viewport, const int enable, const int update)
{
    int result = SWITCH_FAILED;
    CHBTrace trace(&traceVideoChannel);
    if (m_control) {
        trace.info(msgSwitchVideoPath, source, sink, switchModeName(mode), viewport, enable, update);
        result = m_control->switchVideoPath(source, sink, mode, viewport, enable, update);
    }
    return result;
}
