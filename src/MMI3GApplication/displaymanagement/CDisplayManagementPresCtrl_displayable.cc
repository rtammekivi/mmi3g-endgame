/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceExtents __asm__("d_09d01764");
extern const CHBTraceInfo traceSetOpacity __asm__("d_09d01788");
extern const CHBTraceInfo traceShowDisplayable __asm__("d_09d01680");
extern const CHBTraceInfo traceRestoreContext __asm__("d_09d01674");
extern const char textExtents[] __asm__("s_096a2200");
extern const char textSetOpacity[] __asm__("s_096a229c");
extern const char textShowDisplayable[] __asm__("s_096a25e8");

void CDisplayManagementPresCtrl::requestExtents(const int &displayable)
{
    CHBTrace trace(&traceExtents);
    if (trace.isEnabled(64))
        trace.debug(textExtents, displayableName(displayable));
    CDisplayManagementDevCtrlClient::requestExtents(mapDisplayable(displayable));
}

void CDisplayManagementPresCtrl::requestSetOpacity(const int &displayable, const int &display, const int &opacity)
{
    CHBTrace trace(&traceSetOpacity);
    if (trace.isEnabled(64))
        trace.debug(textSetOpacity, displayableName(displayable), opacity, display);
    CDisplayManagementDevCtrlClient::requestSetOpacity(mapDisplayable(displayable), display, opacity);
}

void CDisplayManagementPresCtrl::requestShowDisplayable(const int &displayable, const int &display)
{
    CHBTrace trace(&traceShowDisplayable);
    if (trace.isEnabled(64))
        trace.debug(textShowDisplayable, displayableName(displayable), displayable, display);
    CDisplayManagementDevCtrlClient::requestShowDisplayable(mapDisplayable(displayable), display);
}

void CDisplayManagementPresCtrl::requestRestoreContext(const int &display)
{
    CHBTrace trace(&traceRestoreContext);
    CDisplayManagementDevCtrlClient::requestRestoreContext(display);
}
