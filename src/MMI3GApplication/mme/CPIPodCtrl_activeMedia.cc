/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPMediaSourceKeyD1Ev=0x091825ec _ZN18CPMediaBrowseStateC1Ev=0x08774138 _ZN18CPMediaBrowseStateD1Ev=0x08776de8 */
#include "CHBTrace.h"
#include "CPIPodCtrl.h"

enum EIPodStatus {
    IPOD_STATUS_INACTIVE = 1,
    IPOD_STATUS_ACTIVATING,
    IPOD_STATUS_RESTORING
};

class CIPodCtrlHead {
    int m_0[9];
};

class CPIPodAutoplayListener {
    int m_0;
};

class CIPodCtrlListeners : public CIPodCtrlHead, public CPIPodAutoplayListener {
};

extern const CHBTraceInfo traceSetActiveMedia __asm__("d_09cf8a10");
extern const char sTrue[] __asm__("s_095f48c8");
extern const char sFalse[] __asm__("s_095f48d0");
extern const char sSetActiveMedia[] __asm__("s_095f48d8");
extern const char sAlreadyActive[] __asm__("s_095f4928");
extern const char sIgnoreSecond[] __asm__("s_095f4974");

void CPIPodCtrl::requestSetActiveMedia(const CLastMode &lastMode)
{
    CHBTrace trace(&traceSetActiveMedia);
    trace.info(sSetActiveMedia, lastMode.m_0, lastMode.m_8, lastMode.m_48 ? sTrue : sFalse);
    if (m_data.getStatus() != IPOD_STATUS_INACTIVE && m_data.isEnabled() &&
        m_data.getMediumID() == lastMode.m_8 && m_data.getDeviceID() == lastMode.m_0) {
        trace.warning(sAlreadyActive, m_data.getMediumID(), m_data.getStatusName());
        if (m_data.getStatus() == IPOD_STATUS_RESTORING) {
            trace.warning(sIgnoreSecond, m_data.getStatusName());
            return;
        }
    }
    reset();
    m_data.setStatus(IPOD_STATUS_ACTIVATING);
    m_data.setLastMode(lastMode);
    ((CPMediaPlayerResponses *)m_responses)->responseSource(m_data.sourceKey());
    ((CPMediaPlayerResponses *)m_responses)->responseSlotType(m_data.getLastMode().contentFilter);
    CPMediaBrowseState state;
    getBrowseState(state);
    ((CPMediaPlayerResponses *)m_responses)->responseBrowseState(state);
    m_data.playbackModes().reset();
    CIPodCtrlListeners *listeners = (CIPodCtrlListeners *)this;
    CPIPodAutoplayListener *listener = listeners;
    m_autoplay.start(listener, playbackMode());
}
