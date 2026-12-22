/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementDevCtrl.h"

extern const CHBTraceInfo traceSwitchContext __asm__("d_09ce234c");
extern const char sSwitchPart1[] __asm__("s_095966a8");
extern const char sQueueSwitch[] __asm__("s_095966ec");
extern const char sQueueOverwritten[] __asm__("s_09596724");
extern const char sUndeclaredContext[] __asm__("s_0959679c");
extern const char sUndeclaredDisplay[] __asm__("s_09595d2c");
extern const char sAlreadyVisible[] __asm__("s_095967d4");

void CDisplayManagementDevCtrl::internalSwitchContext(const int &context, const int &display, const int &response)
{
    CHBTrace trace(&traceSwitchContext);
    trace.info(sSwitchPart1);
    if (m_switch.m_active) {
        trace.warning(sQueueSwitch, context, display);
        if (m_queuedSwitch.m_active)
            trace.error(sQueueOverwritten, m_switch.m_context, m_queuedSwitch.m_context, context);
        m_queuedSwitch.reset(0);
        m_queuedSwitch.m_active = 1;
        m_queuedSwitch.m_context = context;
        m_queuedSwitch.m_display = display;
        m_queuedSwitch.m_response = response;
        return;
    }
    m_switch.reset(m_switch.m_force);
    m_switch.m_active = 1;
    m_switch.m_context = context;
    m_switch.m_display = display;
    m_switch.m_response = response;
    CDisplayContext &newContext = getDisplayContext(context);
    if (newContext.getID() == -1 || context != newContext.getID()) {
        trace.error(sUndeclaredContext, context);
        requestFailed(REQUEST_SWITCH_CONTEXT);
        m_switch.reset(0);
        return;
    }
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sUndeclaredDisplay, display);
        requestFailed(REQUEST_SWITCH_CONTEXT);
        m_switch.reset(0);
        return;
    }
    if (context == screen.getContext() && !m_switch.m_force && screen.getOverride() == -1) {
        trace.warning(sAlreadyVisible, context, display);
        if (response == 1)
            responseSwitchContext(context, display);
        m_switch.reset(0);
        return;
    }
    m_switch.m_force = 0;
    if (m_pendingSource) {
        m_pendingSource = 0;
        m_pendingSink = 0;
    }
    m_switchStep = 1;
    routeVideo(newContext);
}
