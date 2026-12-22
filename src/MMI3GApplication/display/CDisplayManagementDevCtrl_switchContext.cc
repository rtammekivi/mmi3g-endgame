/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CDisplayManagementDevCtrl.h"

enum { VIDEO_SOURCE_DVD = 4, CONTEXT_NONE = 99, VIDEO_IN_ACTIVITY_EVENT = 0x80000003 };

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int lmgrShowDisplayables(const DisplayableID *ids, int count, int display) __asm__("FUN_085133f8");

extern const CHBTraceInfo traceSwitchContext __asm__("d_09ce234c");
extern const char sFile[] __asm__("s_09595a6c");
extern const char sSwitchPart2[] __asm__("s_0959695c");
extern const char sNoVideoManagement[] __asm__("s_09596994");
extern const char sDisplayableIsVideo[] __asm__("s_095969d0");
extern const char sRequestVideoFocus[] __asm__("s_09595e60");
extern const char sRequestInActivity[] __asm__("s_09596a00");
extern const char sSwitchPart3[] __asm__("s_09596810");
extern const char sNoMemory[] __asm__("s_09595de4");
extern const char sNoDisplayable[] __asm__("s_09596848");
extern const char sShowDisplayable[] __asm__("s_0959687c");
extern const char sSwitchTo[] __asm__("s_09596890");
extern const char sNotShown[] __asm__("s_095968b4");
extern const char sUpdateContext[] __asm__("s_095968f4");
extern const char sPendingSwitch[] __asm__("s_09596920");

void CDisplayManagementDevCtrl::routeVideo(CDisplayContext &context)
{
    CHBTrace trace(&traceSwitchContext);
    trace.info(sSwitchPart2);
    bool ready = true;
    for (int i = 0; i < context.count(); i++) {
        CDisplayable *displayable = context.getDisplayable(i);
        if (displayable->isExternalVideo()) {
            if (!m_videoManagementAvailable) {
                trace.error(sNoVideoManagement);
                m_switch.m_failed = 1;
                m_pendingSink = mapVideoSink(m_switch.m_display);
                m_pendingSource = mapVideoSource(displayable->getID());
                requestFailed(REQUEST_SWITCH_CONTEXT);
                break;
            }
            if (trace.isEnabled(64))
                trace.debug(sDisplayableIsVideo, displayableName(displayable->getID()));
            m_switch.m_source = mapVideoSource(displayable->getID());
            m_switch.m_sink = mapVideoSink(m_switch.m_display);
            trace.info(sRequestVideoFocus, m_switch.m_source, m_switch.m_sink);
            m_videoManagement->requestFocus(m_switch.m_source, m_switch.m_sink, 1);
            if (m_switch.m_source == VIDEO_SOURCE_DVD || m_switch.m_context == CONTEXT_NONE)
                break;
            m_videoManagement->subscribe(VIDEO_IN_ACTIVITY_EVENT, this);
            trace.info(sRequestInActivity, m_switch.m_source, m_switch.m_sink);
            m_videoManagement->requestInActivityDetection(m_switch.m_source, m_switch.m_sink);
            ready = false;
            break;
        }
    }
    if (ready)
        showContext();
}

void CDisplayManagementDevCtrl::showContext()
{
    CHBTrace trace(&traceSwitchContext);
    trace.info(sSwitchPart3);
    CDisplayContext &context = getDisplayContext(m_switch.m_context);
    CDisplay &screen = getDisplay(m_switch.m_display);
    DisplayableID *ids = new DisplayableID[context.count()];
    if (!ids) {
        trace.error(sNoMemory);
        requestFailed(REQUEST_SWITCH_CONTEXT);
        m_switch.reset(1);
        return;
    }
    for (int i = 0; i < context.count(); i++) {
        CDisplayable *displayable = context.getDisplayable(i);
        if (!displayable)
            hbCheckFailed(1552, sFile, sNoDisplayable);
        DisplayableID &entry = ids[i];
        entry = displayable->getID();
        if (trace.isEnabled(64))
            trace.debug(sShowDisplayable, displayableName(displayable->getID()));
    }
    if (trace.isEnabled(64))
        trace.debug(sSwitchTo, context.getID(), screen.getID());
    int error = lmgrShowDisplayables(ids, context.count(), screen.getID());
    if (error) {
        trace.error(sNotShown, lmgrErrorNames[error]);
        m_switch.m_failed = 1;
        requestFailed(REQUEST_SWITCH_CONTEXT);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sUpdateContext, context.getID(), screen.getID());
        screen.setContext(context.getID());
        if (m_switch.m_response == 1) {
            if (m_switch.m_failed)
                requestFailed(REQUEST_SWITCH_CONTEXT);
            else
                responseSwitchContext(context.getID(), screen.getID());
        }
    }
    delete[] ids;
    m_switch.reset(m_switch.m_failed);
    if (m_queuedSwitch.m_active) {
        int nextContext = m_queuedSwitch.m_context;
        int nextDisplay = m_queuedSwitch.m_display;
        int nextResponse = m_queuedSwitch.m_response;
        m_queuedSwitch.reset(0);
        trace.info(sPendingSwitch, nextContext, nextDisplay);
        internalSwitchContext(nextContext, nextDisplay, nextResponse);
    }
}
