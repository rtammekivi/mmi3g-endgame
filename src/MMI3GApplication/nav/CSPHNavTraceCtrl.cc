/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN25CSGNavRouteMemoryListenerC2Ev=0x08dcd274 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZTV16CSPHNavTraceCtrl=0x0957338c _ZN7TraceAhC1EP16CSPHNavTraceCtrlP15CSPHNavPresCtrl=0x0859d51c _ZN9CTraceFSMC1EP7TraceAh=0x085aa2c0 _ZN16CSPHNavTraceCtrlC1EP15CSPHNavPresCtrl=0x08591520 _ZN16CSPHNavTraceCtrl12processEventERK26CSGNavAppNotificationEvent=0x0859171c _ZN16CSPHNavTraceCtrl12processEventERK34CSGNavRouteMemoryNotificationEvent=0x085921f4 _ZN26CNavTrailMemoryUtilizationC1ERKS_=0x0833940c _ZN26CHmiTrailMemoryUtilizationC1Ev=0x085cc370 _ZN13CNavSegmentIdC1ERKS_=0x083397d6 _ZN17CNavRouteInfoListC1ERKS_=0x0817d2e4 _ZN17CNavRouteInfoListD1Ev=0x08153268 _ZN7CHBListI13CHmiTraceInfoEC1Ev=0x08591b28 _ZN7CHBListI13CHmiTraceInfoED1Ev=0x08591f68 _ZN13CHmiTraceInfoC1Ev=0x08591b10 */
#include "CSPHNavTraceCtrl.h"

extern const CHBTraceInfo traceTraceCtrl __asm__("d_09ce1244");
extern const CHBTraceInfo traceTraceEvents __asm__("d_09ce1238");
extern const char sTraceProxy[] __asm__("s_095733b8");
extern const char sTraceCtrlFile[] __asm__("s_095733c4");
extern const char sRequestTrStoreTrace[] __asm__("s_09573760");
extern const char sRequestTrRenameTrace[] __asm__("s_095737b4");
extern const char sNotOperable[] __asm__("s_09573788");
extern const char sRequestTrStartGuidance[] __asm__("s_0957383c");
extern const char sGuidanceNotOperable[] __asm__("s_09573868");
extern const char sResultOk[] __asm__("s_095733dc");
extern const char sResultInvalid[] __asm__("s_095733e8");
extern const char sResultDataOk[] __asm__("s_095733f8");
extern const char sResultDataInvalid[] __asm__("s_09573408");
extern const char sResultRequestError[] __asm__("s_0957341c");
extern const char sResultRequestBusy[] __asm__("s_09573434");
extern const char sUnknownResult[] __asm__("s_09573448");
extern const char sProcessAppEvent[] __asm__("s_09573458");
extern const char sAppEventFailed[] __asm__("s_0957349c");
extern const char sRecordingError[] __asm__("s_095734e0");
extern const char sRecording[] __asm__("s_0957350c");
extern const char sRestartError[] __asm__("s_0957357c");
extern const char sRestart[] __asm__("s_095735bc");
extern const char sUtilizationError[] __asm__("s_09573624");
extern const char sUtilization[] __asm__("s_0957364c");
extern const char sOperatingModeError[] __asm__("s_09573694");
extern const char sOperatingMode[] __asm__("s_095736b8");
extern const char sProcessRouteEvent[] __asm__("s_095738d0");
extern const char sRouteEventFailed[] __asm__("s_09573918");
extern const char sOperableError[] __asm__("s_0957396c");
extern const char sOperable[] __asm__("s_09573988");
extern const char sResultError[] __asm__("s_095739dc");
extern const char sResult[] __asm__("s_095739fc");
extern const char sRoute[] __asm__("s_09573a5c");
extern const char sRouteError[] __asm__("s_09573ac4");
extern const char sInfosError[] __asm__("s_09573aec");
extern const char sInfos[] __asm__("s_09573b10");
extern const char sInfo[] __asm__("s_09573b64");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CSPHNavTraceCtrl::CSPHNavTraceCtrl(CSPHNavPresCtrl *ctrl)
    : m_proxy(CSGNavRouteMemoryProxy::createProxy(sTraceProxy)), m_ctrl(ctrl), m_handler(new TraceAh(this, m_ctrl)),
      m_fsm(new CTraceFSM(m_handler)), m_operable(0)
{
    if (!m_handler)
        hbAssertFailed(34, sTraceCtrlFile);
    if (!m_fsm)
        hbAssertFailed(35, sTraceCtrlFile);
    m_fsm->start();
    m_ctrl->m_navAppProxy->requestNotification(0xc000002d, this);
    m_ctrl->m_navAppProxy->requestNotification(0xc000002e, this);
    m_ctrl->m_navAppProxy->requestNotification(0xc000002f, this);
    m_proxy->requestNotification(0xc0000004, this);
    m_proxy->requestNotification(0xc0000001, this);
    m_proxy->requestNotification(0xc0000000, this);
}

void CSPHNavTraceCtrl::requestTrStoreTrace(const CHBString &name)
{
    CHBTrace trace(&traceTraceCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestTrStoreTrace);
    if (m_operable) {
        m_fsm->m_storeName = name;
        m_fsm->requestStoreTrace();
    } else if (trace.isEnabled(2)) {
        trace.critical(sNotOperable);
    }
}

void CSPHNavTraceCtrl::requestTrRenameTrace(const int &traceID, const CHBString &name)
{
    CHBTrace trace(&traceTraceCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestTrRenameTrace);
    if (m_operable) {
        m_fsm->m_renameTraceID = traceID;
        m_fsm->m_renameName = name;
        m_fsm->requestRenameTrace();
    } else if (trace.isEnabled(2)) {
        trace.critical(sNotOperable);
    }
}

void CSPHNavTraceCtrl::requestTrStartGuidance(const int &traceID, const CSegmentId &segmentId)
{
    CHBTrace trace(&traceTraceCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestTrStartGuidance);
    if (m_operable) {
        m_fsm->m_segmentId = segmentId;
        m_fsm->m_guidanceTraceID = traceID;
        m_fsm->requestStartGuidance();
    } else if (trace.isEnabled(2)) {
        trace.critical(sGuidanceNotOperable);
    }
}

void CSPHNavTraceCtrl::processEvent(const CSGNavAppNotificationEvent &event)
{
    int type = event.m_resultType;
    CHBString text;
    switch (type) {
    case NAV_RESULT_OK: text = CHBString(sResultOk); break;
    case NAV_RESULT_INVALID: text = CHBString(sResultInvalid); break;
    case NAV_RESULT_DATA_OK: text = CHBString(sResultDataOk); break;
    case NAV_RESULT_DATA_INVALID: text = CHBString(sResultDataInvalid); break;
    case NAV_RESULT_REQUEST_ERROR: text = CHBString(sResultRequestError); break;
    case NAV_RESULT_REQUEST_BUSY: text = CHBString(sResultRequestBusy); break;
    default: text.format(sUnknownResult, type); break;
    }
    CHBTrace trace(&traceTraceEvents);
    if (trace.isEnabled(64))
        trace.debug(sProcessAppEvent, text.c_str(), event.m_id);
    if (isFailedResult(type)) {
        if (trace.isEnabled(2))
            trace.critical(sAppEventFailed);
        return;
    }
    switch (event.m_id) {
    case 0x80000016: {
        int resultState;
        int resultCode = m_ctrl->m_navAppProxy->getResultCode(resultState);
        int timestampState;
        int timestamp = m_ctrl->m_navAppProxy->getWP_Timestamp(timestampState);
        int errorState;
        int errorCode = m_ctrl->m_navAppProxy->getWP_ErrorCode(errorState);
        if (resultState != NAV_STATE_VALID || timestampState != NAV_STATE_VALID || errorState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sRecordingError);
            return;
        }
        if (trace.isEnabled(2))
            trace.critical(sRecording, resultCode, timestamp, errorCode);
        m_fsm->m_resultCode = resultCode;
        m_fsm->m_timestamp = timestamp;
        m_fsm->m_errorCode = errorCode;
        m_fsm->responseRecording();
        break;
    }
    case 0x80000013: {
        int state;
        int resultCode = m_ctrl->m_navAppProxy->getResultCode(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sRestartError);
            return;
        }
        if (trace.isEnabled(2))
            trace.critical(sRestart, resultCode);
        m_fsm->m_resultCode = resultCode;
        m_fsm->responseRestartGuidance();
        break;
    }
    case 0xc000002e: {
        int state;
        CNavTrailMemoryUtilization utilization = m_ctrl->m_navAppProxy->getWP_TrailMemoryUtilization(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sUtilizationError);
            return;
        }
        CHmiTrailMemoryUtilization hmiUtilization;
        convertTrailMemoryUtilization(utilization, hmiUtilization);
        m_ctrl->updateTrTrailMemoryUtilization(hmiUtilization);
        if (trace.isEnabled(64))
            trace.debug(sUtilization, hmiUtilization.toString().c_str());
        break;
    }
    case 0xc000002f: {
        int state;
        int mode = m_ctrl->m_navAppProxy->getWP_TrailOperatingMode(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sOperatingModeError);
            return;
        }
        m_ctrl->updateTrTrailOperatingMode(mode);
        if (trace.isEnabled(64))
            trace.debug(sOperatingMode, mode);
        break;
    }
    }
}

void CSPHNavTraceCtrl::processEvent(const CSGNavRouteMemoryNotificationEvent &event)
{
    int type = event.m_resultType;
    CNavRoute route;
    CHBString text;
    switch (type) {
    case NAV_RESULT_OK: text = CHBString(sResultOk); break;
    case NAV_RESULT_INVALID: text = CHBString(sResultInvalid); break;
    case NAV_RESULT_DATA_OK: text = CHBString(sResultDataOk); break;
    case NAV_RESULT_DATA_INVALID: text = CHBString(sResultDataInvalid); break;
    case NAV_RESULT_REQUEST_ERROR: text = CHBString(sResultRequestError); break;
    case NAV_RESULT_REQUEST_BUSY: text = CHBString(sResultRequestBusy); break;
    default: text.format(sUnknownResult, type); break;
    }
    CHBTrace trace(&traceTraceEvents);
    if (trace.isEnabled(64))
        trace.debug(sProcessRouteEvent, text.c_str(), event.m_id);
    if (isFailedResult(type)) {
        if (trace.isEnabled(2))
            trace.critical(sRouteEventFailed);
        return;
    }
    switch (event.m_id) {
    case 0xc0000004: {
        int state;
        m_operable = m_proxy->getRM_IsOperable(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sOperableError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sOperable, m_operable);
        break;
    }
    case 0x80000000: {
        int resultState;
        int result = m_proxy->getRM_Result(resultState);
        int idState;
        int id = m_proxy->getRM_RouteID(idState);
        if (resultState != NAV_STATE_VALID || idState != NAV_STATE_VALID) {
            m_fsm->m_routeResult = 1;
            m_fsm->m_routeID = id;
            m_fsm->m_errorCode = 1;
            m_fsm->responseResult();
            if (trace.isEnabled(2))
                trace.critical(sResultError);
            return;
        }
        while (0) {}
        if (trace.isEnabled(64))
            trace.debug(sResult, result, id);
        m_fsm->m_routeResult = result;
        m_fsm->m_routeID = id;
        m_fsm->m_errorCode = 0;
        m_fsm->responseResult();
        break;
    }
    case 0x80000001: {
        int routeState;
        route = m_proxy->getRM_Route(routeState);
        int segmentState;
        CNavSegmentId segmentId = m_proxy->getRM_SegmentId(segmentState);
        if (trace.isEnabled(64))
            trace.debug(sRoute, route.toString().c_str(), segmentId.toString().c_str());
        if (routeState != NAV_STATE_VALID || segmentState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sRouteError);
            return;
        }
        m_fsm->m_routeSegmentId = segmentId;
        m_fsm->responseRouteGet();
        break;
    }
    case 0xc0000000: {
        int state;
        CNavRouteInfoList infos = m_proxy->getRM_RouteInfoVector(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sInfosError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sInfos);
        CHBList<CHmiTraceInfo> traceInfos;
        for (unsigned short i = 0; i < infos.m_count; i++) {
            CHmiTraceInfo info;
            info.m_id = infos[i].m_id;
            info.m_name = infos[i].m_name;
            traceInfos.append(info);
            if (trace.isEnabled(64))
                trace.debug(sInfo, i + 1, infos.count(), info.m_id, info.m_name.c_str());
        }
        m_ctrl->updateTrTraceInfos(traceInfos);
        break;
    }
    }
}
