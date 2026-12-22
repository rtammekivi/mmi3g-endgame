/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN15CNavAppListenerC2Ev=0x08178e28 _ZN23CNavRouteMemoryListenerC2Ev=0x08dcd274 _ZTV23CSPHNavImportExportCtrl=0x0956da60 _ZThn16_N23CSPHNavImportExportCtrl12processEventERK20CNavRouteMemoryEvent=0x08588454 _ZN17CImportExportDataC1EP16CImportExportFSM=0x085a2f18 _ZN16CImportExportFSMC1EP23CSPHNavImportExportCtrlP22CImportExportPresenter=0x0859c3d0 _ZN23CSPHNavImportExportCtrlC1EP22CImportExportPresenter=0x08587ecc _ZN6CRouteC1Ev=0x0833eed4 _ZN6CRouteD1Ev=0x0833edd4 */
#include "CSPHNavImportExportCtrl.h"
#include "CSPHNavAudiNG3Impl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceImport __asm__("d_09ce0bb8");
extern const char sNavAppCtrl[] __asm__("s_0956da94");
extern const char sNavRMRPCtrl[] __asm__("s_0956daa0");
extern const char sNavRMPRCtrl[] __asm__("s_0956daac");
extern const char sCSPHNavImportExportCtrlCpp[] __asm__("s_0956dab8");
extern const char sResultOk[] __asm__("s_0956db54");
extern const char sResultInvalid[] __asm__("s_0956db60");
extern const char sResultDataOk[] __asm__("s_0956db70");
extern const char sResultDataInvalid[] __asm__("s_0956db80");
extern const char sResultRequestError[] __asm__("s_0956db94");
extern const char sResultRequestBusy[] __asm__("s_0956dbac");
extern const char sUnbekanntI[] __asm__("s_0956dbc0");
extern const char sCSPHNavImportExportCtrlProcessEventNavAppCtrlResultTypeSIdU[] __asm__("s_0956dbd0");
extern const char sErrorSGNavAppResponseOrAttributeFromSGNavRouteMemoryCtrlFailed[] __asm__("s_0956dc1c");
extern const char sCSPHNavImportExportCtrlUpdIdResponseDMLastDestinationsGetAllResult[] __asm__("s_0956dc68");
extern const char sErrorUpdIdResponseDMLastDestinationsGetAllResult[] __asm__("s_0956dcb4");
extern const char sCSPHNavImportExportCtrlUpdIdResponseDMResult[] __asm__("s_0956dcec");
extern const char sCSPHNavImportExportCtrlErrorSGNavAppUpdIdResponseDMResult[] __asm__("s_0956dd20");
extern const char sCSPHNavImportExportCtrlProcessEventRouteMemoryCtrlResultTypeSIdU[] __asm__("s_0956dd64");
extern const char sErrorSGNavRouteMemoryResponseOrAttributeFromSGNavRouteMemoryCtrlFailed[] __asm__("s_0956ddb4");
extern const char sCSPHNavImportExportCtrlUpdIdResponseRMGetRoutesResultUpdate[] __asm__("s_0956de08");
extern const char sErrorUpdIdResponseRMGetRoutesResult[] __asm__("s_0956de4c");
extern const char sCSPHNavImportExportCtrlUpdIdResponseRMReplaceRoutesResultUpdate[] __asm__("s_0956de78");

CSPHNavImportExportCtrl::CSPHNavImportExportCtrl(CImportExportPresenter *presenter)
    : m_appCtrl(CNavAppCtrl::getInstance(sNavAppCtrl)),
      m_routeMemoryCtrl(CNavRouteMemoryCtrl::getInstance(sNavRMRPCtrl)),
      m_persistentRouteCtrl(CNavRouteMemoryCtrl::getInstance(sNavRMPRCtrl)),
      m_presenter(presenter),
      m_fsm(new CImportExportFSM(this, m_presenter)),
      m_data(new CImportExportData(m_fsm))
{
    if (m_fsm == 0)
        hbAssertFailed(40, sCSPHNavImportExportCtrlCpp);
    if (m_data == 0)
        hbAssertFailed(41, sCSPHNavImportExportCtrlCpp);
    m_data->start();
    m_fsm->setData(m_data);
}

void CSPHNavImportExportCtrl::processEvent(const CNavAppEvent &event)
{
    int result = event.m_result;
    CHBString name;
    switch (result) {
    case eResultOk:
        name = CHBString(sResultOk);
        break;
    case eResultInvalid:
        name = CHBString(sResultInvalid);
        break;
    case eResultDataOk:
        name = CHBString(sResultDataOk);
        break;
    case eResultDataInvalid:
        name = CHBString(sResultDataInvalid);
        break;
    case eResultRequestError:
        name = CHBString(sResultRequestError);
        break;
    case eResultRequestBusy:
        name = CHBString(sResultRequestBusy);
        break;
    default:
        name.format(sUnbekanntI, result);
    }
    CHBTrace trace(&traceImport);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavImportExportCtrlProcessEventNavAppCtrlResultTypeSIdU, name.c_str(), event.m_id);
    int isFailed = (result != eResultDataOk) & (result != eResultOk);
    if (isFailed) {
        m_data->m_isSuccessful = 0;
        m_data->finished();
        if (trace.isEnabled(2))
            trace.critical(sErrorSGNavAppResponseOrAttributeFromSGNavRouteMemoryCtrlFailed);
        return;
    }
    switch (event.m_id) {
    case 0x8000000c: {
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavImportExportCtrlUpdIdResponseDMLastDestinationsGetAllResult);
        int status = m_appCtrl->m_destinationsStatus;
        int result = m_appCtrl->m_destinationsResult;
        const CNavDestinationList &destinations = m_appCtrl->m_destinations;
        if (!(isStatusValid(status) && isStatusValid(result))) {
            m_data->m_isSuccessful = 0;
            m_data->finished();
            if (trace.isEnabled(2))
                trace.critical(sErrorUpdIdResponseDMLastDestinationsGetAllResult);
            return;
        }
        m_data->m_destinations = destinations;
        m_data->m_isSuccessful = 1;
        m_data->finished();
        break;
    }
    case 0x80000004:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavImportExportCtrlUpdIdResponseDMResult);
        if (m_appCtrl->m_destinationsStatus != 2) {
            m_data->m_isSuccessful = 0;
            m_data->finished();
            if (trace.isEnabled(2))
                trace.critical(sCSPHNavImportExportCtrlErrorSGNavAppUpdIdResponseDMResult);
            return;
        }
        m_data->m_isSuccessful = 1;
        m_data->finished();
        break;
    }
}

void CSPHNavImportExportCtrl::processEvent(const CNavRouteMemoryEvent &event)
{
    CRoute route;
    CHBString name;
    int result = event.m_result;
    switch (result) {
    case eResultOk:
        name = CHBString(sResultOk);
        break;
    case eResultInvalid:
        name = CHBString(sResultInvalid);
        break;
    case eResultDataOk:
        name = CHBString(sResultDataOk);
        break;
    case eResultDataInvalid:
        name = CHBString(sResultDataInvalid);
        break;
    case eResultRequestError:
        name = CHBString(sResultRequestError);
        break;
    case eResultRequestBusy:
        name = CHBString(sResultRequestBusy);
        break;
    default:
        name.format(sUnbekanntI, result);
    }
    CHBTrace trace(&traceImport);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavImportExportCtrlProcessEventRouteMemoryCtrlResultTypeSIdU, name.c_str(), event.m_id);
    int isNotDataOk = result != eResultDataOk;
    int isNotOk = result != eResultOk;
    if (isNotDataOk & isNotOk) {
        m_data->m_isSuccessful = 0;
        m_data->finished();
        if (trace.isEnabled(2))
            trace.critical(sErrorSGNavRouteMemoryResponseOrAttributeFromSGNavRouteMemoryCtrlFailed);
        return;
    }
    switch (event.m_id) {
    case 0x80000005: {
        int status = 2;
        int isImportedValid = 1;
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavImportExportCtrlUpdIdResponseRMGetRoutesResultUpdate);
        CNavRouteMemoryCtrl *source = event.m_source;
        if (m_routeMemoryCtrl != source) {
            status = m_persistentRouteCtrl->m_routesStatus;
            m_data->m_routes = m_persistentRouteCtrl->m_routes;
        } else {
            int importedStatus = m_routeMemoryCtrl->m_routesStatus;
            m_data->m_importedRoutes = m_routeMemoryCtrl->m_routes;
            isImportedValid = isStatusValid(importedStatus);
        }
        if (!(isImportedValid && isStatusValid(status))) {
            m_data->m_isSuccessful = 0;
            m_data->finished();
            if (trace.isEnabled(2))
                trace.critical(sErrorUpdIdResponseRMGetRoutesResult);
            return;
        }
        m_data->m_isSuccessful = 1;
        m_data->finished();
        break;
    }
    case 0x80000006:
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavImportExportCtrlUpdIdResponseRMReplaceRoutesResultUpdate);
        m_data->m_isSuccessful = 1;
        m_data->finished();
        break;
    }
}
