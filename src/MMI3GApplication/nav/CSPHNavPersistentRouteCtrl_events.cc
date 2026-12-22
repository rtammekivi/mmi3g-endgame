/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN6CRouteC1Ev=0x0833eed4 _ZN6CRouteD1Ev=0x0833edd4 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationC1ERKS_=0x08343194 _ZN9CLocationD1Ev=0x080ff20c _ZN17CRouteDescriptionC1Ev=0x08569e24 _ZN17CRouteDescriptionD1Ev=0x08569dd8 */
#include "CSPHNavPersistentRouteCtrl.h"

extern const CHBTraceInfo traceCtrl __asm__("d_09ce0ba0");
extern const char sResultOk[] __asm__("s_0956cfcc");
extern const char sResultInvalid[] __asm__("s_0956cfd8");
extern const char sResultDataOk[] __asm__("s_0956cfe8");
extern const char sResultDataInvalid[] __asm__("s_0956cff8");
extern const char sResultRequestError[] __asm__("s_0956d00c");
extern const char sResultRequestBusy[] __asm__("s_0956d024");
extern const char sUnbekanntI[] __asm__("s_0956d038");
extern const char sProcessEventRouteMemoryCtrl[] __asm__("s_0956d4b4");
extern const char sRouteMemoryResponseFailed[] __asm__("s_0956d508");
extern const char sErrorIsOperable[] __asm__("s_0956d55c");
extern const char sUpdateRmIsOperable[] __asm__("s_0956d578");
extern const char sErrorResult[] __asm__("s_0956d5b0");
extern const char sResponseRmMakeRoutePersistentResult[] __asm__("s_0956d5d0");
extern const char sErrorGetRouteResult[] __asm__("s_0956d630");
extern const char sUpdateRmPersistentRoute[] __asm__("s_0956d658");
extern const char sRoutePoint[] __asm__("d_0956d4b0");
extern const char sEmptyRoute[] __asm__("s_0956d6ac");

enum {
    ResponseRmResult = 0x80000000,
    ResponseRmGetRouteResult = 0x80000001,
    UpdateRmIsOperable = 0xc0000004
};

inline void CSPHNavPersistentRouteCtrl::updateRmIsOperable()
{
    if (m_isRequestPending != 0 && m_isEtcOperable != 0) {
        CSPHNavPersistentRouteCtrl *self = this;
        CNavRouteMemoryListener *listener = self;
        m_routeMemoryCtrl->requestRoutes(listener, 0);
    }
}

void CSPHNavPersistentRouteCtrl::processEventRouteMemoryCtrl(const CNavRouteMemoryEvent &event)
{
    CHBTrace trace(&traceCtrl);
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
    if (trace.isEnabled(64))
        trace.debug(sProcessEventRouteMemoryCtrl, name.c_str(), event.m_id);
    int isNotDataOk = result != eResultDataOk;
    int isNotOk = result != eResultOk;
    if (isNotDataOk & isNotOk) {
        if (trace.isEnabled(2))
            trace.critical(sRouteMemoryResponseFailed);
        return;
    }
    switch (event.m_id) {
    case UpdateRmIsOperable: {
        int status = m_routeMemoryCtrl->m_operableStatus;
        const int &isOperable = m_routeMemoryCtrl->m_isOperable;
        m_isRequestPending = isOperable;
        if (!isStatusValid(status)) {
            if (trace.isEnabled(2))
                trace.critical(sErrorIsOperable);
        } else {
            updateRmIsOperable();
            if (trace.isEnabled(64))
                trace.debug(sUpdateRmIsOperable, m_isRequestPending);
        }
        break;
    }
    case ResponseRmResult: {
        int status;
        int response = m_routeMemoryCtrl->getMakePersistentResult(status);
        if (status != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorResult);
        } else {
            int makeResult;
            if (response == 0)
                makeResult = 0;
            else if (response != 2)
                makeResult = response;
            else
                makeResult = 0;
            if (trace.isEnabled(64))
                trace.debug(sResponseRmMakeRoutePersistentResult, response, makeResult);
            m_data->m_makePersistentResult = makeResult;
            m_data->rmMakeRoutePersistentResultCalled();
        }
        break;
    }
    case ResponseRmGetRouteResult: {
        CRouteDescription description;
        int routeStatus = m_routeMemoryCtrl->m_routeStatus;
        const CRoute &route = m_routeMemoryCtrl->m_route;
        int indexStatus = m_routeMemoryCtrl->m_routeIndexStatus;
        unsigned index = m_routeMemoryCtrl->m_routeIndex;
        if (!isStatusValid(routeStatus) && indexStatus != 2) {
            if (trace.isEnabled(2))
                trace.critical(sErrorGetRouteResult);
            break;
        }
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sUpdateRmPersistentRoute, index);
            for (unsigned char i = 0; i < route.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(sRoutePoint, route.location(i).toString().c_str());
            }
        }
        description.write(route);
        if (description.count() <= 0 || index >= description.count()) {
            if (trace.isEnabled(2))
                trace.critical(sEmptyRoute);
            index = 0;
        }
        description.m_current = index;
        m_presenter->updateRmPersistentRoute(description);
        break;
    }
    }
}
