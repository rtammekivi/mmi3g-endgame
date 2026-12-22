/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

int system(const char *command) __asm__("FUN_08049bcc");
extern const CHBTraceInfo traceTakeScreenshot __asm__("d_09d01758");
extern const CHBTraceInfo traceLockDisplay __asm__("d_09d0174c");
extern const CHBTraceInfo traceSwitchDisplayPower __asm__("d_09d01734");
extern const CHBTraceInfo traceSetDisplayBrightness __asm__("d_09d0171c");
extern const char textScreenshot[] __asm__("s_096a22d0");
extern const char textExecuting[] __asm__("s_096a22f8");
extern const char textCommand[] __asm__("s_096a232c");
extern const char textExecuteFailed[] __asm__("s_096a234c");
extern const char textExecuted[] __asm__("s_096a2378");
extern const char textLockDisplay[] __asm__("s_096a23b0");
extern const char textSwitchPower[] __asm__("s_096a243c");
extern const char textSetDisplayBrightness[] __asm__("s_096a2498");

static inline const char *powerStateName(unsigned state)
{
    return state <= 1 ? powerStateNames[state] : nameUnknown;
}

void CDisplayManagementPresCtrl::requestTakeScreenshot(const int &display, const CHBString &path)
{
    CHBTrace trace(&traceTakeScreenshot);
    if (trace.isEnabled(64))
        trace.debug(textScreenshot, display, path.text());
    CDisplayManagementDevCtrlClient::requestTakeScreenshot(display, path);
    trace.info(textExecuting);
    int status = system(textCommand);
    if (status == -1)
        trace.error(textExecuteFailed);
    else if (trace.isEnabled(64))
        trace.debug(textExecuted, (status >> 8) & 0xff);
}

void CDisplayManagementPresCtrl::requestLockDisplay(const int &display)
{
    CHBTrace trace(&traceLockDisplay);
    trace.info(textLockDisplay, display);
    CDisplayManagementDevCtrlClient::requestLockDisplay(display);
}

void CDisplayManagementPresCtrl::requestSwitchDisplayPower(const int &display, const int &state)
{
    CHBTrace trace(&traceSwitchDisplayPower);
    if (trace.isEnabled(64))
        trace.debug(textSwitchPower, display, powerStateName(state));
    CDisplayManagementDevCtrlClient::requestSwitchDisplayPower(display, mapDisplayState(state));
}

void CDisplayManagementPresCtrl::requestSetDisplayBrightness(const int &display, const int &brightness)
{
    CHBTrace trace(&traceSetDisplayBrightness);
    trace.info(textSetDisplayBrightness, display, brightness);
    CDisplayManagementDevCtrlClient::requestSetDisplayBrightness(display, brightness);
}
