/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceSetPosition __asm__("d_09d01770");
extern const CHBTraceInfo traceFadeToOpacity __asm__("d_09d0177c");
extern const char textSetPosition[] __asm__("s_096a2224");
extern const char textFadeToOpacity[] __asm__("s_096a2260");

void CDisplayManagementPresCtrl::requestSetPosition(const int &displayable, const int &display, const int &x, const int &y)
{
    CHBTrace trace(&traceSetPosition);
    if (trace.isEnabled(64))
        trace.debug(textSetPosition, displayableName(displayable), display, x, y);
    return CDisplayManagementDevCtrlClient::requestSetPosition(mapDisplayable(displayable), display, x, y);
}

void CDisplayManagementPresCtrl::requestFadeToOpacity(const int &displayable, const int &display, const int &opacity, const int &time)
{
    CHBTrace trace(&traceFadeToOpacity);
    if (trace.isEnabled(64))
        trace.debug(textFadeToOpacity, displayableName(displayable), display, opacity, time);
    return CDisplayManagementDevCtrlClient::requestFadeToOpacity(mapDisplayable(displayable), display, opacity, time);
}
