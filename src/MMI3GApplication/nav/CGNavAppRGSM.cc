/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"

extern const char s_receivedEVENTBOOTSTRAPDONE[] __asm__("s_093f3b50");
extern const char s_reset[] __asm__("s_093f3b70");
extern const char s_invalidateRouteHandle[] __asm__("s_093f3b78");
extern const char s_requestCurrentStreetSignPostMCSSPState[] __asm__("s_093f3d08");
extern const char s_restartingGuidanceApplyRouteOptions[] __asm__("s_093f3b90");
extern const char s_routeOptionsChangedStartingGuidance[] __asm__("s_093f3bbc");
extern const char s_routeHandleIsInvalidStartingGuidance[] __asm__("s_093f3be8");
extern const char s_routeOptionsNotChangedRestartingGuidance[] __asm__("s_093f3c14");
extern const char s_ignoredStartGuidanceEmptyRoute[] __asm__("s_093f3c44");
extern const char s_empty[] __asm__("s_093f3c6c");
extern const char s_ignoredStartWaypointGuidanceEmptyRoute[] __asm__("s_093f3c70");
extern const char s_enteringStartGuidanceAddToRecentRoutes[] __asm__("s_093f3ca0");
extern const char s_checkingCallPrepareRoute[] __asm__("s_093f3cd0");
extern const char s_callingLIGetPrepareRoute[] __asm__("s_093f3cec");
extern const char s_startRouteGuidance[] __asm__("s_093f69e4");
extern const char s_startRouteGuidanceRouteHandle[] __asm__("s_093f69fc");
extern const char s_format[] __asm__("s_093f6a24");
extern const char s_doStartGuidanceRMUseRouteHandleRouteHandle[] __asm__("s_093f6a28");
extern const char s_setMRouteHandleTo[] __asm__("s_093f6a64");
extern const char s_iPNavPersistenceCtrlClientProcessEventCalled[] __asm__("s_093f6b30");
extern const char s_restoreAttributes[] __asm__("s_093f6b64");
extern const char s_processDestinationIndexIndex[] __asm__("s_093f6a7c");
extern const char s_reachedStopoverAtIndex[] __asm__("s_093f6aa0");
extern const char s_reachedDestinationAtIndex[] __asm__("s_093f6ac0");
extern const char s_invalidValueOfRTCurrentDestinationAttributeIndexL1SizeOf[] __asm__("s_093f6ae0");
extern const CHBTraceInfo traceStatemachineRG __asm__("d_09a6daec");

void CGNavAppRGSM::setRouteOptions(const CNavRouteOption &options)
{
    m_routeOptions = options;
    if (isGuidanceActive())
        restartGuidance(1);
}

void CGNavAppRGSM::saveRemainingRoute()
{
    m_currentRoute.set(m_remainingRoute);
    m_reachedDestinations.set(0);
}

void CGNavAppRGSM::processEvent(int event)
{
    CHBTrace trace(&traceStatemachineRG);
    if (event == NAVAPP_EVENT_BOOTSTRAP_DONE) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedEVENTBOOTSTRAPDONE);
        m_isBootstrapped = event;
        return;
    }
}

void CGNavAppRGSM::reset()
{
    CHBTrace trace(&traceStatemachineRG);
    if (trace.isEnabled(64))
        trace.debug(s_reset);
    m_isGuidanceActive.set(0);
    m_reachedDestinations.set(0);
    m_currentRoute.set(CNavRoute());
    m_remainingRoute = CNavRoute();
    m_ctrl->setRG_IsActive(0);
    m_ctrl->setRG_CurrentRoute(m_currentRoute.get());
    m_ctrl->setRG_NumberOfReachedDestinations(m_reachedDestinations.get());
    m_ctrl->setRG_RemainingRoute(m_remainingRoute);
}

void CGNavAppRGSM::invalidateRouteHandle()
{
    CHBTrace trace(&traceStatemachineRG);
    if (trace.isEnabled(64))
        trace.debug(s_invalidateRouteHandle);
    m_routeHandle.set(0);
}

void CGNavAppRGSM::requestCurrentStreetSignPost()
{
    CHBTrace trace(&traceStatemachineRG);
    if (trace.isEnabled(64))
        trace.debug(s_requestCurrentStreetSignPostMCSSPState, m_signPostState);
    switch (m_signPostState) {
    case 0:
        {
            CNavLocation anyLocation;
            m_ctrl->getNav()->requestLI_GetVicinityDescription(this, anyLocation, 1, 26624);
        }
        m_signPostState = 1;
        break;
    case 1:
        m_signPostState = 2;
        break;
    }
}

void CGNavAppRGSM::restartGuidance(int applyRouteOptions)
{
    CHBTrace trace(&traceStatemachineRG);
    CHBString text;
    text.format(s_restartingGuidanceApplyRouteOptions, applyRouteOptions);
    logText(text);
    CNavRoute route(m_remainingRoute);
    if (applyRouteOptions) {
        for (int i = 0; i < route.size(); i++) {
            CNavRouteOption options(m_routeOptions);
            if (route.getPoint(i).m_option.flags().isFast())
                options.setFast(1);
            if (route.getPoint(i).m_option.flags().isShort())
                options.setShort(1);
            if (route.getPoint(i).m_option.flags().isEconomic())
                options.setEconomic(1);
            if (route.getPoint(i).m_option.flags().isDynamic())
                options.setDynamic(1);
            route.getPoint(i).m_option = options;
        }
    }
    if (route != m_remainingRoute || m_routeHandle.get() == 0) {
        if (route != m_remainingRoute) {
            if (trace.isEnabled(64))
                trace.debug(s_routeOptionsChangedStartingGuidance);
            route.setOption(m_routeOptions);
        } else if (m_routeHandle.get() == 0) {
            if (trace.isEnabled(64))
                trace.debug(s_routeHandleIsInvalidStartingGuidance);
        }
        startGuidance(route, 0);
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_routeOptionsNotChangedRestartingGuidance);
        m_ctrl->getNav()->requestRG_RestartRoute(m_routeHandle.get());
    }
}

void CGNavAppRGSM::startCalculatedGuidance(const CNavRoute &newRoute, int routeHandle, int addToRecentRoutes)
{
    CNavRoute route(trimRoute(newRoute));
    if (route.size() == 0 || (route.size() == 1 && route.getPoint(0).m_details.getDescription().isEmpty())) {
        CHBTrace trace(&traceStatemachineRG);
        trace.warning(s_ignoredStartGuidanceEmptyRoute);
        return;
    }
    if (addToRecentRoutes && m_ctrl->getRecentRoutes()->isEnabled())
        m_ctrl->getRecentRoutes()->addRoute(route, s_empty, 0);
    int isIncomplete = 0;
    for (int i = 0; i < route.size(); i++) {
        if (route.getPoint(0).m_details.getLocation().isEmpty()) {
            isIncomplete = 1;
            break;
        }
    }
    if (isIncomplete) {
        m_preparedRouteHandle = routeHandle;
        m_ctrl->getNav()->requestRG_PrepareRoute(this, route);
        m_prepareState = 2;
        return;
    }
    doStartGuidance(route, 1, routeHandle);
}

void CGNavAppRGSM::startWaypointGuidance(const CNavRoute &newRoute, int addToRecentRoutes)
{
    CNavRoute route(newRoute);
    route.setType(128);
    route = trimRoute(route);
    if (route.size() == 0 || (route.size() == 1 && route.getPoint(0).m_details.getDescription().isEmpty())) {
        CHBTrace trace(&traceStatemachineRG);
        trace.warning(s_ignoredStartWaypointGuidanceEmptyRoute);
        return;
    }
    if (addToRecentRoutes && m_ctrl->getRecentRoutes()->isEnabled())
        m_ctrl->getRecentRoutes()->addRoute(route, s_empty, 0);
    m_ctrl->getNav()->requestRG_PrepareRoute(this, route);
    m_prepareState = 1;
}

void CGNavAppRGSM::startGuidance(const CNavRoute &newRoute, int addToRecentRoutes)
{
    CHBTrace trace(&traceStatemachineRG);
    if (trace.isEnabled(64))
        trace.debug(s_enteringStartGuidanceAddToRecentRoutes, addToRecentRoutes);
    CNavRoute route(trimRoute(newRoute));
    if (route.size() == 0 || (route.size() == 1 && route.getPoint(0).m_details.getDescription().isEmpty())) {
        trace.warning(s_ignoredStartGuidanceEmptyRoute);
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(s_checkingCallPrepareRoute);
    int isIncomplete = 0;
    for (int i = 0; i < route.size(); i++) {
        if (route.getPoint(i).m_details.getLocation().isEmpty() || route.getPoint(i).m_active == 128) {
            isIncomplete = 1;
            break;
        }
    }
    if (addToRecentRoutes && m_ctrl->getRecentRoutes()->isEnabled())
        m_ctrl->getRecentRoutes()->addRoute(route, s_empty, 0);
    if (isIncomplete) {
        if (trace.isEnabled(64))
            trace.debug(s_callingLIGetPrepareRoute);
        m_ctrl->getNav()->requestRG_PrepareRoute(this, route);
        m_prepareState = 1;
        return;
    }
    doStartGuidance(route, 0, 0);
}

void CGNavAppRGSM::doStartGuidance(const CNavRoute &route, int useRouteHandle, int routeHandle)
{
    {
        CHBString text;
        if (!useRouteHandle) {
            text.format(s_startRouteGuidance);
            logText(text);
        } else {
            text.format(s_startRouteGuidanceRouteHandle, routeHandle);
            logText(text);
        }
        CNavStringList lines;
        indentLines(route.describe(lines), s_format, s_format, 1);
        for (int i = 0; i < lines.count(); i++)
            logText(lines.at(i));
    }
    CHBTrace trace(&traceStatemachineRG);
    if (trace.isEnabled(64))
        trace.debug(s_doStartGuidanceRMUseRouteHandleRouteHandle, route.toString().c_str(), useRouteHandle, routeHandle);
    m_currentRoute.set(route);
    m_ctrl->setRG_WP_IsActive(route.isWaypointRoute() != 0);
    m_reachedDestinations.set(0);
    m_ctrl->setRG_CurrentRoute(route);
    m_remainingRoute = route;
    m_ctrl->setRG_RemainingRoute(route);
    m_ctrl->setRG_NumberOfReachedDestinations(0);
    if (!useRouteHandle) {
        trace.info(s_setMRouteHandleTo);
        m_routeHandle.set(0);
        m_ctrl->getNav()->requestNotification(0xc0000037, this);
        m_ctrl->getRouteInfo()->cleanUp();
        m_ctrl->getNav()->requestRG_StartRouteGuidance(route);
    } else {
        m_routeHandle.set(routeHandle);
        m_ctrl->getNav()->requestRG_StartRoute(routeHandle);
    }
}

void CGNavAppRGSM::processPersistenceEvent(int id, unsigned event)
{
    CHBTrace trace(&traceStatemachineRG);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_iPNavPersistenceCtrlClientProcessEventCalled);
    if (event <= 2) {
        if (trace.isEnabled(64))
            trace.debug(s_restoreAttributes);
        if (isGuidanceActive()) {
            m_remainingRoute = m_currentRoute.get();
            for (unsigned i = 0; i < m_reachedDestinations.get(); i++)
                m_remainingRoute.removePoint(0);
            m_ctrl->setRG_CurrentRoute(m_currentRoute.get());
            m_ctrl->setRG_NumberOfReachedDestinations(m_reachedDestinations.get());
            m_ctrl->setRG_RemainingRoute(m_remainingRoute);
            m_ctrl->setRG_WP_IsActive(m_currentRoute.get().isWaypointRoute() != 0);
        }
    }
}

void CGNavAppRGSM::processDestinationIndex(int index)
{
    CHBTrace trace(&traceStatemachineRG);
    if (trace.isEnabled(64))
        trace.debug(s_processDestinationIndexIndex, index);
    if (index < 0) {
        m_ctrl->setRG_NumberOfReachedDestinations(0);
    } else {
        CNavRoute route(m_currentRoute.get());
        if (index <= m_currentRoute.get().size()) {
            if (index == m_currentRoute.get().size()) {
                if (m_ctrl->isRouteCalculationAvailable()) {
                    m_ctrl->getNav()->cancelNotification(0xc0000035, this);
                    m_ignoreRouteUpdate = 1;
                } else {
                    m_ctrl->getNav()->cancelNotification(0xc0000021, this);
                }
            }
            if (index > 0) {
                CHBString text;
                if (index + 1 < m_currentRoute.get().size()) {
                    text.format(s_reachedStopoverAtIndex, index - 1);
                    logText(text);
                } else {
                    text.format(s_reachedDestinationAtIndex, index - 1);
                    logText(text);
                }
                CNavStringList lines;
                indentLines(route.getPoint(index - 1).describe(lines), s_format, s_empty, 1);
                for (int i = 0; i < lines.count(); i++)
                    logText(lines.at(i));
            }
            for (int i = 0; i < index; i++) {
                if (route.size() > 0)
                    route.removePoint(0);
            }
            m_reachedDestinations.set(index);
            m_ctrl->setRG_NumberOfReachedDestinations(m_reachedDestinations.get());
            m_remainingRoute = route;
            m_ctrl->setRG_RemainingRoute(m_remainingRoute);
        } else {
            trace.warning(s_invalidValueOfRTCurrentDestinationAttributeIndexL1SizeOf, index, m_currentRoute.get().size());
        }
    }
}
