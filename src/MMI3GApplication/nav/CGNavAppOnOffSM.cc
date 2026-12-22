/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV15CGNavAppOnOffSM=0x093f8dbc _ZN10CGNavAppSMC2EP12CGNavAppBase=0x08150b8c _ZN22CGNavAppOnOffInterfaceC2Ev=0x08144da8 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CGNavAppOnOffSMC1EP12CGNavAppBaseii=0x08144f2c _ZN15CGNavAppOnOffSMC2EP12CGNavAppBaseii=0x08144dc0 */
#include "CGNavAppOnOffSM.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db1c");
extern const char s_CGNavAppOnOffSM_created[] __asm__("s_093f8e60");
extern const char s_Entering_confirmDisclaimer[] __asm__("s_093f8e94");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_RG_Rest[] __asm__("s_093f8ecc");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_RG[] __asm__("s_093f8f24");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa[] __asm__("s_093f8f80");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN[] __asm__("s_093f8fe0");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa[] __asm__("s_093f9044");
extern const char s_Warning_Could_not_read_SGNav_ResultCode[] __asm__("s_093f90a4");
extern const char s_Warning_Could_not_restart_guidance[] __asm__("s_093f90d0");
extern const char s_Warning_Could_not_read_SGNav_UsedOvergivenRoute[] __asm__("s_093f90f4");
extern const char s_Warning_Restarting_from_nobss_failed[] __asm__("s_093f9128");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Nav[] __asm__("s_093f9150");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_ETC[] __asm__("s_093f918c");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_[] __asm__("s_093f91cc");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_[] __asm__("s_093f9210");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_[] __asm__("s_093f9258");
extern const char s_Warning_Could_not_read_SGNav_ETC_NavState[] __asm__("s_093f929c");
extern const char s_Received_ETC_NavState[] __asm__("s_093f92c8");
extern const char s_Nav_is_operable_persistence_data_is_read_Startin[] __asm__("s_093f92e4");
extern const char s_Error_Nav_is_operable_but_persistence_data_could[] __asm__("s_093f9330");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Lo[] __asm__("s_093f9390");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LAN[] __asm__("s_093f93d0");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa__[] __asm__("s_093f9414");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN__[] __asm__("s_093f945c");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa__[] __asm__("s_093f94a4");
extern const char s_Warning_Could_not_read_SGNav_LANG_LoadStatus[] __asm__("s_093f94ec");
extern const char s_Received_LANG_LoadStatus[] __asm__("s_093f951c");
extern const char s_Bootstrap_Language_loaded[] __asm__("s_093f953c");
extern const char s_Warning_Loading_of_language_failed[] __asm__("s_093f9558");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu[] __asm__("s_093f9584");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LAN_[] __asm__("s_093f95c8");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa___[] __asm__("s_093f9610");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN___[] __asm__("s_093f965c");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa___[] __asm__("s_093f96ac");
extern const char s_Warning_Could_not_read_SGNav_LANG_CurrentLanguag[] __asm__("s_093f96f8");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu_[] __asm__("s_093f972c");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LAN__[] __asm__("s_093f9770");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa____[] __asm__("s_093f97b8");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN____[] __asm__("s_093f9808");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa____[] __asm__("s_093f9858");
extern const char s_Warning_Could_not_read_SGNav_LANG_CurrentSpeaker[] __asm__("s_093f98a8");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Met[] __asm__("s_093f98e0");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_ETC_[] __asm__("s_093f9920");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_____[] __asm__("s_093f9964");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_____[] __asm__("s_093f99ac");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_____[] __asm__("s_093f99f8");
extern const char s_Warning_Could_not_read_SGNav_ETC_MetricSystem[] __asm__("s_093f9a40");
extern const char s_Received_ETC_MetricSystem[] __asm__("s_093f9a70");
extern const char s_Warning_Loading_of_metrical_system_failed_ms[] __asm__("s_093f9a94");
extern const char s_Bootstrap_Metrical_system_set[] __asm__("s_093f9acc");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Dem[] __asm__("s_093f9aec");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_ETC__[] __asm__("s_093f9b2c");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa______[] __asm__("s_093f9b70");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN______[] __asm__("s_093f9bbc");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa______[] __asm__("s_093f9c08");
extern const char s_Warning_Could_not_read_SGNav_ETC_DemoModeState[] __asm__("s_093f9c54");
extern const char s_Received_ETC_DemoModeState[] __asm__("s_093f9c88");
extern const char s_Bootstrap_Demo_mode_is_set_to[] __asm__("s_093f9ca8");
extern const char s_Warning_Can_t_set_demo_mode_to[] __asm__("s_093f9ccc");
extern const char s_Warning_Unprocessed_event_event_id[] __asm__("s_093f9cf0");
extern const char s_runBootstrap[] __asm__("s_093f9d18");
extern const char s_Bootstrap_Waiting_for_disclaimer[] __asm__("s_093f9d28");
extern const char s_Load_language[] __asm__("s_093f9d4c");
extern const char s_Warning_Could_not_read_SGNav_LANG_LoadProgress[] __asm__("s_093f9d5c");
extern const char s_Bootstrap_Current_language_speakerId_status_desi[] __asm__("s_093f9d90");
extern const char s_Bootstrap_Set_Language_to_speaker_speakerId[] __asm__("s_093f9de8");
extern const char s_Bootstrap_No_need_to_change_language_to[] __asm__("s_093f9e24");
extern const char s_not_able_to_load_language_waiting_for_LANG_Curre[] __asm__("s_093f9e54");
extern const char s_Load_metric_system[] __asm__("s_093f9eb4");
extern const char s_Bootstrap_Current_metric_system_desired_metric_s[] __asm__("s_093f9ec8");
extern const char s_Bootstrap_Set_MetricSystem_to[] __asm__("s_093f9f10");
extern const char s_Bootstrap_No_need_to_change_metric_system_to[] __asm__("s_093f9f38");
extern const char s_Set_demo_mode[] __asm__("s_093f9f70");
extern const char s_Bootstrap_Current_state_of_demo_mode_desired_sta[] __asm__("s_093f9f80");
extern const char s_SOB[] __asm__("s_093f9fbc");
extern const char s_ZF[] __asm__("s_093f9fc0");
extern const char s_Bootstrap_Set_demo_Mode_to[] __asm__("s_093f9fc4");
extern const char s_Bootstrap_No_need_to_change_demo_mode_to[] __asm__("s_093f9fe8");
extern const char s_muteADR[] __asm__("s_093fa018");
extern const char s_Bootstrap_Mute_ADR[] __asm__("s_093fa020");
extern const char s_do_not_mute_ADR[] __asm__("s_093fa034");
extern const char s_bootstrapDone[] __asm__("s_093fa044");
extern const char s_Bootstrap_completed_set_SGNavApp_ETC_Operable_to[] __asm__("s_093fa054");
extern const char s_IPNavPersistenceCtrlClient_processEvent_called[] __asm__("s_093fa0a8");
extern const char s_format[] __asm__("s_093fa0dc");
extern const char s_Persistence_data_could_not_be_loaded_persistence[] __asm__("s_093fa0e0");
extern const char s_Persistence_data_loaded_persistence_ctrl_is[] __asm__("s_093fa120");
extern const char s_Persistence_data_is_read_nav_is_operable_startin[] __asm__("s_093fa154");
extern const char s_restartGuidance[] __asm__("s_093fa1a0");
extern const char s_Bootstrap_Waiting_for_resume_guidance_informatio[] __asm__("s_093fa1b0");
extern const char s_Bootstrap_Do_not_resume_gudaince[] __asm__("s_093fa1e4");
extern const char s_Bootstrap_Resuming_the_guidance_route_handle[] __asm__("s_093fa208");
extern const char s_Bootstrap_Current_route[] __asm__("s_093fa23c");
extern const char s_Traveled[] __asm__("s_093fa258");
extern const char s_Name_Route_Options[] __asm__("s_093fa264");
extern const char s_format_[] __asm__("s_093fa298");
extern const char s_isGuidanceActive_returned_false_do_not_restart_t[] __asm__("s_093fa2a0");
CNavStringList &indentLines(CNavStringList &lines, const CHBString &first, const CHBString &other, int count) __asm__("FUN_08339ba0");

CGNavAppOnOffSM::CGNavAppOnOffSM(CGNavAppBase *app, int isDisclaimerPending, int isGuidanceResumed)
    : CGNavAppSM(app), m_state(STATE_OFF), m_36(0), m_isNavOperable(0), m_isPersistenceRead(0), m_isDisclaimerPending(isDisclaimerPending), m_isGuidanceResumed(isGuidanceResumed), m_hasLanguage(0), m_hasSpeakerId(0)
{
    CHBTrace trace(&s_trace);
    m_app->navDevCtrl()->requestNotification(0xc0000006, this);
    m_app->navDevCtrl()->requestNotification(0xc000001f, this);
    m_app->navDevCtrl()->requestNotification(0xc000001d, this);
    m_app->navDevCtrl()->requestNotification(0xc000002a, this);
    m_app->navDevCtrl()->requestNotification(0xc0000011, this);
    m_app->navDevCtrl()->requestNotification(0xc0000012, this);
    m_app->persistenceCtrl()->addClient(this);
    m_app->setStarting(1);
    m_app->setDisclaimerPending(m_isDisclaimerPending);
    if (m_isGuidanceResumed)
        m_resume = RESUME_GUIDANCE;
    else
        m_resume = RESUME_UNKNOWN;
    TRACE_DEBUG((s_CGNavAppOnOffSM_created));
}

void CGNavAppOnOffSM::confirmDisclaimer()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Entering_confirmDisclaimer));
    m_isDisclaimerPending = 0;
    if (m_state == STATE_DISCLAIMER) {
        m_app->setDisclaimerPending(m_isDisclaimerPending);
        restartGuidance();
    }
}

void CGNavAppOnOffSM::resumeGuidance(const int &isResumed)
{
    if (isResumed)
        m_resume = RESUME_GUIDANCE;
    else
        m_resume = RESUME_NOTHING;
    if (m_state == STATE_GUIDANCE)
        restartGuidance();
}

void CGNavAppOnOffSM::processEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&s_trace);
    CHBString text;
    if (event.m_id == 0x80000013) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_RG_Rest, s_Received_event_type_RESULT_INVALID_for_SGNav_RG, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa);
    }
    if (event.m_id == 0x80000013) {
        int state;
        const int &result = m_app->navDevCtrl()->getResultCode(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ResultCode);
        if (state == NAV_STATE_VALID) {
            if (result) {
                text.format(s_Warning_Could_not_restart_guidance);
                logStartup(text);
                runBootstrap();
                return;
            }
            int state;
            int isUsed = m_app->navDevCtrl()->getUsedOvergivenRoute(state);
            NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_UsedOvergivenRoute);
            if (state == NAV_STATE_VALID) {
                if (isUsed) {
                    text.format(s_Warning_Restarting_from_nobss_failed);
                    logStartup(text);
                    m_app->guidanceCtrl()->restartAborted();
                }
                runBootstrap();
                return;
            }
        }
    }
    if (event.m_id == 0xc0000006) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Nav, s_Received_event_type_RESULT_INVALID_for_SGNav_ETC, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_);
        int state;
        int navState = m_app->navDevCtrl()->getETC_NavState(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_NavState);
        if (state == NAV_STATE_VALID) {
            TRACE_DEBUG((s_Received_ETC_NavState, navState));
            m_isNavOperable = navState == 2 && m_state == STATE_DONE;
            m_app->setNavOperable(m_isNavOperable);
            if (navState == 2) {
                if (m_state == STATE_OFF) {
                    if (m_isPersistenceRead) {
                        text.format(s_Nav_is_operable_persistence_data_is_read_Startin);
                        logStartup(text);
                        runBootstrap();
                    } else {
                        text.format(s_Error_Nav_is_operable_but_persistence_data_could);
                        logStartup(text);
                    }
                }
            } else if (m_state != STATE_OFF) {
                setState(STATE_OFF);
            }
            return;
        }
    }
    if (event.m_id == 0xc000001f) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Lo, s_Received_event_type_RESULT_INVALID_for_SGNav_LAN, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa__, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN__, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa__);
        int state;
        int loadStatus = m_app->navDevCtrl()->getLANG_LoadStatus(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_LoadStatus);
        if (state == NAV_STATE_VALID) {
            TRACE_DEBUG((s_Received_LANG_LoadStatus, languageLoadStatusName(loadStatus), loadStatus));
            if (m_state == STATE_LANGUAGE) {
                if (loadStatus == 2) {
                    text.format(s_Bootstrap_Language_loaded);
                    logStartup(text);
                    runBootstrap();
                } else if (loadStatus == 3) {
                    text.format(s_Warning_Loading_of_language_failed, navLanguageName(m_app->settings()->getLanguage()), m_app->settings()->getLanguage());
                    logStartup(text);
                    runBootstrap();
                }
            }
            return;
        }
    }
    if (event.m_id == 0xc000001d) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu, s_Received_event_type_RESULT_INVALID_for_SGNav_LAN_, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa___, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN___, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa___);
        int state;
        int language = m_app->navDevCtrl()->getLANG_CurrentLanguage(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentLanguag);
        if (state == NAV_STATE_VALID) {
            if (language) {
                m_hasLanguage = 1;
                if (m_state == STATE_WAIT_FOR_LANGUAGE)
                    loadLanguage();
            }
            return;
        }
    }
    if (event.m_id == 0xc000002a) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu_, s_Received_event_type_RESULT_INVALID_for_SGNav_LAN__, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa____, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN____, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa____);
        int state;
        int speakerId = m_app->navDevCtrl()->getLANG_CurrentSpeakerId(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentSpeaker);
        if (state == NAV_STATE_VALID) {
            if (speakerId) {
                m_hasSpeakerId = 1;
                if (m_state == STATE_WAIT_FOR_LANGUAGE)
                    loadLanguage();
            }
            return;
        }
    }
    if (event.m_id == 0xc0000011) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Met, s_Received_event_type_RESULT_INVALID_for_SGNav_ETC_, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_____, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_____, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_____);
        int state;
        int metricSystem = m_app->navDevCtrl()->getETC_MetricSystem(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_MetricSystem);
        if (state == NAV_STATE_VALID) {
            TRACE_DEBUG((s_Received_ETC_MetricSystem, navMetricSystemName(metricSystem), metricSystem));
            if (m_state == STATE_METRIC_SYSTEM) {
                if (metricSystem != m_app->settings()->getMetricSystem()) {
                    text.format(s_Warning_Loading_of_metrical_system_failed_ms, navMetricSystemName(metricSystem), metricSystem);
                    logStartup(text);
                } else {
                    text.format(s_Bootstrap_Metrical_system_set);
                    logStartup(text);
                }
                runBootstrap();
            }
            return;
        }
    }
    if (event.m_id == 0xc0000012) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Dem, s_Received_event_type_RESULT_INVALID_for_SGNav_ETC__, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa______, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN______, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa______);
        int state;
        int demoMode = m_app->navDevCtrl()->getETC_DemoModeState(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_DemoModeState);
        if (state == NAV_STATE_VALID) {
            TRACE_DEBUG((s_Received_ETC_DemoModeState, demoMode));
            if (m_state == STATE_DEMO_MODE) {
                trace.info(s_Bootstrap_Demo_mode_is_set_to, demoMode);
                if (demoMode != m_app->settings()->getDemoMode()) {
                    text.format(s_Warning_Can_t_set_demo_mode_to, demoMode);
                    logStartup(text);
                }
                runBootstrap();
            }
            return;
        }
    }
    trace.warning(s_Warning_Unprocessed_event_event_id, event.m_id);
}

void CGNavAppOnOffSM::runBootstrap()
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_runBootstrap));
    switch (m_state) {
    case STATE_OFF:
        loadLanguage();
        break;
    case STATE_LANGUAGE:
        loadMetricSystem();
        break;
    case STATE_METRIC_SYSTEM:
        loadDemoMode();
        break;
    case STATE_DEMO_MODE:
        if (!m_isDisclaimerPending) {
            muteADR();
        } else {
            text.format(s_Bootstrap_Waiting_for_disclaimer);
            logStartup(text);
            m_app->setOperable(0);
            setState(STATE_DISCLAIMER);
        }
        break;
    case STATE_DISCLAIMER:
        muteADR();
        break;
    case STATE_MUTE_ADR:
        restartGuidance();
        break;
    case STATE_GUIDANCE:
        bootstrapDone();
        break;
    }
}

void CGNavAppOnOffSM::loadLanguage()
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_Load_language));
    setState(STATE_LANGUAGE);
    if (m_hasSpeakerId && m_hasLanguage) {
        int progressState;
        int progress = m_app->navDevCtrl()->getLANG_LoadProgress(progressState);
        NAV_CHECK_STATE(progressState, s_Warning_Could_not_read_SGNav_LANG_LoadProgress);
        int state;
        int language = m_app->navDevCtrl()->getLANG_CurrentLanguage(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentLanguag);
        if (state == NAV_STATE_VALID) {
            int state;
            int speakerId = m_app->navDevCtrl()->getLANG_CurrentSpeakerId(state);
            NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentSpeaker);
            if (state == NAV_STATE_VALID) {
                TRACE_DEBUG((s_Bootstrap_Current_language_speakerId_status_desi, navLanguageName(language), language, speakerId, progress, navLanguageName(m_app->settings()->getLanguage()), m_app->settings()->getLanguage()));
                if (progress != 255 || language != m_app->settings()->getLanguage() || (m_app->settings()->getSpeakerType() == 3 && m_app->settings()->getSpeakerId() != speakerId) || m_app->settings()->getSpeakerType() != 0) {
                    text.format(s_Bootstrap_Set_Language_to_speaker_speakerId, navLanguageName(m_app->settings()->getLanguage()), m_app->settings()->getLanguage(), m_app->settings()->getSpeakerType(), m_app->settings()->getSpeakerId());
                    logStartup(text);
                    m_app->navDevCtrl()->setSpeaker(m_app->settings()->getLanguage(), m_app->settings()->getSpeakerType(), m_app->settings()->getSpeakerId());
                    return;
                }
                text.format(s_Bootstrap_No_need_to_change_language_to, navLanguageName(m_app->settings()->getLanguage()), m_app->settings()->getLanguage());
                logStartup(text);
            }
        }
    } else {
        trace.warning(s_not_able_to_load_language_waiting_for_LANG_Curre, m_hasLanguage, m_hasSpeakerId);
        m_state = STATE_WAIT_FOR_LANGUAGE;
        return;
    }
    runBootstrap();
}

void CGNavAppOnOffSM::loadMetricSystem()
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_Load_metric_system));
    setState(STATE_METRIC_SYSTEM);
    int state;
    int metricSystem = m_app->navDevCtrl()->getETC_MetricSystem(state);
    NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_MetricSystem);
    if (state == NAV_STATE_VALID) {
        TRACE_DEBUG((s_Bootstrap_Current_metric_system_desired_metric_s, navMetricSystemName(metricSystem), metricSystem, navMetricSystemName(m_app->settings()->getMetricSystem()), m_app->settings()->getMetricSystem()));
        if (m_app->settings()->getMetricSystem() != metricSystem) {
            text.format(s_Bootstrap_Set_MetricSystem_to, navMetricSystemName(m_app->settings()->getMetricSystem()), m_app->settings()->getMetricSystem());
            logStartup(text);
            m_app->navDevCtrl()->setMetricSystem(m_app->settings()->getMetricSystem());
            return;
        }
        text.format(s_Bootstrap_No_need_to_change_metric_system_to, navMetricSystemName(m_app->settings()->getMetricSystem()), m_app->settings()->getMetricSystem());
        logStartup(text);
    }
    runBootstrap();
}

void CGNavAppOnOffSM::loadDemoMode()
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_Set_demo_mode));
    setState(STATE_DEMO_MODE);
    int state;
    int demoMode = m_app->navDevCtrl()->getETC_DemoModeState(state);
    NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_DemoModeState);
    if (state == NAV_STATE_VALID) {
        TRACE_DEBUG((s_Bootstrap_Current_state_of_demo_mode_desired_sta, demoMode, m_app->settings()->getDemoMode()));
        if (demoMode != m_app->settings()->getDemoMode()) {
            text.format(s_Bootstrap_Set_demo_Mode_to, m_app->settings()->getDemoMode(), m_app->demoSpeed() ? s_SOB : s_ZF);
            logStartup(text);
            m_app->navDevCtrl()->setDemoMode(m_app->settings()->getDemoMode(), m_app->demoSpeed());
            return;
        }
        text.format(s_Bootstrap_No_need_to_change_demo_mode_to, m_app->settings()->getDemoMode());
        logStartup(text);
    }
    runBootstrap();
}

void CGNavAppOnOffSM::muteADR()
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_muteADR));
    setState(STATE_MUTE_ADR);
    if (m_app->audioCtrl()->mode() == 0 || m_app->audioCtrl()->mode() == 1) {
        text.format(s_Bootstrap_Mute_ADR);
        logStartup(text);
        m_app->navDevCtrl()->muteADR(1);
        runBootstrap();
    } else {
        TRACE_DEBUG((s_do_not_mute_ADR));
        runBootstrap();
    }
}

void CGNavAppOnOffSM::bootstrapDone()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_bootstrapDone));
    CHBString text;
    text.format(s_Bootstrap_completed_set_SGNavApp_ETC_Operable_to);
    logStartup(text);
    setState(STATE_DONE);
    m_app->setOperable(1);
    m_isNavOperable = 1;
    m_app->setNavOperable(m_isNavOperable);
    m_app->setStarting(0);
}

void CGNavAppOnOffSM::processEvent(IPNavPersistenceCtrl *ctrl, int event)
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_IPNavPersistenceCtrlClient_processEvent_called));
    if (isReadFailure(event) || event == 1) {
        if (isReadFailure(event)) {
            text.format(s_Persistence_data_could_not_be_loaded_persistence, ctrl ? ctrl->getName().c_str() : s_format);
            logStartup(text);
        } else {
            text.format(s_Persistence_data_loaded_persistence_ctrl_is, ctrl ? ctrl->getName().c_str() : s_format);
            logStartup(text);
        }
        m_isPersistenceRead = 1;
        m_app->onGuidanceRoute(m_app->guidanceCtrl()->getRoute());
        m_app->setGuidancePending(m_app->guidanceCtrl()->isActive() || m_app->rrdCtrl()->isActive());
        int state;
        int navState = m_app->navDevCtrl()->getETC_NavState(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_NavState);
        if (state == NAV_STATE_VALID) {
            if (navState == 2 && m_state == STATE_OFF && m_isPersistenceRead) {
                text.format(s_Persistence_data_is_read_nav_is_operable_startin);
                logStartup(text);
                runBootstrap();
            }
        }
    }
}

void CGNavAppOnOffSM::restartGuidance()
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_restartGuidance));
    setState(STATE_GUIDANCE);
    if (m_app->guidanceCtrl()->isActive() || m_app->rrdCtrl()->isActive()) {
        if (m_resume == RESUME_UNKNOWN) {
            text.format(s_Bootstrap_Waiting_for_resume_guidance_informatio);
            logStartup(text);
            return;
        }
        if (m_resume == RESUME_NOTHING) {
            text.format(s_Bootstrap_Do_not_resume_gudaince);
            logStartup(text);
            m_app->setGuidancePending(0);
            m_app->guidanceCtrl()->discardRoute();
            runBootstrap();
            return;
        }
        text.format(s_Bootstrap_Resuming_the_guidance_route_handle, m_app->guidanceCtrl()->getRouteHandle());
        logStartup(text);
        text.format(s_Bootstrap_Current_route);
        logStartup(text);
        const CNavRoute &route = m_app->currentRoute();
        for (int i = 0; i < route.size(); i++) {
            text.format(s_Name_Route_Options, i < route.size() - m_app->remainingRoute().size() ? s_Traveled : s_format, i, route.at(i).m_details.getTitle().c_str(), route.at(i).m_option.toString().c_str());
            logStartup(text);
            CNavStringList lines;
            indentLines(route.at(i).m_details.dump(lines), s_format_, s_format, 1);
            for (int j = 0; j < lines.count(); j++)
                logStartup(lines.at(j));
        }
        {
            CNavRoute remaining(m_app->remainingRoute());
            remaining.prepareRestart();
            m_app->navDevCtrl()->requestRG_RestartRouteGuidance(this, remaining, m_app->guidanceCtrl()->getRouteHandle());
        }
        m_app->setGuidancePending(0);
    } else {
        TRACE_DEBUG((s_isGuidanceActive_returned_false_do_not_restart_t));
        runBootstrap();
    }
}
