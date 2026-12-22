/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppStateMachines.h"
#include "CSGNavEvents.h"

extern const char s_nop_LI_GetPrepareRouteResult[] __asm__("s_093f3da8");
extern const char s_invalid_LI_GetPrepareRouteResult[] __asm__("s_093f3df0");
extern const char s_dataInvalid_LI_GetPrepareRouteResult[] __asm__("s_093f3e3c");
extern const char s_requestError_LI_GetPrepareRouteResult[] __asm__("s_093f3e8c");
extern const char s_requestBusy_LI_GetPrepareRouteResult[] __asm__("s_093f3ee0");
extern const char s_couldNotRead_ResultCode[] __asm__("s_093f3f30");
extern const char s_couldNotRead_PreparedRoute[] __asm__("s_093f3f5c");
extern const char s_empty[] __asm__("s_093f3c6c");
extern const char s_receivedUnexpectedLIGetPrepareRouteResult[] __asm__("s_093f3f8c");
extern const char s_nop_RG_BlockRouteAccepted[] __asm__("s_093f3fbc");
extern const char s_invalid_RG_BlockRouteAccepted[] __asm__("s_093f4000");
extern const char s_dataInvalid_RG_BlockRouteAccepted[] __asm__("s_093f4048");
extern const char s_requestError_RG_BlockRouteAccepted[] __asm__("s_093f4098");
extern const char s_requestBusy_RG_BlockRouteAccepted[] __asm__("s_093f40e8");
extern const char s_nop_SO_GetVicinityDescriptionResult[] __asm__("s_093f4138");
extern const char s_invalid_SO_GetVicinityDescriptionResult[] __asm__("s_093f4188");
extern const char s_dataInvalid_SO_GetVicinityDescriptionResult[] __asm__("s_093f41dc");
extern const char s_requestError_SO_GetVicinityDescriptionResult[] __asm__("s_093f4234");
extern const char s_requestBusy_SO_GetVicinityDescriptionResult[] __asm__("s_093f428c");
extern const char s_couldNotRead_CurrentSignPost[] __asm__("s_093f42e4");
extern const char s_receivedUnexpectedSOGetVicinityDescriptionResultInStateCSSP[] __asm__("s_093f4314");
extern const char s_nop_RG_RouteGuidanceState[] __asm__("s_093f435c");
extern const char s_invalid_RG_RouteGuidanceState[] __asm__("s_093f43a0");
extern const char s_dataInvalid_RG_RouteGuidanceState[] __asm__("s_093f43e8");
extern const char s_requestError_RG_RouteGuidanceState[] __asm__("s_093f4438");
extern const char s_requestBusy_RG_RouteGuidanceState[] __asm__("s_093f4488");
extern const char s_couldNotRead_RG_RouteGuidanceState[] __asm__("s_093f44d8");
extern const char s_guidanceIsActive[] __asm__("s_093f4510");
extern const char s_guidanceIsNotActive[] __asm__("s_093f4524");
extern const char s_nop_RT_CurrentDestinationAttributeIndexL1[] __asm__("s_093f453c");
extern const char s_invalid_RT_CurrentDestinationAttributeIndexL1[] __asm__("s_093f4590");
extern const char s_dataInvalid_RT_CurrentDestinationAttributeIndexL1[] __asm__("s_093f45e8");
extern const char s_requestError_RT_CurrentDestinationAttributeIndexL1[] __asm__("s_093f4648");
extern const char s_requestBusy_RT_CurrentDestinationAttributeIndexL1[] __asm__("s_093f46a8");
extern const char s_couldNotRead_RT_CurrentDestinationAttributeIndexL1[] __asm__("s_093f4708");
extern const char s_nop_RT2_Route[] __asm__("s_093f4750");
extern const char s_invalid_RT2_Route[] __asm__("s_093f4788");
extern const char s_dataInvalid_RT2_Route[] __asm__("s_093f47c4");
extern const char s_requestError_RT2_Route[] __asm__("s_093f4808");
extern const char s_requestBusy_RT2_Route[] __asm__("s_093f484c");
extern const char s_couldNotRead_RT2_Route[] __asm__("s_093f4890");
extern const char s_ignoreUpdateOnRT2RouteMIgnoreRT2Route[] __asm__("s_093f48bc");
extern const char s_couldNotRead_RT2_Ways[] __asm__("s_093f48ec");
extern const char s_removingAllWaysAsRT2RouteIs[] __asm__("s_093f4914");
extern const char s_mismatchBetweenSGNavRGRouteHandleAndRT2[] __asm__("s_093f4940");
extern const char s_nop_SO_PosPositionDescription[] __asm__("s_093f49a0");
extern const char s_invalid_SO_PosPositionDescription[] __asm__("s_093f49e8");
extern const char s_dataInvalid_SO_PosPositionDescription[] __asm__("s_093f4a34");
extern const char s_requestError_SO_PosPositionDescription[] __asm__("s_093f4a88");
extern const char s_requestBusy_SO_PosPositionDescription[] __asm__("s_093f4adc");
extern const char s_couldNotRead_SO_PosPositionDescription[] __asm__("s_093f4b30");
extern const char s_nop_RG_RouteHandle[] __asm__("s_093f4b6c");
extern const char s_invalid_RG_RouteHandle[] __asm__("s_093f4bac");
extern const char s_dataInvalid_RG_RouteHandle[] __asm__("s_093f4bf0");
extern const char s_requestError_RG_RouteHandle[] __asm__("s_093f4c38");
extern const char s_requestBusy_RG_RouteHandle[] __asm__("s_093f4c80");
extern const char s_couldNotRead_RG_RouteHandle[] __asm__("s_093f4cc8");
extern const char s_receivedRouteHandleForCurrentRoute[] __asm__("s_093f4cf8");
extern const char s_nop_RG_AirDistanceToNextDestination[] __asm__("s_093f4d24");
extern const char s_invalid_RG_AirDistanceToNextDestination[] __asm__("s_093f4d74");
extern const char s_dataInvalid_RG_AirDistanceToNextDestination[] __asm__("s_093f4dc8");
extern const char s_requestError_RG_AirDistanceToNextDestination[] __asm__("s_093f4e20");
extern const char s_requestBusy_RG_AirDistanceToNextDestination[] __asm__("s_093f4e78");
extern const char s_couldNotRead_RG_AirDistanceToNextDestination[] __asm__("s_093f4ed0");
extern const char s_nop_RG_CurrentStreet[] __asm__("s_093f4f10");
extern const char s_invalid_RG_CurrentStreet[] __asm__("s_093f4f50");
extern const char s_dataInvalid_RG_CurrentStreet[] __asm__("s_093f4f94");
extern const char s_requestError_RG_CurrentStreet[] __asm__("s_093f4fdc");
extern const char s_requestBusy_RG_CurrentStreet[] __asm__("s_093f5028");
extern const char s_couldNotRead_RG_CurrentStreet[] __asm__("s_093f5070");
extern const char s_nop_RG_DirectionToNextDestination[] __asm__("s_093f50a0");
extern const char s_invalid_RG_DirectionToNextDestination[] __asm__("s_093f50ec");
extern const char s_dataInvalid_RG_DirectionToNextDestination[] __asm__("s_093f513c");
extern const char s_requestError_RG_DirectionToNextDestination[] __asm__("s_093f5194");
extern const char s_requestBusy_RG_DirectionToNextDestination[] __asm__("s_093f51ec");
extern const char s_couldNotRead_RG_DirectionToNextDestination[] __asm__("s_093f5244");
extern const char s_nop_RG_DistanceToNextManeuver[] __asm__("s_093f5284");
extern const char s_invalid_RG_DistanceToNextManeuver[] __asm__("s_093f52cc");
extern const char s_dataInvalid_RG_DistanceToNextManeuver[] __asm__("s_093f5318");
extern const char s_requestError_RG_DistanceToNextManeuver[] __asm__("s_093f536c");
extern const char s_requestBusy_RG_DistanceToNextManeuver[] __asm__("s_093f53c0");
extern const char s_couldNotRead_RG_DistanceToNextManeuver[] __asm__("s_093f5414");
extern const char s_nop_RG_DistanceToNextDestination[] __asm__("s_093f5450");
extern const char s_invalid_RG_DistanceToNextDestination[] __asm__("s_093f549c");
extern const char s_dataInvalid_RG_DistanceToNextDestination[] __asm__("s_093f54ec");
extern const char s_requestError_RG_DistanceToNextDestination[] __asm__("s_093f5540");
extern const char s_requestBusy_RG_DistanceToNextDestination[] __asm__("s_093f5598");
extern const char s_couldNotRead_RG_DistanceToNextDestination[] __asm__("s_093f55ec");
extern const char s_nop_RG_LaneRecommendation[] __asm__("s_093f5628");
extern const char s_invalid_RG_LaneRecommendation[] __asm__("s_093f566c");
extern const char s_dataInvalid_RG_LaneRecommendation[] __asm__("s_093f56b4");
extern const char s_requestError_RG_LaneRecommendation[] __asm__("s_093f5704");
extern const char s_requestBusy_RG_LaneRecommendation[] __asm__("s_093f5754");
extern const char s_couldNotRead_RG_LaneRecommendation[] __asm__("s_093f57a4");
extern const char s_nop_RG_NextManeuverDescriptor[] __asm__("s_093f57dc");
extern const char s_invalid_RG_NextManeuverDescriptor[] __asm__("s_093f5824");
extern const char s_dataInvalid_RG_NextManeuverDescriptor[] __asm__("s_093f5870");
extern const char s_requestError_RG_NextManeuverDescriptor[] __asm__("s_093f58c4");
extern const char s_requestBusy_RG_NextManeuverDescriptor[] __asm__("s_093f5918");
extern const char s_couldNotRead_RG_NextManeuverDescriptor[] __asm__("s_093f596c");
extern const char s_nop_RG_NextManeuverDescriptorEx[] __asm__("s_093f59a8");
extern const char s_invalid_RG_NextManeuverDescriptorEx[] __asm__("s_093f59f4");
extern const char s_dataInvalid_RG_NextManeuverDescriptorEx[] __asm__("s_093f5a44");
extern const char s_requestError_RG_NextManeuverDescriptorEx[] __asm__("s_093f5a98");
extern const char s_requestBusy_RG_NextManeuverDescriptorEx[] __asm__("s_093f5aec");
extern const char s_couldNotRead_RG_NextManeuverDescriptorEx[] __asm__("s_093f5b40");
extern const char s_nop_RG_TurnToStreet[] __asm__("s_093f5b7c");
extern const char s_invalid_RG_TurnToStreet[] __asm__("s_093f5bbc");
extern const char s_dataInvalid_RG_TurnToStreet[] __asm__("s_093f5c00");
extern const char s_requestError_RG_TurnToStreet[] __asm__("s_093f5c48");
extern const char s_requestBusy_RG_TurnToStreet[] __asm__("s_093f5c90");
extern const char s_couldNotRead_RG_TurnToStreet[] __asm__("s_093f5cd8");
extern const char s_nop_RG_UnfulfilledRouteOptions[] __asm__("s_093f5d08");
extern const char s_invalid_RG_UnfulfilledRouteOptions[] __asm__("s_093f5d54");
extern const char s_dataInvalid_RG_UnfulfilledRouteOptions[] __asm__("s_093f5da4");
extern const char s_requestError_RG_UnfulfilledRouteOptions[] __asm__("s_093f5df8");
extern const char s_requestBusy_RG_UnfulfilledRouteOptions[] __asm__("s_093f5e4c");
extern const char s_couldNotRead_RG_UnfulfilledRouteOptions[] __asm__("s_093f5ea0");
extern const char s_nop_RG_TimeToNextDestination[] __asm__("s_093f5edc");
extern const char s_invalid_RG_TimeToNextDestination[] __asm__("s_093f5f24");
extern const char s_dataInvalid_RG_TimeToNextDestination[] __asm__("s_093f5f70");
extern const char s_requestError_RG_TimeToNextDestination[] __asm__("s_093f5fc0");
extern const char s_requestBusy_RG_TimeToNextDestination[] __asm__("s_093f6014");
extern const char s_couldNotRead_RG_TimeToNextDestination[] __asm__("s_093f6064");
extern const char s_nop_RG_TimeToNextDestinationEx[] __asm__("s_093f609c");
extern const char s_invalid_RG_TimeToNextDestinationEx[] __asm__("s_093f60e8");
extern const char s_dataInvalid_RG_TimeToNextDestinationEx[] __asm__("s_093f6138");
extern const char s_requestError_RG_TimeToNextDestinationEx[] __asm__("s_093f618c");
extern const char s_requestBusy_RG_TimeToNextDestinationEx[] __asm__("s_093f61e0");
extern const char s_couldNotRead_RG_TimeToNextDestinationEx[] __asm__("s_093f6234");
extern const char s_nop_RG_SignpostDescription[] __asm__("s_093f6270");
extern const char s_invalid_RG_SignpostDescription[] __asm__("s_093f62b8");
extern const char s_dataInvalid_RG_SignpostDescription[] __asm__("s_093f6304");
extern const char s_requestError_RG_SignpostDescription[] __asm__("s_093f6354");
extern const char s_requestBusy_RG_SignpostDescription[] __asm__("s_093f63a4");
extern const char s_couldNotRead_RG_SignpostDescription[] __asm__("s_093f63f4");
extern const char s_nop_RG_EstimatedTravelTimeOfNextAnnouncement[] __asm__("s_093f642c");
extern const char s_invalid_RG_EstimatedTravelTimeOfNextAnnouncement[] __asm__("s_093f6484");
extern const char s_dataInvalid_RG_EstimatedTravelTimeOfNextAnnouncement[] __asm__("s_093f64e0");
extern const char s_requestError_RG_EstimatedTravelTimeOfNextAnnouncement[] __asm__("s_093f6540");
extern const char s_requestBusy_RG_EstimatedTravelTimeOfNextAnnouncement[] __asm__("s_093f65a4");
extern const char s_couldNotRead_RG_EstimatedTravelTimeOfNextAnnouncement[] __asm__("s_093f6604");
extern const char s_nop_WP_DistanceToBaseline[] __asm__("s_093f664c");
extern const char s_invalid_WP_DistanceToBaseline[] __asm__("s_093f6690");
extern const char s_dataInvalid_WP_DistanceToBaseline[] __asm__("s_093f66d8");
extern const char s_requestError_WP_DistanceToBaseline[] __asm__("s_093f6728");
extern const char s_requestBusy_WP_DistanceToBaseline[] __asm__("s_093f6778");
extern const char s_couldNotRead_WP_DistanceToBaseline[] __asm__("s_093f67c8");
extern const char s_nop_WP_DirectionToWaypoint[] __asm__("s_093f6800");
extern const char s_invalid_WP_DirectionToWaypoint[] __asm__("s_093f6848");
extern const char s_dataInvalid_WP_DirectionToWaypoint[] __asm__("s_093f6894");
extern const char s_requestError_WP_DirectionToWaypoint[] __asm__("s_093f68e4");
extern const char s_requestBusy_WP_DirectionToWaypoint[] __asm__("s_093f6934");
extern const char s_couldNotRead_WP_DirectionToWaypoint[] __asm__("s_093f6984");
extern const char s_warningUnprocessedEventEventId[] __asm__("s_093f69bc");
extern const CHBTraceInfo traceStatemachineRG __asm__("d_09a6daec");

void CGNavAppRGSM::processNavEvent(const CNavCtrlEvent &event)
{
    CHBTrace trace(&traceStatemachineRG);
    if (event.m_id == 0x8000000c) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_LI_GetPrepareRouteResult, s_invalid_LI_GetPrepareRouteResult, s_dataInvalid_LI_GetPrepareRouteResult, s_requestError_LI_GetPrepareRouteResult, s_requestBusy_LI_GetPrepareRouteResult)
    }
    if (event.m_id == 0x8000000c) {
        int state;
        int resultCode = m_ctrl->getNav()->getResultCode(state);
        if (state != 2)
            trace.warning(s_couldNotRead_ResultCode);
        if (state == 2) {
            if (resultCode == 0) {
                int routeState;
                const CNavRoute &route = m_ctrl->getNav()->getPreparedRoute(routeState);
                if (routeState != 2)
                    trace.warning(s_couldNotRead_PreparedRoute);
                if (routeState == 2) {
                    if (m_ctrl->getRecentRoutes()->isEnabled())
                        m_ctrl->getRecentRoutes()->addRoute(route, s_empty, 0);
                    switch (m_prepareState) {
                    case 0:
                        trace.warning(s_receivedUnexpectedLIGetPrepareRouteResult);
                        break;
                    case 1:
                        doStartGuidance(route, 0, 0);
                        break;
                    case 2:
                        doStartGuidance(route, 1, m_preparedRouteHandle);
                        break;
                    }
                    m_prepareState = 0;
                }
            }
        }
        return;
    }
    if (event.m_id == 0x80000018) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_BlockRouteAccepted, s_invalid_RG_BlockRouteAccepted, s_dataInvalid_RG_BlockRouteAccepted, s_requestError_RG_BlockRouteAccepted, s_requestBusy_RG_BlockRouteAccepted)
    }
    if (event.m_id == 0x80000018) {
        return;
    }
    if (event.m_id == 0x80000009) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_SO_GetVicinityDescriptionResult, s_invalid_SO_GetVicinityDescriptionResult, s_dataInvalid_SO_GetVicinityDescriptionResult, s_requestError_SO_GetVicinityDescriptionResult, s_requestBusy_SO_GetVicinityDescriptionResult)
    }
    if (event.m_id == 0x80000009) {
        int nextState = 0;
        int state;
        const CNavSignpost &signPost = m_ctrl->getNav()->getCurrentSignPost(state);
        if (state != 2)
            trace.warning(s_couldNotRead_CurrentSignPost);
        if (state == 2) {
            m_ctrl->setRG_CurrentStreetSignPost(signPost);
            switch (m_signPostState) {
            case 0:
                trace.warning(s_receivedUnexpectedSOGetVicinityDescriptionResultInStateCSSP);
                break;
            case 1:
                m_signPostState = nextState;
                break;
            case 2:
                m_signPostState = nextState;
                requestCurrentStreetSignPost();
                break;
            }
        }
        return;
    }
    if (event.m_id == 0xc0000035)
        return;
    if (event.m_id == 0xc0000000) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_RouteGuidanceState, s_invalid_RG_RouteGuidanceState, s_dataInvalid_RG_RouteGuidanceState, s_requestError_RG_RouteGuidanceState, s_requestBusy_RG_RouteGuidanceState)
        int state;
        int guidanceState = m_ctrl->getNav()->getRG_RouteGuidanceState(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_RouteGuidanceState);
        if (state == 2) {
            int isActive = guidanceState != 3 && guidanceState != 0 && guidanceState != 4;
            if (isActive != m_ctrl->m_stub.m_rgIsActive.get()) {
                CHBString text;
                if (isActive) {
                    text.format(s_guidanceIsActive);
                    logText(text);
                } else {
                    text.format(s_guidanceIsNotActive);
                    logText(text);
                }
            }
            if (isActive) {
                if (m_ctrl->isRouteCalculationAvailable()) {
                    m_ctrl->getNav()->requestNotification(0xc0000035, this);
                    m_ignoreRouteUpdate = 0;
                } else {
                    m_ctrl->getNav()->requestNotification(0xc0000021, this);
                }
                if (isActive != m_ctrl->m_stub.m_rgIsActive.get())
                    m_ctrl->getNav()->requestNotification(0xc0000037, this);
            } else {
                m_ctrl->getNav()->cancelNotification(0xc0000037, this);
            }
            m_ctrl->setRG_IsActive(isActive);
            if (m_isBootstrapped)
                m_isGuidanceActive.set(isActive);
            int isStopped = guidanceState == 3;
            m_ctrl->setRG_IsStopped(isStopped);
            return;
        }
    }
    if (event.m_id == 0xc0000021) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RT_CurrentDestinationAttributeIndexL1, s_invalid_RT_CurrentDestinationAttributeIndexL1, s_dataInvalid_RT_CurrentDestinationAttributeIndexL1, s_requestError_RT_CurrentDestinationAttributeIndexL1, s_requestBusy_RT_CurrentDestinationAttributeIndexL1)
        int state;
        int index = m_ctrl->getNav()->getRT_CurrentDestinationAttributeIndexL1(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RT_CurrentDestinationAttributeIndexL1);
        if (state == 2) {
            processDestinationIndex(index);
            return;
        }
    }
    if (event.m_id == 0xc0000034) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RT2_Route, s_invalid_RT2_Route, s_dataInvalid_RT2_Route, s_requestError_RT2_Route, s_requestBusy_RT2_Route)
        int state;
        const CGNavAppRouteEventList &route = m_ctrl->getNav()->getRT2_Route(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RT2_Route);
        if (state == 2) {
            if (m_ignoreRouteUpdate) {
                trace.info(s_ignoreUpdateOnRT2RouteMIgnoreRT2Route, m_ignoreRouteUpdate);
                return;
            }
            if (route.count() != 0 && route.at(0).m_routeHandle == m_routeHandle.get()) {
                int index;
                for (index = 0; index < route.count(); index++) {
                    if (route.at(index).m_type == 1 || route.at(index).m_type == 3)
                        break;
                }
                processDestinationIndex(index);
                if (m_ctrl->m_stub.m_rgIsActive.get() && route.count() != 0) {
                    int waysState;
                    const CGNavAppRouteEventList &ways = m_ctrl->getNav()->getRT2_Ways(waysState);
                    if (waysState != 2)
                        trace.warning(s_couldNotRead_RT2_Ways);
                    if (waysState == 2) {
                        if (ways.count() != 0) {
                            if (trace.isEnabled(64))
                                trace.debug(s_removingAllWaysAsRT2RouteIs);
                            if (route.count() > 0) {
                                const CGNavAppRouteEvent &event = route.at(0);
                                m_ctrl->getNav()->requestRG_StopRouteCalculation(event.m_routeHandle);
                            } else {
                                m_ctrl->getNav()->requestRG_StopRouteCalculation(0);
                            }
                        }
                    }
                }
                return;
            }
            if (route.count() != 0)
                trace.warning(s_mismatchBetweenSGNavRGRouteHandleAndRT2, route.at(0).m_routeHandle, m_routeHandle.get());
        }
    }
    if (event.m_id == 0xc000000b) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_SO_PosPositionDescription, s_invalid_SO_PosPositionDescription, s_dataInvalid_SO_PosPositionDescription, s_requestError_SO_PosPositionDescription, s_requestBusy_SO_PosPositionDescription)
        int state;
        const CNavLocation &position = m_ctrl->getNav()->getSO_PosPositionDescription(state);
        if (state != 2)
            trace.warning(s_couldNotRead_SO_PosPositionDescription);
        if (state == 2) {
            CHBString street;
            CHBString town;
            CHBString country;
            CHBString previousStreet;
            CHBString previousTown;
            CHBString previousCountry;
            if (!(position == m_position)) {
                position.getCountry(country);
                position.getTown(town);
                position.getStreet(street);
                m_position.getCountry(previousCountry);
                m_position.getTown(previousTown);
                m_position.getStreet(previousStreet);
                if (street != previousStreet || town != previousTown || country != previousCountry)
                    requestCurrentStreetSignPost();
            }
            m_position = position;
            return;
        }
    }
    if (event.m_id == 0xc0000037) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_RouteHandle, s_invalid_RG_RouteHandle, s_dataInvalid_RG_RouteHandle, s_requestError_RG_RouteHandle, s_requestBusy_RG_RouteHandle)
        int state;
        int routeHandle = m_ctrl->getNav()->getRG_RouteHandle(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_RouteHandle);
        if (state == 2) {
            if (routeHandle > 0 && routeHandle != m_routeHandle.get()) {
                if (trace.isEnabled(64))
                    trace.debug(s_receivedRouteHandleForCurrentRoute, routeHandle);
                m_routeHandle.set(routeHandle);
                m_ctrl->getNav()->cancelNotification(0xc0000037, this);
            }
            return;
        }
    }
    if (event.m_id == 0xc0000020) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_AirDistanceToNextDestination, s_invalid_RG_AirDistanceToNextDestination, s_dataInvalid_RG_AirDistanceToNextDestination, s_requestError_RG_AirDistanceToNextDestination, s_requestBusy_RG_AirDistanceToNextDestination)
        int state;
        int value = m_ctrl->getNav()->getRG_AirDistanceToNextDestination(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_AirDistanceToNextDestination);
        if (state == 2) {
            m_ctrl->setRG_AirDistanceToNextDestination(value);
            return;
        }
    }
    if (event.m_id == 0xc0000001) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_CurrentStreet, s_invalid_RG_CurrentStreet, s_dataInvalid_RG_CurrentStreet, s_requestError_RG_CurrentStreet, s_requestBusy_RG_CurrentStreet)
        int state;
        const CHBString &value = m_ctrl->getNav()->getRG_CurrentStreet(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_CurrentStreet);
        if (state == 2) {
            m_ctrl->setRG_CurrentStreet(value);
            return;
        }
    }
    if (event.m_id == 0xc000000d) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_DirectionToNextDestination, s_invalid_RG_DirectionToNextDestination, s_dataInvalid_RG_DirectionToNextDestination, s_requestError_RG_DirectionToNextDestination, s_requestBusy_RG_DirectionToNextDestination)
        int state;
        unsigned char value = m_ctrl->getNav()->getRG_DirectionToNextDestination(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_DirectionToNextDestination);
        if (state == 2) {
            m_ctrl->setRG_DirectionToNextDestination(value);
            return;
        }
    }
    if (event.m_id == 0xc0000003) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_DistanceToNextManeuver, s_invalid_RG_DistanceToNextManeuver, s_dataInvalid_RG_DistanceToNextManeuver, s_requestError_RG_DistanceToNextManeuver, s_requestBusy_RG_DistanceToNextManeuver)
        int state;
        const CNavManeuverDistance &value = m_ctrl->getNav()->getRG_DistanceToNextManeuver(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_DistanceToNextManeuver);
        if (state == 2) {
            m_ctrl->setRG_NextManeuver_Distance(value);
            return;
        }
    }
    if (event.m_id == 0xc0000005) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_DistanceToNextDestination, s_invalid_RG_DistanceToNextDestination, s_dataInvalid_RG_DistanceToNextDestination, s_requestError_RG_DistanceToNextDestination, s_requestBusy_RG_DistanceToNextDestination)
        int state;
        int value = m_ctrl->getNav()->getRG_DistanceToNextDestination(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_DistanceToNextDestination);
        if (state == 2) {
            m_ctrl->setRG_DistanceToNextDestination(value);
            return;
        }
    }
    if (event.m_id == 0xc0000014) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_LaneRecommendation, s_invalid_RG_LaneRecommendation, s_dataInvalid_RG_LaneRecommendation, s_requestError_RG_LaneRecommendation, s_requestBusy_RG_LaneRecommendation)
        int state;
        const CGNavAppLaneList &value = m_ctrl->getNav()->getRG_LaneRecommendation(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_LaneRecommendation);
        if (state == 2) {
            m_ctrl->setRG_LaneRecommendation(value);
            return;
        }
    }
    if (event.m_id == 0xc0000004) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_NextManeuverDescriptor, s_invalid_RG_NextManeuverDescriptor, s_dataInvalid_RG_NextManeuverDescriptor, s_requestError_RG_NextManeuverDescriptor, s_requestBusy_RG_NextManeuverDescriptor)
        int state;
        const CNavManeuverDescriptor &value = m_ctrl->getNav()->getRG_NextManeuverDescriptor(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_NextManeuverDescriptor);
        if (state == 2) {
            m_ctrl->setRG_NextManeuver_Descriptor(value);
            return;
        }
    }
    if (event.m_id == 0xc0000039) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_NextManeuverDescriptorEx, s_invalid_RG_NextManeuverDescriptorEx, s_dataInvalid_RG_NextManeuverDescriptorEx, s_requestError_RG_NextManeuverDescriptorEx, s_requestBusy_RG_NextManeuverDescriptorEx)
        int state;
        const CNavManeuverDescriptorEx &value = m_ctrl->getNav()->getRG_NextManeuverDescriptorEx(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_NextManeuverDescriptorEx);
        if (state == 2) {
            m_ctrl->setRG_NextManeuver_DescriptorEx(value);
            return;
        }
    }
    if (event.m_id == 0xc0000002) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_TurnToStreet, s_invalid_RG_TurnToStreet, s_dataInvalid_RG_TurnToStreet, s_requestError_RG_TurnToStreet, s_requestBusy_RG_TurnToStreet)
        int state;
        const CHBString &value = m_ctrl->getNav()->getRG_TurnToStreet(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_TurnToStreet);
        if (state == 2) {
            m_ctrl->setRG_TurnToStreet(value);
            return;
        }
    }
    if (event.m_id == 0xc0000010) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_UnfulfilledRouteOptions, s_invalid_RG_UnfulfilledRouteOptions, s_dataInvalid_RG_UnfulfilledRouteOptions, s_requestError_RG_UnfulfilledRouteOptions, s_requestBusy_RG_UnfulfilledRouteOptions)
        int state;
        const CNavRouteOption &value = m_ctrl->getNav()->getRG_UnfulfilledRouteOptions(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_UnfulfilledRouteOptions);
        if (state == 2) {
            m_ctrl->setRG_UnfulfilledRouteOptions(value);
            return;
        }
    }
    if (event.m_id == 0xc000000c) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_TimeToNextDestination, s_invalid_RG_TimeToNextDestination, s_dataInvalid_RG_TimeToNextDestination, s_requestError_RG_TimeToNextDestination, s_requestBusy_RG_TimeToNextDestination)
        int state;
        int value = m_ctrl->getNav()->getRG_TimeToNextDestination(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_TimeToNextDestination);
        if (state == 2) {
            m_ctrl->setRG_TimeToNextDestination(value);
            return;
        }
    }
    if (event.m_id == 0xc0000043) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_TimeToNextDestinationEx, s_invalid_RG_TimeToNextDestinationEx, s_dataInvalid_RG_TimeToNextDestinationEx, s_requestError_RG_TimeToNextDestinationEx, s_requestBusy_RG_TimeToNextDestinationEx)
        int state;
        int value = m_ctrl->getNav()->getRG_TimeToNextDestinationEx(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_TimeToNextDestinationEx);
        if (state == 2) {
            m_ctrl->setRG_TimeToNextDestinationEx(value);
            return;
        }
    }
    if (event.m_id == 0xc0000026) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_SignpostDescription, s_invalid_RG_SignpostDescription, s_dataInvalid_RG_SignpostDescription, s_requestError_RG_SignpostDescription, s_requestBusy_RG_SignpostDescription)
        int state;
        const CNavSignpost &value = m_ctrl->getNav()->getRG_SignpostDescription(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_SignpostDescription);
        if (state == 2) {
            m_ctrl->setRG_SignpostDescription(value);
            return;
        }
    }
    if (event.m_id == 0xc000003f) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_RG_EstimatedTravelTimeOfNextAnnouncement, s_invalid_RG_EstimatedTravelTimeOfNextAnnouncement, s_dataInvalid_RG_EstimatedTravelTimeOfNextAnnouncement, s_requestError_RG_EstimatedTravelTimeOfNextAnnouncement, s_requestBusy_RG_EstimatedTravelTimeOfNextAnnouncement)
        int state;
        const CNavAnnouncementTime &value = m_ctrl->getNav()->getRG_EstimatedTravelTimeOfNextAnnouncement(state);
        if (state != 2)
            trace.warning(s_couldNotRead_RG_EstimatedTravelTimeOfNextAnnouncement);
        if (state == 2) {
            m_ctrl->setRG_EstimatedTravelTimeOfNextAnnouncement(value);
            return;
        }
    }
    if (event.m_id == 0xc0000032) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_WP_DistanceToBaseline, s_invalid_WP_DistanceToBaseline, s_dataInvalid_WP_DistanceToBaseline, s_requestError_WP_DistanceToBaseline, s_requestBusy_WP_DistanceToBaseline)
        int state;
        const int &value = m_ctrl->getNav()->getWP_DistanceToBaseline(state);
        if (state != 2)
            trace.warning(s_couldNotRead_WP_DistanceToBaseline);
        if (state == 2) {
            m_ctrl->setRG_WP_DistanceToBaseline(value);
            return;
        }
    }
    if (event.m_id == 0xc0000033) {
        WARN_FAILED_NAV_RESULT(event, trace, s_nop_WP_DirectionToWaypoint, s_invalid_WP_DirectionToWaypoint, s_dataInvalid_WP_DirectionToWaypoint, s_requestError_WP_DirectionToWaypoint, s_requestBusy_WP_DirectionToWaypoint)
        int state;
        const unsigned char &value = m_ctrl->getNav()->getWP_DirectionToWaypoint(state);
        if (state != 2)
            trace.warning(s_couldNotRead_WP_DirectionToWaypoint);
        if (state == 2) {
            m_ctrl->setRG_WP_Directon(value);
            return;
        }
    }
    trace.warning(s_warningUnprocessedEventEventId, event.m_id);
}
