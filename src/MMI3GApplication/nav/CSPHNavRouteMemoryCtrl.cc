/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN25CSGNavRouteMemoryListenerC2Ev=0x08dcd274 _ZTV22CSPHNavRouteMemoryCtrl=0x09572cec _ZN13RouteMemoryAhC1EP25CSGNavRouteMemoryListenerP15CSPHNavPresCtrl=0x0859cf00 _ZN15CRouteMemoryFSMC1EP13RouteMemoryAh=0x085a87c0 _ZN22CSPHNavRouteMemoryCtrlC1EP15CSPHNavPresCtrl=0x0859015c _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN22CSPHNavRouteMemoryCtrl12processEventERK34CSGNavRouteMemoryNotificationEvent=0x08590ecc _ZN7CHBListI14CHmiRouteInfosEC1Ev=0x08590718 _ZN7CHBListI14CHmiRouteInfosED1Ev=0x08590738 _ZN7CHBListI13CHmiRouteInfoEC1Ev=0x0859027c _ZN7CHBListI13CHmiRouteInfoED1Ev=0x085906a8 _ZN13CHmiRouteInfoC1Ev=0x08590264 _ZN14CHmiRouteInfosC1Ev=0x08590700 */
#include "CSPHNavRouteMemoryCtrl.h"

extern const CHBTraceInfo traceRouteMemoryCtrl __asm__("d_09ce122c");
extern const CHBTraceInfo traceRouteMemoryEvents __asm__("d_09ce1220");
extern const char sWaypointProxy[] __asm__("s_09572d68");
extern const char sRouteProxy[] __asm__("s_09572d74");
extern const char sRouteMemoryCtrlFile[] __asm__("s_09572d80");
extern const char sGetRMProxy[] __asm__("s_09572d00");
extern const char sGetRMProxyInvalid[] __asm__("s_09572d30");
extern const char sRequestRmRouteAdd[] __asm__("s_09572d9c");
extern const char sRequestRmRouteGet[] __asm__("s_09572ee4");
extern const char sNotOperable[] __asm__("s_09572de8");
extern const char sResultOk[] __asm__("s_09573038");
extern const char sResultInvalid[] __asm__("s_09573044");
extern const char sResultDataOk[] __asm__("s_09573054");
extern const char sResultDataInvalid[] __asm__("s_09573064");
extern const char sResultRequestError[] __asm__("s_09573078");
extern const char sResultRequestBusy[] __asm__("s_09573090");
extern const char sUnknownResult[] __asm__("s_095730a4");
extern const char sProcessEvent[] __asm__("s_095730b4");
extern const char sEventFailed[] __asm__("s_09573104");
extern const char sOperableError[] __asm__("s_0957315c");
extern const char sOperable[] __asm__("s_09573178");
extern const char sResultError[] __asm__("s_095731d0");
extern const char sResult[] __asm__("s_095731f0");
extern const char sRouteError[] __asm__("s_09573250");
extern const char sRoute[] __asm__("s_09573278");
extern const char sInfosInvalid[] __asm__("s_09572f34");
extern const char sInfos[] __asm__("s_09572fac");
extern const char sInfo[] __asm__("s_09573014");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CSGNavRouteMemoryProxy *CSPHNavRouteMemoryCtrl::getRMProxy(const int &rmID)
{
    CHBTrace trace(&traceRouteMemoryCtrl);
    if (trace.isEnabled(64))
        trace.debug(sGetRMProxy, rmID);
    CSGNavRouteMemoryProxy *proxy;
    switch (rmID) {
    case 0:
        proxy = m_wpProxy;
        break;
    case 1:
        proxy = m_rpProxy;
        break;
    default:
        if (trace.isEnabled(2))
            trace.critical(sGetRMProxyInvalid, rmID);
        proxy = 0;
        break;
    }
    return proxy;
}

CSPHNavRouteMemoryCtrl::CSPHNavRouteMemoryCtrl(CSPHNavPresCtrl *ctrl)
    : m_wpProxy(CSGNavRouteMemoryProxy::createProxy(sWaypointProxy)),
      m_rpProxy(CSGNavRouteMemoryProxy::createProxy(sRouteProxy)), m_ctrl(ctrl), m_handler(new RouteMemoryAh(this, m_ctrl)),
      m_fsm(new CRouteMemoryFSM(m_handler)), m_operable(0)
{
    if (!m_handler)
        hbAssertFailed(35, sRouteMemoryCtrlFile);
    if (!m_fsm)
        hbAssertFailed(36, sRouteMemoryCtrlFile);
    m_fsm->start();
    for (unsigned short rmID = 0; rmID < 2; rmID++) {
        CSGNavRouteMemoryProxy *proxy = getRMProxy(rmID);
        proxy->requestNotification(0xc0000004, this);
        proxy->requestNotification(0xc0000001, this);
        proxy->requestNotification(0xc0000000, this);
    }
}

void CSPHNavRouteMemoryCtrl::requestRmRouteAdd(const int &rmID, const CHmiRoute &route, const CHBString &name)
{
    CHBTrace trace(&traceRouteMemoryCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestRmRouteAdd, rmID, name.c_str(), route.toString().c_str());
    if (m_operable) {
        m_fsm->setProxy(getRMProxy(rmID));
        CNavRoute navRoute;
        route.convert(navRoute);
        m_fsm->m_route = navRoute;
        m_fsm->m_addName = name;
        m_fsm->requestRouteAdd();
    } else if (trace.isEnabled(2)) {
        trace.critical(sNotOperable);
    }
}

void CSPHNavRouteMemoryCtrl::requestRmRouteGet(const int &rmID, const int &routeID, const CHBString &name)
{
    CHBTrace trace(&traceRouteMemoryCtrl);
    if (trace.isEnabled(64))
        trace.debug(sRequestRmRouteGet, rmID, routeID, name.c_str());
    if (m_operable) {
        m_fsm->setProxy(getRMProxy(rmID));
        m_fsm->m_routeID = routeID;
        m_fsm->m_getName = name;
        m_fsm->requestRouteGet();
    } else if (trace.isEnabled(2)) {
        trace.critical(sNotOperable);
    }
}

void CSPHNavRouteMemoryCtrl::updateRouteInfoVector()
{
    CHBTrace trace(&traceRouteMemoryEvents);
    CHBList<CHmiRouteInfos> routeInfos;
    for (unsigned short rmID = 0; rmID < 2; rmID++) {
        int state;
        const CNavRouteInfoList &infos = getRMProxy(rmID)->getRM_RouteInfoVector(state);
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(64))
                trace.debug(sInfosInvalid, rmID);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sInfos, rmID);
            CHmiRouteInfos rmInfos;
            rmInfos.setRmID(rmID);
            CHBList<CHmiRouteInfo> list;
            for (unsigned short i = 0; i < infos.m_count; i++) {
                CHmiRouteInfo info;
                info.setId(infos[i].m_id);
                info.setName(infos[i].m_name);
                list.append(info);
                if (trace.isEnabled(64))
                    trace.debug(sInfo, rmID, i + 1, infos.m_count, info.m_id, info.m_name.c_str());
            }
            rmInfos.m_infos = list;
            routeInfos.append(rmInfos);
        }
    }
    m_ctrl->updateRmRouteInfos(routeInfos);
}

void CSPHNavRouteMemoryCtrl::processEvent(const CSGNavRouteMemoryNotificationEvent &event)
{
    int type = event.m_resultType;
    CNavRoute currentRoute;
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
    CHBTrace trace(&traceRouteMemoryEvents);
    if (trace.isEnabled(64))
        trace.debug(sProcessEvent, text.c_str(), event.m_id);
    if (isFailedResult(type)) {
        if (trace.isEnabled(2))
            trace.critical(sEventFailed);
        return;
    }
    switch (event.m_id) {
    case 0xc0000004:
        m_operable = 1;
        for (unsigned short rmID = 0; rmID < 2; rmID++) {
            int state;
            int operable = getRMProxy(rmID)->getRM_IsOperable(state);
            if (state != NAV_STATE_VALID) {
                m_operable = 0;
                if (trace.isEnabled(2))
                    trace.critical(sOperableError);
                return;
            }
            m_operable = (m_operable & operable) != 0;
            if (trace.isEnabled(64))
                trace.debug(sOperable, m_operable);
        }
        if (m_operable)
            updateRouteInfoVector();
        break;
    case 0x80000000: {
        int resultCode = 2;
        int resultState;
        int result = m_fsm->getProxy()->getRM_Result(resultState);
        int idState;
        int id = m_fsm->getProxy()->getRM_RouteID(idState);
        if (resultState != NAV_STATE_VALID || idState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sResultError);
            m_fsm->m_resultCode = resultCode;
            m_fsm->m_resultRouteID = id;
            m_fsm->responseResult();
            return;
        }
        convertResult(result, resultCode);
        if (trace.isEnabled(64))
            trace.debug(sResult, result, id);
        m_fsm->m_resultCode = resultCode;
        m_fsm->m_resultRouteID = id;
        m_fsm->responseResult();
        break;
    }
    case 0x80000001: {
        int routeState;
        CNavRoute route = m_fsm->getProxy()->getRM_Route(routeState);
        int idState;
        int id = m_fsm->getProxy()->getRM_RouteID(idState);
        int resultState;
        int result = m_fsm->getProxy()->getRM_Result(resultState);
        int titleState;
        CHBString title = m_fsm->getProxy()->getRM_Title(titleState);
        if (routeState != NAV_STATE_VALID || idState != NAV_STATE_VALID || resultState != NAV_STATE_VALID ||
            titleState != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sRouteError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sRoute, id, result, title.c_str());
        int resultCode = 2;
        convertResult(result, resultCode);
        route.setId(id);
        route.setName(title);
        m_fsm->m_currentRoute = route;
        m_fsm->setCurrentRouteID(id);
        m_fsm->m_getResultCode = resultCode;
        m_fsm->responseRouteGet();
        break;
    }
    case 0xc0000000:
        if (m_operable)
            updateRouteInfoVector();
        break;
    }
}
