/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV13CGNavAppADRSM=0x093fd468 _ZN10CGNavAppSMC2EP12CGNavAppBase=0x08150b8c _ZN20CGNavAppADRInterfaceC2Ev=0x08150bf0 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN13CGNavAppADRSMC2EP12CGNavAppBasei=0x08150c08 _ZN13CGNavAppADRSMC1EP12CGNavAppBasei=0x08150d00 */
#include "CGNavAppADRSM.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db4c");
extern const char s_AudioManagementDevCtrl[] __asm__("s_093fd4e4");
extern const char s_CGNavAppADRSM_created[] __asm__("s_093fd4fc");
extern const char s_Received_repeat_demute[] __asm__("s_093fd53c");
extern const char s_Received_setMode_mode[] __asm__("s_093fd558");
extern const char s_Save_adrMode_navigation_not_operable_yet[] __asm__("s_093fd578");
extern const char s_processADRMode_mode[] __asm__("s_093fd5a4");
extern const char s_Receveid_EVENT_BOOTSTRAP_WAITONDISCLAIMER[] __asm__("s_093fd5c0");
extern const char s_Receveid_EVENT_BOOTSTRAP_DONE[] __asm__("s_093fd5ec");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_AFA_Req[] __asm__("s_093fd60c");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_AFA[] __asm__("s_093fd64c");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa[] __asm__("s_093fd690");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN[] __asm__("s_093fd6d8");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa[] __asm__("s_093fd724");
extern const char s_Warning_Could_not_read_SGNav_AFA_RequestAudio[] __asm__("s_093fd76c");
extern const char s_Received_ADR_RequestAudio[] __asm__("s_093fd79c");
extern const char s_Calling_requestRequestAudioFocus[] __asm__("s_093fd7bc");
extern const char s_Warning_Could_not_read_SGNav_AFA_Speaking[] __asm__("s_093fd7e0");
extern const char s_Audio_source_was_requested_but_AFA_Speaking_did[] __asm__("s_093fd80c");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_AFA_Spe[] __asm__("s_093fd850");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_AFA_[] __asm__("s_093fd88c");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_[] __asm__("s_093fd8cc");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_[] __asm__("s_093fd910");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_[] __asm__("s_093fd958");
extern const char s_Received_ADR_Speaking[] __asm__("s_093fd99c");
extern const char s_Calling_requestReleaseAudioFocus[] __asm__("s_093fd9b8");
extern const char s_Warning_Unprocessed_event_event_id[] __asm__("s_093fd9dc");

CGNavAppADRSM::CGNavAppADRSM(CGNavAppBase *app, int useAudioManagement)
    : CGNavAppSM(app), m_audioManagement(useAudioManagement ? CNavAudioManagementProxy::get(s_AudioManagementDevCtrl) : 0), m_isRepeatRequested(0), m_isRepeatActive(0), m_mode(ADR_ON), m_isOperable(0), m_isAudioRequested(0)
{
    CHBTrace trace(&s_trace);
    m_app->navDevCtrl()->requestNotification(0xc0000008, this);
    m_app->navDevCtrl()->requestNotification(0xc0000009, this);
    TRACE_DEBUG((s_CGNavAppADRSM_created));
    m_app->onAdrModeChanged(m_mode);
}

void CGNavAppADRSM::repeat(int isDemuted)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Received_repeat_demute, isDemuted));
    if (isModeOn() && isDemuted) {
        m_app->navDevCtrl()->muteADR(0);
        m_mode = ADR_ON;
        m_app->onAdrModeChanged(m_mode);
    } else {
        m_app->navDevCtrl()->requestAFA_Demute();
    }
    m_app->navDevCtrl()->requestAFA_Repeat();
    m_isRepeatRequested = 1;
}

void CGNavAppADRSM::setMode(const int &mode)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Received_setMode_mode, adrModeName(mode), mode));
    if (m_isOperable) {
        processMode(mode);
        m_mode = mode;
    } else {
        TRACE_DEBUG((s_Save_adrMode_navigation_not_operable_yet));
        m_mode = mode;
    }
    m_app->onAdrModeChanged(m_mode);
}

void CGNavAppADRSM::processMode(const int &mode)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_processADRMode_mode, adrModeName(mode), mode));
    switch (mode) {
    case ADR_OFF:
    case ADR_MUTED:
        m_app->navDevCtrl()->muteADR(1);
        break;
    case ADR_ON:
        m_app->navDevCtrl()->muteADR(0);
        break;
    }
}

void CGNavAppADRSM::onBootstrapEvent(int event)
{
    CHBTrace trace(&s_trace);
    switch (event) {
    case EVENT_BOOTSTRAP_WAITONDISCLAIMER:
    case EVENT_BOOTSTRAP_DONE:
        if (event == EVENT_BOOTSTRAP_WAITONDISCLAIMER)
            TRACE_DEBUG((s_Receveid_EVENT_BOOTSTRAP_WAITONDISCLAIMER));
        else
            TRACE_DEBUG((s_Receveid_EVENT_BOOTSTRAP_DONE));
        if (!m_isOperable) {
            m_isOperable = 1;
            switch (m_mode) {
            case ADR_OFF:
            case ADR_MUTED:
                processMode(m_mode);
                break;
            }
        }
        return;
    }
}

void CGNavAppADRSM::processEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&s_trace);
    if (event.m_id == 0xc0000009) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_AFA_Req, s_Received_event_type_RESULT_INVALID_for_SGNav_AFA, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa);
        int state;
        int isRequested = m_app->navDevCtrl()->getAFA_RequestAudio(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_AFA_RequestAudio);
        if (state == NAV_STATE_VALID) {
            TRACE_DEBUG((s_Received_ADR_RequestAudio, isRequested));
            if (isRequested == 1) {
                TRACE_DEBUG((s_Calling_requestRequestAudioFocus));
                m_isAudioRequested = 1;
                if (m_audioManagement)
                    m_audioManagement->requestConnection(m_isRepeatRequested ? 49 : 48, 0);
                if (m_isRepeatRequested) {
                    m_isRepeatRequested = 0;
                    m_isRepeatActive = 1;
                }
            } else if (m_isAudioRequested) {
                int state;
                int isSpeaking = m_app->navDevCtrl()->getAFA_Speaking(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_AFA_Speaking);
                if (state == NAV_STATE_VALID) {
                    if (!isSpeaking && m_isAudioRequested) {
                        trace.warning(s_Audio_source_was_requested_but_AFA_Speaking_did);
                        releaseAudioFocus();
                    }
                }
            }
            return;
        }
    }
    if (event.m_id == 0xc0000008) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_AFA_Spe, s_Received_event_type_RESULT_INVALID_for_SGNav_AFA_, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_);
        int state;
        int isSpeaking = m_app->navDevCtrl()->getAFA_Speaking(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_AFA_Speaking);
        if (state == NAV_STATE_VALID) {
            TRACE_DEBUG((s_Received_ADR_Speaking, isSpeaking));
            m_app->setSpeaking(isSpeaking);
            if (!isSpeaking) {
                TRACE_DEBUG((s_Calling_requestReleaseAudioFocus));
                releaseAudioFocus();
            }
            return;
        }
    }
    trace.warning(s_Warning_Unprocessed_event_event_id, event.m_id);
}
