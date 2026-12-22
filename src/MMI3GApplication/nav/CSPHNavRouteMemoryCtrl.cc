/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN25CSGNavRouteMemoryListenerC2Ev=0x08dcd274 _ZTV22CSPHNavRouteMemoryCtrl=0x09572cec _ZN13RouteMemoryAhC1EP25CSGNavRouteMemoryListenerP15CSPHNavPresCtrl=0x0859cf00 _ZN15CRouteMemoryFSMC1EP13RouteMemoryAh=0x085a87c0 _ZN22CSPHNavRouteMemoryCtrlC1EP15CSPHNavPresCtrl=0x0859015c */
#include "CSPHNavRouteMemoryCtrl.h"

extern const CHBTraceInfo traceRouteMemoryCtrl __asm__("d_09ce122c");
extern const char sWaypointProxy[] __asm__("s_09572d68");
extern const char sRouteProxy[] __asm__("s_09572d74");
extern const char sRouteMemoryCtrlFile[] __asm__("s_09572d80");
extern const char sGetRMProxy[] __asm__("s_09572d00");
extern const char sGetRMProxyInvalid[] __asm__("s_09572d30");
extern const char sRequestRmRouteAdd[] __asm__("s_09572d9c");
extern const char sRequestRmRouteGet[] __asm__("s_09572ee4");
extern const char sNotOperable[] __asm__("s_09572de8");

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
