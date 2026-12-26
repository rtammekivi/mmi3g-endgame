/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"

extern const char s_enteringRicCalculateRouteR[] __asm__("s_093f6d98");
extern const char s_routeCalculationRequiresRT2[] __asm__("s_093f6d4c");
extern const char s_enteringRicAddRouteR[] __asm__("s_093f6d30");
extern const char s_noRouteCalculatedYetOrRouteIs[] __asm__("s_093f6d6c");
extern const char s_enteringRicAddAlternativeRoute[] __asm__("s_093f6fe4");
extern const char s_noRouteCalculatedYetNotAbleTo[] __asm__("s_093f7004");
extern const char s_enteringRicAlterRouteOptions[] __asm__("s_093f7048");
extern const char s_noRouteCalculatedYetNotAbleTo2[] __asm__("s_093f7068");
extern const char s_enteringRicCalculateNextRoute[] __asm__("s_093f6fc4");
extern const char s_enteringRicCleanUp[] __asm__("s_093f710c");
extern const char s_enteringRicAbortRestartGuidance[] __asm__("s_093f7200");
extern const char s_enteringRicCalculate[] __asm__("s_093f6e90");
extern const char s_empty[] __asm__("s_093f6d08");
extern const char s_noValidLocationInRILocationFound[] __asm__("s_093f6ea8");
extern const char s_enteringRicCalculateStopoverIndex[] __asm__("s_093f727c");
extern const char s_addingLocationAtIndex[] __asm__("s_093f72a4");
extern const char s_addingLocationAtEndOfRoute[] __asm__("s_093f72c0");
extern const char s_invalidIndexInRicCalculateStopover[] __asm__("s_093f72e0");
extern const char s_enteringRicRemoveRouteIndex[] __asm__("s_093f7bd8");
extern const char s_invalidRouteIndexInRICRemoveRoute[] __asm__("s_093f7bfc");
extern const char s_couldNotRead_RG_RouteHandle[] __asm__("s_093f70a4");
extern const char s_couldNotRead_RG_RouteCalculateState[] __asm__("s_093f70d4");
extern const CHBTraceInfo traceStatemachineRIC __asm__("d_09a6daf8");

void CGNavAppRISM::ricCalculateRoute(const CNavRoute &route)
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicCalculateRouteR, route.toString().c_str());
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(76, 1, 0, 0);
    }
    m_useLocation = 0;
    m_ctrl->setRIC_ActiveLeg(0);
    calculateFirstRoute(route, 76);
}

void CGNavAppRISM::ricAddRoute(const CNavRoute &route)
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicAddRouteR, route.toString().c_str());
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(74, 1, 0, 0);
    }
    CGNavAppStub *stub = &m_ctrl->m_stub;
    if (stub->m_ricRoutes.get().count() > 0 && route.size() > 0) {
        appendRoute(route);
        m_ctrl->sendRIC_Result(74, 0, m_ctrl->getStub().m_ricRoutes.get().count() - 1, -1);
        return;
    }
    trace.warning(s_noRouteCalculatedYetOrRouteIs);
    m_ctrl->sendRIC_Result(74, 1, 0, 0);
}

void CGNavAppRISM::ricAddAlternativeRoute()
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicAddAlternativeRoute);
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(72, 1, 0, 0);
    }
    const CGNavAppRouteList &routes = m_ctrl->getStub().m_ricRoutes.get();
    if (routes.count() > 0) {
        CNavRoute route(routes.at(routes.count() - 1).m_route);
        int isExhausted = 0;
        CNavRouteOption options(route.getPoint(0).m_option);
        if (options.isFast()) {
            options.setFast(0);
            options.setShort(1);
        } else if (options.isShort()) {
            options.setShort(0);
            options.setEconomic(1);
        } else if (options.isEconomic()) {
            options.setEconomic(0);
            options.setDynamic(1);
        } else if (options.isDynamic()) {
            isExhausted = 1;
        } else {
            options.setFast(1);
        }
        if (!isExhausted) {
            route.setOption(options);
            appendRoute(route);
            m_ctrl->sendRIC_Result(72, 0, routes.count() - 1, -1);
            return;
        }
    }
    trace.warning(s_noRouteCalculatedYetNotAbleTo);
    m_ctrl->sendRIC_Result(72, 1, 0, 0);
}

void CGNavAppRISM::ricAlterRouteOptions(const CNavRouteOption &options)
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicAlterRouteOptions);
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(75, 1, 0, 0);
    }
    const CGNavAppRouteList &routes = m_ctrl->getStub().m_ricRoutes.get();
    if (routes.count() > 0) {
        CNavRoute route(routes.at(routes.count() - 1).m_route);
        route.setOption(options);
        appendRoute(route);
        m_ctrl->sendRIC_Result(75, 0, routes.count() - 1, -1);
        return;
    }
    trace.warning(s_noRouteCalculatedYetNotAbleTo2);
    m_ctrl->sendRIC_Result(75, 1, 0, 0);
}

int CGNavAppRISM::calculateNextRoute()
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicCalculateNextRoute);
    const CGNavAppRouteList &routes = m_ctrl->getStub().m_ricRoutes.get();
    if (routes.count() && m_ctrl->getStub().m_ricCurrentRouteIndex.get() < routes.count() - 1) {
        m_ctrl->setRIC_CurrentRouteIndex(m_ctrl->getStub().m_ricCurrentRouteIndex.get() + 1);
        CGNavAppStub *stub = &m_ctrl->m_stub;
        const CNavRoute &route = routes.at(stub->m_ricCurrentRouteIndex.get()).m_route;
        m_ctrl->getNav()->requestRG_CalculateRoute(route, 0, 0);
        m_ctrl->setRIC_Status(1);
        setState(2);
        return 1;
    }
    return 0;
}

void CGNavAppRISM::updateRoute(int routeHandle, int leg, int state, const CGNavAppRouteEvent &info)
{
    CGNavAppRouteList routes(m_ctrl->getStub().m_ricRoutes.get());
    for (int i = 0; i < routes.count(); i++) {
        if (routes.at(i).m_routeHandle == routeHandle) {
            routes.at(i).setCalculationState(leg, state);
            routes.at(i).setCalculationInfo(leg, info);
            m_ctrl->setRIC_Routes(routes);
            return;
        }
    }
}

void CGNavAppRISM::setPendingRouteState(int state)
{
    CGNavAppRouteList routes(m_ctrl->getStub().m_ricRoutes.get());
    for (int i = 0; i < routes.count(); i++) {
        if (routes.at(i).m_states.at(0) == 0 || routes.at(i).m_states.at(0) == 1) {
            for (int leg = 0; leg < routes.at(i).m_states.count(); leg++)
                routes.at(i).m_states.at(leg) = state;
            m_ctrl->setRIC_Routes(routes);
            return;
        }
    }
}

void CGNavAppRISM::calculateFirstRoute(const CNavRoute &route, int requestId)
{
    if (!m_ctrl->m_stub.m_ricStatus.get()) {
        if (m_ctrl->getRouteGuidance()->isGuidanceActive()) {
            m_resumeGuidance.set(1);
            m_previousRoute.set(m_ctrl->m_stub.m_rgCurrentRoute.get());
        } else {
            m_resumeGuidance.set(0);
        }
    }
    CGNavAppRouteList routes;
    CGNavAppRoute entry(route);
    routes.append(entry);
    m_ctrl->setRIC_Routes(routes);
    unsigned idx = 0;
    routes.at(idx).m_routeHandle = -1;
    m_ctrl->setRIC_CurrentRouteIndex(idx);
    m_ctrl->setRIC_Status(1);
    m_ctrl->getRouteGuidance()->suspendGuidance();
    stopCalculation();
    m_ctrl->sendRIC_Result(requestId, 0, idx, -1);
}

void CGNavAppRISM::appendRoute(const CNavRoute &route)
{
    CGNavAppRouteList routes(m_ctrl->getStub().m_ricRoutes.get());
    CGNavAppRoute entry(route);
    routes.append(entry);
    if (m_ctrl->m_stub.m_ricStatus.get() == 2) {
        m_ctrl->getNav()->requestRG_CalculateRoute(route, 0, 0);
        m_ctrl->setRIC_CurrentRouteIndex(routes.count() - 1);
        m_ctrl->setRIC_Status(1);
        routes.at(routes.count() - 1).m_routeHandle = -1;
        setState(2);
        m_ctrl->getNav()->requestNotification(0xc0000035, this);
    }
    m_ctrl->setRIC_Routes(routes);
}

void CGNavAppRISM::ricCleanUp()
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicCleanUp);
    if (!m_ctrl->isRouteCalculationAvailable())
        return;
    if (!m_ctrl->m_stub.m_ricRoutes.get().size())
        return;
    m_useLocation = 0;
    m_ctrl->setRIC_ActiveLeg(0);
    m_ctrl->setRIC_CurrentRouteIndex(0);
    m_ctrl->setRIC_Status(0);
    m_ctrl->setRIC_Routes(CGNavAppRouteList());
    stopCalculation();
    m_previousRoute.set(CNavRoute());
    m_resumeGuidance.set(0);
}

void CGNavAppRISM::ricAbort(int restartGuidance)
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicAbortRestartGuidance, restartGuidance);
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(70, 1, 0, 0);
    }
    if (!m_ctrl->m_stub.m_ricRoutes.get().size())
        m_ctrl->sendRIC_Result(70, 1, 0, 0);
    m_useLocation = 0;
    m_ctrl->setRIC_ActiveLeg(0);
    m_ctrl->setRIC_CurrentRouteIndex(0);
    m_ctrl->setRIC_Status(0);
    m_ctrl->setRIC_Routes(CGNavAppRouteList());
    stopCalculation();
    if (m_resumeGuidance.get() && restartGuidance) {
        CNavRoute route(m_previousRoute.get());
        removeReachedPoints(route);
        m_ctrl->getRouteGuidance()->startGuidance(route, 0);
    }
    m_previousRoute.set(CNavRoute());
    m_resumeGuidance.set(0);
    m_ctrl->sendRIC_Result(70, 0, 0, 0);
}

void CGNavAppRISM::ricCalculate()
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicCalculate);
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(69, 1, 0, 0);
    }
    if (m_ctrl->getStub().m_riLocation.get() == CNavLocationDetails(CNavLocation(), s_empty)) {
        trace.warning(s_noValidLocationInRILocationFound);
        m_ctrl->sendRIC_Result(69, 1, 0, 0);
        return;
    }
    m_useLocation = 1;
    CNavRoute route(CNavRoutePoint(m_ctrl->getStub().m_riLocation.get(), m_ctrl->getStub().m_riRouteOptions.get(), 1));
    m_ctrl->setRIC_ActiveLeg(0);
    calculateFirstRoute(route, 69);
}

void CGNavAppRISM::ricCalculateStopover(int index)
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicCalculateStopoverIndex, index);
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(73, 1, 0, 0);
    }
    if (m_ctrl->getStub().m_riLocation.get() == CNavLocationDetails(CNavLocation(), s_empty)) {
        trace.warning(s_noValidLocationInRILocationFound);
        m_ctrl->sendRIC_Result(73, 1, 0, 0);
        return;
    }
    m_useLocation = 1;
    CNavRoute route(m_ctrl->getRouteGuidance()->getCurrentRoute());
    if (index <= route.size()) {
        if (index < route.size()) {
            if (trace.isEnabled(64))
                trace.debug(s_addingLocationAtIndex, index);
            route.insertPoint(index, CNavRoutePoint(m_location, m_routeOptions, 1));
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_addingLocationAtEndOfRoute);
            route.appendPoint(CNavRoutePoint(m_location, m_routeOptions, 1));
        }
        m_ctrl->setRIC_ActiveLeg(index);
        calculateFirstRoute(route, 73);
    } else {
        trace.warning(s_invalidIndexInRicCalculateStopover);
        m_ctrl->sendRIC_Result(73, 1, 0, 0);
    }
}

void CGNavAppRISM::ricRemoveRoute(int index)
{
    CHBTrace trace(&traceStatemachineRIC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringRicRemoveRouteIndex, index);
    if (!m_ctrl->isRouteCalculationAvailable()) {
        trace.warning(s_routeCalculationRequiresRT2);
        m_ctrl->sendRIC_Result(77, 1, 0, 0);
    }
    CGNavAppStub *stub = &m_ctrl->m_stub;
    const CGNavAppRouteList &currentRoutes = stub->m_ricRoutes.get();
    if (index >= currentRoutes.size()) {
        trace.warning(s_invalidRouteIndexInRICRemoveRoute);
        m_ctrl->sendRIC_Result(77, 1, 0, 0);
        return;
    }
    CGNavAppRouteList routes(m_ctrl->getStub().m_ricRoutes.get());
    int routeHandle = routes.at(index).handle();
    if (routes.at(index).handle() > 0) {
        if (!isRouteCalculated(routes.at(index).handle()) && !hasRouteFailed(routes.at(index).handle())) {
            if (!calculateNextRoute()) {
                m_ctrl->setRIC_Status(2);
                m_ctrl->getNav()->cancelNotification(0xc0000035, this);
            }
        }
        m_ctrl->getNav()->requestRG_DeleteRoute(routes.at(index).handle());
    }
    routes.remove(index, index);
    m_ctrl->setRIC_Routes(routes);
    m_ctrl->sendRIC_Result(77, 0, index, routeHandle);
}

void CGNavAppRISM::processCalculationState()
{
    CHBTrace trace(&traceStatemachineRIC);
    int state;
    int routeHandle = m_ctrl->getNav()->getRG_RouteHandle(state);
    if (state != 2)
        trace.warning(s_couldNotRead_RG_RouteHandle);
    if (state == 2) {
        int calculateState = m_ctrl->getNav()->getRG_RouteCalculateState(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_RouteCalculateState);
        if (state == 2) {
            const CGNavAppRouteList &routes = m_ctrl->getStub().m_ricRoutes.get();
            if (((routeHandle == 0) & (calculateState == 3)) || isRouteCalculated(routeHandle) || hasRouteFailed(routeHandle)) {
                if (!calculateNextRoute()) {
                    for (int i = 0; i < routes.count(); i++) {
                        if (!routes.at(i).isCalculated(1) && !routes.at(i).hasFailed())
                            return;
                    }
                    m_ctrl->setRIC_Status(2);
                    if (m_state == 2)
                        setState(0);
                    m_ctrl->getNav()->cancelNotification(0xc0000035, this);
                    return;
                }
            }
        }
    }
}
