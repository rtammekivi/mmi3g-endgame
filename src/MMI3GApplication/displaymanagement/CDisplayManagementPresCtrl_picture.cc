/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

extern const CHBTraceInfo traceSetBrightness __asm__("d_09d01710");
extern const CHBTraceInfo traceGetBrightness __asm__("d_09d01704");
extern const char textSetBrightness[] __asm__("s_096a24c0");
extern const char textGetBrightness[] __asm__("s_096a24e8");
extern const CHBTraceInfo traceSetContrast __asm__("d_09d016f8");
extern const CHBTraceInfo traceGetContrast __asm__("d_09d016ec");
extern const char textSetContrast[] __asm__("s_096a2510");
extern const char textGetContrast[] __asm__("s_096a2538");
extern const CHBTraceInfo traceSetColor __asm__("d_09d016e0");
extern const CHBTraceInfo traceGetColor __asm__("d_09d016d4");
extern const char textSetColor[] __asm__("s_096a255c");
extern const char textGetColor[] __asm__("s_096a2580");
extern const CHBTraceInfo traceSetTint __asm__("d_09d016c8");
extern const CHBTraceInfo traceGetTint __asm__("d_09d016bc");
extern const char textSetTint[] __asm__("s_096a25a4");
extern const char textGetTint[] __asm__("s_096a25c8");

void CDisplayManagementPresCtrl::requestSetBrightness(const int &displayable, const int &value)
{
    CHBTrace trace(&traceSetBrightness);
    if (trace.isEnabled(64))
        trace.debug(textSetBrightness, displayableName(displayable), value);
    CDisplayManagementDevCtrlClient::requestSetBrightness(mapDisplayable(displayable), 0, value);
}

void CDisplayManagementPresCtrl::requestGetBrightness(const int &displayable)
{
    CHBTrace trace(&traceGetBrightness);
    if (trace.isEnabled(64))
        trace.debug(textGetBrightness, displayableName(displayable));
    CDisplayManagementDevCtrlClient::requestGetBrightness(mapDisplayable(displayable), 0);
}

void CDisplayManagementPresCtrl::requestSetContrast(const int &displayable, const int &value)
{
    CHBTrace trace(&traceSetContrast);
    if (trace.isEnabled(64))
        trace.debug(textSetContrast, displayableName(displayable), value);
    CDisplayManagementDevCtrlClient::requestSetContrast(mapDisplayable(displayable), 0, value);
}

void CDisplayManagementPresCtrl::requestGetContrast(const int &displayable)
{
    CHBTrace trace(&traceGetContrast);
    if (trace.isEnabled(64))
        trace.debug(textGetContrast, displayableName(displayable));
    CDisplayManagementDevCtrlClient::requestGetContrast(mapDisplayable(displayable), 0);
}

void CDisplayManagementPresCtrl::requestSetColor(const int &displayable, const int &value)
{
    CHBTrace trace(&traceSetColor);
    if (trace.isEnabled(64))
        trace.debug(textSetColor, displayableName(displayable), value);
    CDisplayManagementDevCtrlClient::requestSetColor(mapDisplayable(displayable), 0, value);
}

void CDisplayManagementPresCtrl::requestGetColor(const int &displayable)
{
    CHBTrace trace(&traceGetColor);
    if (trace.isEnabled(64))
        trace.debug(textGetColor, displayableName(displayable));
    CDisplayManagementDevCtrlClient::requestGetColor(mapDisplayable(displayable), 0);
}

void CDisplayManagementPresCtrl::requestSetTint(const int &displayable, const int &value)
{
    CHBTrace trace(&traceSetTint);
    if (trace.isEnabled(64))
        trace.debug(textSetTint, displayableName(displayable), value);
    CDisplayManagementDevCtrlClient::requestSetTint(mapDisplayable(displayable), 0, value);
}

void CDisplayManagementPresCtrl::requestGetTint(const int &displayable)
{
    CHBTrace trace(&traceGetTint);
    if (trace.isEnabled(64))
        trace.debug(textGetTint, displayableName(displayable));
    CDisplayManagementDevCtrlClient::requestGetTint(mapDisplayable(displayable), 0);
}
