/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV24CNavDeviceSourceSinkCtrl=0x0940cf88 _ZN24CNavDeviceSourceSinkCtrlC1Ei=0x081c4a18 _ZN24CNavDeviceSourceSinkCtrlD1Ev=0x081c4984 _ZN24CNavDeviceSourceSinkCtrlD0Ev=0x081c48d0 _ZN24CNavDeviceSourceSinkCtrl12processEventERK10CMostEvent=0x081c3f24 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CNavDeviceSourceSinkCtrl.h"

extern const CHBTraceInfo startResultTrace __asm__("d_09a75fe8");
extern const CHBTraceInfo eventTrace __asm__("d_09a75ff4");
extern const char startResultNotHandled[] __asm__("s_0940cfd4");
extern const char deviceActivated[] __asm__("s_0940cff4");
extern const char deviceDeactivated[] __asm__("s_0940d00c");
extern const char autoStatusError[] __asm__("s_0940d024");
extern const char unhandledReason[] __asm__("s_0940d04c");

void CNavDeviceSourceSinkCtrl::onStartResult(const CMostEvent &event)
{
    CHBTrace trace(&startResultTrace);
    const CMostEventMessage &message = event.m_message;
    if (message.m_functionId == 259)
        startSourceActivity(message.m_sender);
    else
        trace.error(startResultNotHandled, message.m_functionId);
}

void CNavDeviceSourceSinkCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&eventTrace);
    const CMostEventMessage &message = event.m_message;
    switch (message.m_opType) {
    case 12:
        trace.info(deviceActivated);
        activate();
        break;
    case 13:
        trace.info(deviceDeactivated);
        deactivate();
        break;
    case 8:
        onStartResult(event);
        break;
    case 16:
        trace.warning(autoStatusError, message.m_functionId);
        break;
    default:
        trace.warning(unhandledReason, message.m_opType);
        break;
    case 0:
    case 2:
    case 14:
        break;
    }
}
