/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV13CGNavAppETCSM=0x093fc11c _ZN10CGNavAppSMC2EP12CGNavAppBase=0x08150b8c _ZN20CGNavAppETCInterfaceC2Ev=0x0814f108 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN18CGNavPersistentIntC1ERKi9CHBStringP20IPNavPersistenceCtrli=0x08137ecc _ZN26CGNavPersistentRouteOptionC1ERK15CNavRouteOption9CHBStringP20IPNavPersistenceCtrli=0x0814f73c _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN13CGNavAppETCSMC1EP12CGNavAppBaseiiiRK15CNavRouteOption=0x0815056c */
#include "CGNavAppETCSM.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db40");
extern const char s_setDemoMode_on[] __asm__("s_093fc224");
extern const char s_store_value_as_initial_value[] __asm__("s_093fc238");
extern const char s_Set_mRestartGuidanceAfterLanguageLoad_to[] __asm__("s_093fc258");
extern const char s_Receveid_EVENT_BOOTSTRAP_WAITONDISCLAIMER[] __asm__("s_093fc320");
extern const char s_Receveid_EVENT_BOOTSTRAP_DONE[] __asm__("s_093fc34c");
extern const char s_Warning_Could_not_read_SGNav_ETC_DemoModeState[] __asm__("s_093fc36c");
extern const char s_Warning_Could_not_read_SGNav_ETC_MetricSystem[] __asm__("s_093fc3a0");
extern const char s_Warning_Could_not_read_SGNav_LANG_CurrentLanguag[] __asm__("s_093fc3d0");
extern const char s_Warning_Could_not_read_SGNav_LANG_CurrentSpeaker[] __asm__("s_093fc404");
extern const char s_IPNavPersistenceCtrlClient_processEvent_called[] __asm__("s_093fc43c");
extern const char s_Call_onPersistentDataRead[] __asm__("s_093fc470");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetD[] __asm__("s_093fc48c");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LI[] __asm__("s_093fc4d0");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa[] __asm__("s_093fc518");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN[] __asm__("s_093fc564");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa[] __asm__("s_093fc5b0");
extern const char s_Warning_Could_not_read_SGNav_ResultCode[] __asm__("s_093fc5fc");
extern const char s_Warning_Could_not_read_SGNav_Ld[] __asm__("s_093fc628");
extern const char s_Received_detailLD[] __asm__("s_093fc64c");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetL[] __asm__("s_093fc664");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LI_[] __asm__("s_093fc6bc");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_[] __asm__("s_093fc718");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_[] __asm__("s_093fc778");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_[] __asm__("s_093fc7dc");
extern const char s_Received_transform_ld[] __asm__("s_093fc83c");
extern const char s_format[] __asm__("s_093fc858");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Dem[] __asm__("s_093fc85c");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_ETC[] __asm__("s_093fc89c");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa__[] __asm__("s_093fc8e0");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN__[] __asm__("s_093fc92c");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa__[] __asm__("s_093fc978");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Met[] __asm__("s_093fc9c4");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_ETC_[] __asm__("s_093fca04");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa___[] __asm__("s_093fca48");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN___[] __asm__("s_093fca90");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa___[] __asm__("s_093fcadc");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu[] __asm__("s_093fcb24");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LAN[] __asm__("s_093fcb68");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa____[] __asm__("s_093fcbb0");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN____[] __asm__("s_093fcbfc");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa____[] __asm__("s_093fcc4c");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Lo[] __asm__("s_093fcc98");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LAN_[] __asm__("s_093fccd8");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_____[] __asm__("s_093fcd1c");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_____[] __asm__("s_093fcd64");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_____[] __asm__("s_093fcdac");
extern const char s_Warning_Could_not_read_SGNav_LANG_LoadStatus[] __asm__("s_093fcdf4");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Lo_[] __asm__("s_093fce24");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LAN__[] __asm__("s_093fce64");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa______[] __asm__("s_093fcea8");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN______[] __asm__("s_093fcef4");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa______[] __asm__("s_093fcf40");
extern const char s_Warning_Could_not_read_SGNav_LANG_LoadProgress[] __asm__("s_093fcf8c");
extern const char s_Restarting_the_guidance[] __asm__("s_093fcfc0");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu_[] __asm__("s_093fcfd8");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_LAN___[] __asm__("s_093fd01c");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_______[] __asm__("s_093fd064");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_______[] __asm__("s_093fd0b4");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_______[] __asm__("s_093fd104");
extern const char s_Received_event_type_RESULT_NOP_for_SGNav_DISK_Da[] __asm__("s_093fd154");
extern const char s_Received_event_type_RESULT_INVALID_for_SGNav_DIS[] __asm__("s_093fd198");
extern const char s_Received_event_type_RESULT_DATA_INVALID_for_SGNa________[] __asm__("s_093fd1e0");
extern const char s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN________[] __asm__("s_093fd22c");
extern const char s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa________[] __asm__("s_093fd278");
extern const char s_Warning_Could_not_read_SGNav_DISK_DatabaseAccess[] __asm__("s_093fd2c4");
extern const char s_Warning_Unprocessed_event_event_id[] __asm__("s_093fd2f8");
extern const char s_DemoMode[] __asm__("s_093fd338");
extern const char s_RouteOptions[] __asm__("s_093fd344");
extern const char s_CGNavAppETCSM_created_defaultDemoMode_defaultLan[] __asm__("s_093fd354");
extern const char s_Entering_createMemoryPoint[] __asm__("s_093fd3b4");
extern const char s_mLocation[] __asm__("s_093fd3d0");
extern const char s_Do_a_transform_of_the_geo_coordinate[] __asm__("s_093fd3e0");
extern const char s_Request_details_of_location[] __asm__("s_093fd408");

CGNavAppETCSM::CGNavAppETCSM(CGNavAppBase *app, int defaultDemoMode, int defaultLanguage, int defaultMetricSystem, const CNavRouteOption &defaultRouteOptions)
    : CGNavAppSM(app), m_persistentDemoMode(defaultDemoMode, s_DemoMode, static_cast<CGNavAppETCBase *>(m_app)->persistenceCtrl(), 1), m_routeOptions(defaultRouteOptions, s_RouteOptions, static_cast<CGNavAppETCBase *>(m_app)->persistenceCtrl(), 1), m_language(defaultLanguage), m_speakerType(0), m_speakerId(0), m_metricSystem(defaultMetricSystem), m_isOperable(0), m_restartGuidanceAfterLanguageLoad(0), m_isTransformed(0), m_demoMode(defaultDemoMode), m_isDemoModeStored(0)
{
    CHBTrace trace(&s_trace);
    m_app->navDevCtrl()->requestNotification(0xc0000012, this);
    m_app->navDevCtrl()->requestNotification(0xc0000011, this);
    m_app->navDevCtrl()->requestNotification(0xc000001d, this);
    m_app->navDevCtrl()->requestNotification(0xc000001f, this);
    m_app->navDevCtrl()->requestNotification(0xc000001e, this);
    m_app->navDevCtrl()->requestNotification(0xc000002a, this);
    m_app->navDevCtrl()->requestNotification(0xc000000f, this);
    this->app()->persistenceCtrl()->addClient(this);
    TRACE_DEBUG((s_CGNavAppETCSM_created_defaultDemoMode_defaultLan, defaultDemoMode, navLanguageName(defaultLanguage), defaultLanguage, navMetricSystemName(defaultMetricSystem), defaultMetricSystem));
}

void CGNavAppETCSM::setDemoMode(int isOn)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_setDemoMode_on, isOn));
    if (m_isOperable) {
        app()->navDevCtrl()->setDemoMode(isOn, app()->demoSpeed());
    } else {
        TRACE_DEBUG((s_store_value_as_initial_value));
        m_isDemoModeStored = 1;
        m_demoMode = isOn;
    }
}

void CGNavAppETCSM::setMetricSystem(int metricSystem)
{
    if (m_isOperable)
        app()->navDevCtrl()->setMetricSystem(metricSystem);
    else
        m_metricSystem = metricSystem;
}

void CGNavAppETCSM::setSpeaker(int language, int type, signed char speakerId)
{
    CHBTrace trace(&s_trace);
    if (m_isOperable) {
        m_restartGuidanceAfterLanguageLoad = m_restartGuidanceAfterLanguageLoad || app()->guidanceCtrl()->isActive();
        TRACE_DEBUG((s_Set_mRestartGuidanceAfterLanguageLoad_to, m_restartGuidanceAfterLanguageLoad));
        app()->navDevCtrl()->setSpeaker(language, type, speakerId);
    } else {
        m_language = language;
        m_speakerType = type;
        m_speakerId = speakerId;
    }
}

void CGNavAppETCSM::onBootstrapEvent(int event)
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
            m_isDemoModeStored = 0;
            app()->onRouteOptionsChanged(m_routeOptions.getValue());
            {
                int state;
                int demoMode = app()->navDevCtrl()->getETC_DemoModeState(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_DemoModeState);
                if (state == NAV_STATE_VALID) {
                    app()->setDemoMode(demoMode);
                    m_persistentDemoMode.setValue(demoMode);
                }
            }
            {
                int state;
                int metricSystem = app()->navDevCtrl()->getETC_MetricSystem(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_MetricSystem);
                if (state == NAV_STATE_VALID) {
                    app()->onMetricSystemChanged(metricSystem);
                    m_metricSystem = metricSystem;
                }
            }
            {
                int state;
                int language = app()->navDevCtrl()->getLANG_CurrentLanguage(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentLanguag);
                if (state == NAV_STATE_VALID) {
                    app()->onLanguageChanged(language);
                    m_language = language;
                }
            }
            {
                int state;
                signed char speakerId = app()->navDevCtrl()->getLANG_CurrentSpeakerId(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentSpeaker);
                if (state == NAV_STATE_VALID) {
                    app()->setSpeakerId(speakerId);
                    m_speakerId = speakerId;
                }
            }
        }
        return;
    }
}

void CGNavAppETCSM::processEvent(const CHBString &name, int event)
{
    CHBTrace trace(&s_trace);
    CHBString text;
    TRACE_DEBUG((s_IPNavPersistenceCtrlClient_processEvent_called));
    if (event == 1) {
        TRACE_DEBUG((s_Call_onPersistentDataRead));
        onPersistentDataRead();
    }
}

void CGNavAppETCSM::processEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&s_trace);
    if (event.m_id == 0x80000003) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetD, s_Received_event_type_RESULT_INVALID_for_SGNav_LI, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa);
    }
    if (event.m_id == 0x80000003) {
        int state;
        int result = app()->navDevCtrl()->getResultCode(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ResultCode);
        if (state == NAV_STATE_VALID) {
            if (result) {
                app()->onMemoryPointCreated(1, CNavLocationDetails());
            } else {
                int state;
                const CNavLocation &ld = app()->navDevCtrl()->getLI_TransformResult(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_Ld);
                if (state == NAV_STATE_VALID) {
                    TRACE_DEBUG((s_Received_detailLD, ld.toString().c_str()));
                    m_location.setDetails(ld);
                    m_location = CGNavAppETCBase::combineDetails(m_location.getDescription(), m_location.getLocation(), m_location.getDetails(), m_isTransformed);
                    app()->onMemoryPointCreated(result, m_location);
                }
            }
        }
    }
    if (event.m_id == 0x8000000a) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LI_GetL, s_Received_event_type_RESULT_INVALID_for_SGNav_LI_, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_);
    }
    if (event.m_id == 0x8000000a) {
        int state;
        int result = app()->navDevCtrl()->getResultCode(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ResultCode);
        if (state == NAV_STATE_VALID) {
            if (result) {
                app()->onMemoryPointCreated(1, CNavLocationDetails());
            } else {
                int state;
                CNavLocation ld = app()->navDevCtrl()->getLI_TransformResult(state);
                NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_Ld);
                if (state == NAV_STATE_VALID) {
                    TRACE_DEBUG((s_Received_transform_ld, ld.toString().c_str()));
                    CHBString text;
                    if (ld.getStreet(text) && !ld.getHouseNumber(text))
                        ld.addDetail(CHBString());
                    m_location = CNavLocationDetails(ld, s_format);
                    app()->navDevCtrl()->requestLI_GetDetails(this, ld);
                }
            }
        }
    }
    if (event.m_id == 0xc0000012) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Dem, s_Received_event_type_RESULT_INVALID_for_SGNav_ETC, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa__, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN__, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa__);
        int state;
        int demoMode = app()->navDevCtrl()->getETC_DemoModeState(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_DemoModeState);
        if (state == NAV_STATE_VALID) {
            if (m_isOperable) {
                app()->setDemoMode(demoMode);
                m_persistentDemoMode.setValue(demoMode);
            }
            return;
        }
    }
    if (event.m_id == 0xc0000011) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_ETC_Met, s_Received_event_type_RESULT_INVALID_for_SGNav_ETC_, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa___, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN___, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa___);
        int state;
        int metricSystem = app()->navDevCtrl()->getETC_MetricSystem(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_ETC_MetricSystem);
        if (state == NAV_STATE_VALID) {
            if (m_isOperable) {
                app()->onMetricSystemChanged(metricSystem);
                m_metricSystem = metricSystem;
            }
            return;
        }
    }
    if (event.m_id == 0xc000001d) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu, s_Received_event_type_RESULT_INVALID_for_SGNav_LAN, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa____, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN____, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa____);
        int state;
        int language = app()->navDevCtrl()->getLANG_CurrentLanguage(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentLanguag);
        if (state == NAV_STATE_VALID) {
            if (m_isOperable) {
                app()->onLanguageChanged(language);
                m_language = language;
            }
            return;
        }
    }
    if (event.m_id == 0xc000001f) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Lo, s_Received_event_type_RESULT_INVALID_for_SGNav_LAN_, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_____, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_____, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_____);
        int state;
        int loadStatus = app()->navDevCtrl()->getLANG_LoadStatus(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_LoadStatus);
        if (state == NAV_STATE_VALID) {
            app()->onLanguageLoadStatus(loadStatus);
            return;
        }
    }
    if (event.m_id == 0xc000001e) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Lo_, s_Received_event_type_RESULT_INVALID_for_SGNav_LAN__, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa______, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN______, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa______);
        int state;
        int loadProgress = app()->navDevCtrl()->getLANG_LoadProgress(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_LoadProgress);
        if (state == NAV_STATE_VALID) {
            app()->setLanguageLoadProgress(loadProgress);
            if (loadProgress == 255 && m_restartGuidanceAfterLanguageLoad) {
                app()->guidanceCtrl()->restart(0);
                TRACE_DEBUG((s_Restarting_the_guidance));
                m_restartGuidanceAfterLanguageLoad = 0;
            }
            return;
        }
    }
    if (event.m_id == 0xc000002a) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_LANG_Cu_, s_Received_event_type_RESULT_INVALID_for_SGNav_LAN___, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa_______, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN_______, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa_______);
        int state;
        signed char speakerId = app()->navDevCtrl()->getLANG_CurrentSpeakerId(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_LANG_CurrentSpeaker);
        if (state == NAV_STATE_VALID) {
            if (m_isOperable) {
                app()->setSpeakerId(speakerId);
                m_speakerId = speakerId;
            }
        }
    }
    if (event.m_id == 0xc000000f) {
        NAV_CHECK_RESULT(event, s_Received_event_type_RESULT_NOP_for_SGNav_DISK_Da, s_Received_event_type_RESULT_INVALID_for_SGNav_DIS, s_Received_event_type_RESULT_DATA_INVALID_for_SGNa________, s_Received_event_type_RESULT_REQUEST_ERROR_for_SGN________, s_Received_event_type_RESULT_REQUEST_BUSY_for_SGNa________);
        int state;
        int access = app()->navDevCtrl()->getDISK_DatabaseAccess(state);
        NAV_CHECK_STATE(state, s_Warning_Could_not_read_SGNav_DISK_DatabaseAccess);
        if (state == NAV_STATE_VALID) {
            app()->setDatabaseAccess(access);
        }
    }
    trace.warning(s_Warning_Unprocessed_event_event_id, event.m_id);
}

void CGNavAppETCSM::createMemoryPoint(const CNavLocation &location)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Entering_createMemoryPoint));
    if (location.isEmpty()) {
        CNavGeoPos position;
        app()->positionCtrl()->getPosition(position);
        CNavLocation ld;
        ld.set(124, position);
        m_location = CNavLocationDetails(ld, s_format);
    } else {
        m_location = CNavLocationDetails(location, s_format);
    }
    trace.info(s_mLocation, m_location.toString().c_str());
    if (m_location.getDescription().size() == 1 && m_location.getDescription().at(0).getCriterion() == 124) {
        TRACE_DEBUG((s_Do_a_transform_of_the_geo_coordinate));
        m_isTransformed = 1;
        app()->navDevCtrl()->requestLI_GetLocationDescriptionTransform(this, m_location.getDescription());
    } else {
        TRACE_DEBUG((s_Request_details_of_location));
        m_isTransformed = 0;
        app()->navDevCtrl()->requestLI_GetDetails(this, m_location.getDescription());
    }
}

void CGNavPersistentRouteOption::setValue(const CNavRouteOption &value)
{
    if (value != m_value) {
        m_value = value;
        if (m_ctrl->isLoaded() && m_isEnabled)
            m_ctrl->store();
    }
}
