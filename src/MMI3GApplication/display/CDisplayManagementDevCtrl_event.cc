/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementDevCtrl.h"

enum { EVENT_CONNECTED = 11, EVENT_DISCONNECTED = 12, RESULT_NOTIFICATION = 514, STATE_VALID = 2, SIGNAL_DETECTED = 2 };
enum { UPDATE_AVAILABLE = 0xc0000000, UPDATE_VIDEO_IN_ACTIVITY = 0x80000003 };
enum { DETECTION_RETRIES = 4, DETECTION_WAIT = 50 };

const char *signalStatusName(const int &status) __asm__("FUN_085e665c");
const char *signalErrorName(const int &error) __asm__("FUN_08429668");
const char *signalColorName(const int &color) __asm__("FUN_085e66a8");
const char *signalFrequencyName(const int &frequency) __asm__("FUN_085e66f8");

extern const int noContext __asm__("d_09598810");
extern const CHBTraceInfo traceOnTimer __asm__("d_09ce24c0");
extern const CHBTraceInfo traceOnIOController __asm__("d_09ce249c");
extern const CHBTraceInfo traceOnVideoManagement __asm__("d_09ce24a8");
extern const CHBTraceInfo traceRestoreContext __asm__("d_09ce2358");
extern const char sFadeComplete[] __asm__("s_095958d8");
extern const char sNoSwitch[] __asm__("s_09595900");
extern const char sRetry[] __asm__("s_0959593c");
extern const char sConnected[] __asm__("s_09595980");
extern const char sDisconnected[] __asm__("s_095959a4");
extern const char sUnknownReason[] __asm__("s_095959cc");
extern const char sUndeclaredDisplay[] __asm__("s_09595d2c");
extern const char sNoContext[] __asm__("s_09596cc4");
extern const char sRestoreSplashscreen[] __asm__("s_09596cec");
extern const char sTrue[] __asm__("s_09596a58");
extern const char sFalse[] __asm__("s_09596a60");
extern const char sAvailable[] __asm__("s_09596a68");
extern const char sPendingFocus[] __asm__("s_09596a94");
extern const char sActivityResult[] __asm__("s_09596af4");
extern const char sSignal[] __asm__("s_09596b28");
extern const char sDetected[] __asm__("s_09596b58");
extern const char sNotDetected[] __asm__("s_09596bb0");
extern const char sTimerActive[] __asm__("s_09596bf8");
extern const char sStartWait[] __asm__("s_09596c38");
extern const char sDetectionFailed[] __asm__("s_09596c5c");
extern const char sUnknownUpdate[] __asm__("s_09596c90");

void CDisplayManagementDevCtrl::processTimerEvent(const CTimerEvent &event)
{
    CHBTrace trace(&traceOnTimer);
    if (isSameTimer(event.m_timer, m_fadeTimer)) {
        const DisplayableID &id = m_fade.m_displayable;
        int opacity = m_fade.m_opacity + m_fade.m_step;
        requestSetOpacity(id, m_fade.m_display, opacity);
        m_fade.m_mutex.lock(-1);
        m_fade.m_opacity = opacity;
        m_fade.m_steps--;
        m_fade.m_mutex.unlock();
        if (m_fade.m_steps == 0) {
            if (trace.isEnabled(64))
                trace.debug(sFadeComplete, displayableName(id));
            responseFadeComplete(m_fade.m_displayable, m_fade.m_display);
        }
        return;
    }
    if (isSameTimer(event.m_timer, m_switchTimer)) {
        stopTimer(m_switchTimer);
        if (!m_switch.m_active) {
            trace.error(sNoSwitch);
            return;
        }
        trace.info(sRetry);
        m_videoManagement->requestInActivityDetection(m_switch.m_source, m_switch.m_sink);
    }
}

void CDisplayManagementDevCtrl::processLogDevInfoEvent(const CConsumerEvent &event)
{
    CHBTrace trace(&traceOnIOController);
    switch (event.m_reason) {
    case EVENT_CONNECTED:
        trace.info(sConnected);
        m_ioControllerConnected = 1;
        break;
    case EVENT_DISCONNECTED:
        trace.info(sDisconnected);
        m_ioControllerConnected = 0;
        break;
    default:
        trace.info(sUnknownReason, event.m_reason);
        break;
    }
}

void CDisplayManagementDevCtrl::processVideoManagementEvent(const CConsumerEvent &event)
{
    CHBTrace trace(&traceOnVideoManagement);
    unsigned updateID = event.m_updateID;
    int result = event.m_result;
    switch (updateID) {
    case UPDATE_AVAILABLE: {
        int state = m_videoManagement->getState();
        int available = m_videoManagement->getAvailable();
        if (result == RESULT_NOTIFICATION) {
            if (state == STATE_VALID) {
                trace.info(sAvailable, available ? sTrue : sFalse);
                m_videoManagementAvailable = available;
                if (available) {
                    if (m_pendingSource) {
                        trace.info(sPendingFocus);
                        m_videoManagement->requestFocus(m_pendingSource, m_pendingSink, 1);
                        m_pendingSink = 0;
                        m_pendingSource = 0;
                    }
                    if (!m_switchStep)
                        switchContext(noContext, 0, 0);
                }
            }
        }
        break;
    }
    case UPDATE_VIDEO_IN_ACTIVITY: {
        trace.info(sActivityResult);
        int status = m_videoManagement->getSignalStatus();
        int error = m_videoManagement->getSignalError();
        int color = m_videoManagement->getSignalColor();
        int frequency = m_videoManagement->getSignalFrequency();
        if (trace.isEnabled(64))
            trace.debug(sSignal, signalStatusName(status), signalErrorName(error), signalColorName(color), signalFrequencyName(frequency));
        if (status == SIGNAL_DETECTED) {
            trace.info(sDetected);
            m_videoManagement->unsubscribe(updateID, this);
            showContext();
        } else {
            trace.info(sNotDetected);
            if (m_switchTimer->isActive())
                trace.error(sTimerActive);
            if (m_switch.m_retries <= DETECTION_RETRIES) {
                m_switch.m_retries++;
                trace.info(sStartWait);
                m_switchTimer->start(DETECTION_WAIT, 1);
            } else {
                trace.warning(sDetectionFailed, DETECTION_RETRIES + 2, DETECTION_WAIT);
                m_videoManagement->unsubscribe(updateID, this);
                m_switch.m_failed = 1;
                showContext();
            }
        }
        break;
    }
    default:
        trace.info(sUnknownUpdate, updateID);
        break;
    }
}

void CDisplayManagementDevCtrl::requestRestoreContext(const int &display)
{
    CHBTrace trace(&traceRestoreContext);
    CDisplay &screen = getDisplay(display);
    if (screen.getID() == -1) {
        trace.error(sUndeclaredDisplay, display);
        requestFailed(REQUEST_RESTORE_CONTEXT);
        return;
    }
    if (screen.getOverride() == -1) {
        trace.info(sNoContext, display);
        return;
    }
    if (screen.getContext() == -1 || getDisplayContext(screen.getContext()).getID() == -1) {
        trace.info(sRestoreSplashscreen, display);
        requestShowDisplayable(DISPLAYABLE_SPLASHSCREEN, display);
        return;
    }
    switchContext(screen.getContext(), display, 0);
}
