/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"

extern const char s_setStateTo[] __asm__("s_093f6e04");
extern const char s_empty[] __asm__("s_093f6d08");
extern const char s_noLocationSetInStartGuidance[] __asm__("s_093f6d0c");
extern const char s_canTProcessSetLocationAlreadyBusy[] __asm__("s_093f6eec");
extern const char s_doATransformOfTheGeoCoordinate[] __asm__("s_093f6f14");
extern const char s_requestDetailsOfLocation[] __asm__("s_093f6f3c");
extern const char s_detailsAlreadyThereDoNotRequestThem[] __asm__("s_093f6f58");
extern const char s_addingLocationAtIndex[] __asm__("s_093f72a4");
extern const char s_addingLocationAtEndOfRoute[] __asm__("s_093f72c0");
extern const char s_startingGuidance[] __asm__("s_093f6e34");
extern const char s_invalidIndexInAddStopover[] __asm__("s_093f7308");
extern const char s_noLocationSetInAddStopover[] __asm__("s_093f7328");
extern const char s_removingLocationAtIndex[] __asm__("s_093f7228");
extern const char s_invalidIndexInRemoveStopover[] __asm__("s_093f7248");
extern const char s_replacingLocationAtIndex[] __asm__("s_093f6e14");
extern const char s_invalidIndexInReplaceStopover[] __asm__("s_093f6e48");
extern const char s_noLocationSetInReplaceStopover[] __asm__("s_093f6e6c");
extern const char s_iPNavPersistenceCtrlClientProcessEventCalled[] __asm__("s_093f6dbc");
extern const char s_restoreAttributes[] __asm__("s_093f6df0");
extern const CHBTraceInfo traceStatemachineRI __asm__("d_09a6db04");

void CGNavAppRISM::setState(int state)
{
    CHBTrace trace(&traceStatemachineRI);
    if (trace.isEnabled(64))
        trace.debug(s_setStateTo, state);
    m_state = state;
}

void CGNavAppRISM::setRouteOptions(const CNavRouteOption &options)
{
    CHBTrace trace(&traceStatemachineRI);
    m_routeOptions = options;
    m_ctrl->setRI_RouteOptions(m_routeOptions);
    m_ctrl->sendRI_Result(56, 0);
}

void CGNavAppRISM::startGuidance()
{
    CHBTrace trace(&traceStatemachineRI);
    if (m_hasLocation) {
        m_ctrl->getLastDestinations()->addLastDestination(m_location, s_empty, 0);
        m_ctrl->getRouteGuidance()->startGuidance(CNavRoute(m_location, m_routeOptions), 1);
        m_ctrl->sendRI_Result(53, 0);
    } else {
        trace.warning(s_noLocationSetInStartGuidance);
        m_ctrl->sendRI_Result(53, 1);
    }
}

void CGNavAppRISM::setLocation(const CNavLocationDetails &location, const int &isDefaultRouteOptionsSet)
{
    CHBTrace trace(&traceStatemachineRI);
    if (m_isBusy) {
        trace.warning(s_canTProcessSetLocationAlreadyBusy);
        m_ctrl->sendRI_Result(52, 1);
    }
    if (isDefaultRouteOptionsSet) {
        m_routeOptions = m_ctrl->getETC()->getDefaultRouteOptions();
        m_ctrl->setRI_RouteOptions(m_routeOptions);
    }
    m_isTransformed = 0;
    if (location.getLocation().isEmpty()) {
        if (location.getDescription().size() == 1 && location.getDescription().at(0).getCriterion() == 124) {
            if (trace.isEnabled(64))
                trace.debug(s_doATransformOfTheGeoCoordinate);
            m_isBusy = 1;
            m_isTransformed = 1;
            m_ctrl->getNav()->requestLI_GetLocationDescriptionTransform(responseListener(), location.getDescription());
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_requestDetailsOfLocation);
            m_isBusy = 1;
            m_location = location;
            m_ctrl->getNav()->requestLI_GetDetails(responseListener(), location.getDescription());
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_detailsAlreadyThereDoNotRequestThem);
        m_hasLocation = 1;
        m_location = mergeLocations(location.getDescription(), location.getLocation(), location.getDetails(), 0);
        m_location.setTitle(location.getTitle());
        m_ctrl->setRI_Location(m_location);
        m_ctrl->sendRI_Result(52, 0);
    }
}

void CGNavAppRISM::addStopover(int index)
{
    CHBTrace trace(&traceStatemachineRI);
    if (m_hasLocation) {
        m_ctrl->getLastDestinations()->addLastDestination(m_location, s_empty, 0);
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
            if (trace.isEnabled(64))
                trace.debug(s_startingGuidance);
            m_ctrl->getRouteGuidance()->startGuidance(route, 1);
            m_ctrl->sendRI_Result(54, 0);
        } else {
            trace.warning(s_invalidIndexInAddStopover);
            m_ctrl->sendRI_Result(54, 1);
        }
    } else {
        trace.warning(s_noLocationSetInAddStopover);
        m_ctrl->sendRI_Result(54, 1);
    }
}

void CGNavAppRISM::removeStopover(int index)
{
    CHBTrace trace(&traceStatemachineRI);
    CNavRoute route(m_ctrl->getRouteGuidance()->getCurrentRoute());
    if (index < route.size()) {
        if (trace.isEnabled(64))
            trace.debug(s_removingLocationAtIndex, index);
        route.removePoint(index);
        if (trace.isEnabled(64))
            trace.debug(s_startingGuidance);
        m_ctrl->getRouteGuidance()->startGuidance(route, 1);
        m_ctrl->sendRI_Result(55, 0);
    } else {
        trace.warning(s_invalidIndexInRemoveStopover);
        m_ctrl->sendRI_Result(55, 1);
    }
}

void CGNavAppRISM::replaceStopover(int index)
{
    CHBTrace trace(&traceStatemachineRI);
    if (m_hasLocation) {
        m_ctrl->getLastDestinations()->addLastDestination(m_location, s_empty, 0);
        CNavRoute route(m_ctrl->getRouteGuidance()->getCurrentRoute());
        if (index < route.size()) {
            if (trace.isEnabled(64))
                trace.debug(s_replacingLocationAtIndex, index);
            route.getPoint(index) = CNavRoutePoint(m_location, m_routeOptions, 1);
            if (trace.isEnabled(64))
                trace.debug(s_startingGuidance);
            m_ctrl->getRouteGuidance()->startGuidance(route, 1);
            m_ctrl->sendRI_Result(57, 0);
        } else {
            trace.warning(s_invalidIndexInReplaceStopover);
            m_ctrl->sendRI_Result(57, 1);
        }
    } else {
        trace.warning(s_noLocationSetInReplaceStopover);
        m_ctrl->sendRI_Result(57, 1);
    }
}

void CGNavAppRISM::processPersistenceEvent(int id, unsigned event)
{
    CHBTrace trace(&traceStatemachineRI);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_iPNavPersistenceCtrlClientProcessEventCalled);
    if (event <= 2) {
        if (trace.isEnabled(64))
            trace.debug(s_restoreAttributes);
        if (!m_ctrl->getRouteGuidance()->isGuidanceActive() && m_resumeGuidance.get()) {
            m_ctrl->setRG_CurrentRoute(m_previousRoute.get());
            m_ctrl->setRG_NumberOfReachedDestinations(0);
            m_ctrl->setRG_RemainingRoute(m_previousRoute.get());
        }
    }
}
