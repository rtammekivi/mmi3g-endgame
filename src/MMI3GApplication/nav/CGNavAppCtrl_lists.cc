/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZTV13CGNavAppPOISM=0x093f7c9c _ZN20CGNavAppPoiValueListD1Ev=0x0813fdd4 _ZN13CGNavAppPOISMD1Ev=0x0813ff40 _ZN13CGNavAppPOISMD0Ev=0x0813fe60 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppCtrl.h"

extern const char s_setDMRecentRoutesList[] __asm__("s_093f0ad8");
extern const char s_format[] __asm__("s_093f0af4");
extern const char s_setDMLastDestinationsList[] __asm__("s_093f0afc");
extern const char s_setLIAvailableSelectionCriteriaToSize[] __asm__("s_093f0f70");
extern const char s_format2[] __asm__("s_093f0fa0");
extern const char s_setPOIValueListToSizeMHasNextPageMHasPrevPage[] __asm__("s_093f0fac");
extern const char s_setLISPValueListToSizeMHasNextPage[] __asm__("s_093f0fec");
extern const char s_setRGRoadnameListToSize[] __asm__("s_093f1030");
extern const char s_format3[] __asm__("s_093f1050");
extern const char s_setRGMotorwayExitListToSize[] __asm__("s_093f1058");
extern const char s_setRGMajorRoadListToSize[] __asm__("s_093f107c");
extern const char s_setRGIntersectionListToSize[] __asm__("s_093f109c");
extern const char s_setRGManeuverListToSize[] __asm__("s_093f1114");
extern const char s_setRGLaneRecommendationToEmpty[] __asm__("s_093f10c0");
extern const char s_setRGLaneRecommendationTo[] __asm__("s_093f10e4");
extern const char s_lane[] __asm__("s_093f1104");
extern const char s_sendDMLastDestinationsGetAllResultResultCodeDestinationsSize[] __asm__("s_093f0b1c");
extern const char s_idL[] __asm__("s_093f0b68");
extern const char s_receivedDMLastDestinationsReplaceAllDestinationsSize[] __asm__("s_093f0b7c");
extern const char s_warningIgnoredDMLastDestinationsReplaceAll[] __asm__("s_093f0bbc");
extern const char s_sendingErrorDMLastDestinationsReplaceAll[] __asm__("s_093f0bec");
extern const CHBTraceInfo traceInterfaceSGNavAppDMOUT __asm__("d_09a6cee0");
extern const CHBTraceInfo traceInterfaceSGNavAppLIOUT __asm__("d_09a6ceb0");
extern const CHBTraceInfo traceInterfaceSGNavAppPOIOUT __asm__("d_09a6ce80");
extern const CHBTraceInfo traceInterfaceSGNavAppRGOUT __asm__("d_09a6ce38");
extern const CHBTraceInfo traceInterfaceSGNavAppDMIN __asm__("d_09a6ceec");

void CGNavAppCtrl::setDM_RecentRoutes_List(const CGNavAppTitleList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMOUT);
    trace.info(s_setDMRecentRoutesList);
    for (int i = 0; i < list.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, list.at(i).toString().c_str());
    }
    m_stub.setDM_RecentRoutes_List(list);
}

void CGNavAppCtrl::setDM_LastDestinations_List(const CGNavAppTitleList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMOUT);
    trace.info(s_setDMLastDestinationsList);
    for (int i = 0; i < list.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, list.at(i).toString().c_str());
    }
    m_stub.setDM_LastDestinations_List(list);
}

void CGNavAppCtrl::setLI_AvailableSelectionCriteria(const CGNavAppCriterionList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIOUT);
    if (trace.isEnabled(64))
        trace.debug(s_setLIAvailableSelectionCriteriaToSize, list.count());
    for (int i = 0; i < list.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format2, locationElementTypeText(list.at(i)), list.at(i));
    }
    m_stub.setLI_AvailableSelectionCriteria(list);
}

void CGNavAppCtrl::setPOI_ValueList(const CGNavAppValueList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIOUT);
    if (trace.isEnabled(64))
        trace.debug(s_setPOIValueListToSizeMHasNextPageMHasPrevPage, list.size(), list.hasNextPage(), list.hasPrevPage());
    for (int i = 0; i < list.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, list.at(i).toString().c_str());
    }
    m_stub.setPOI_ValueList(list);
}

void CGNavAppCtrl::setLI_SP_ValueList(const CGNavAppValueList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIOUT);
    if (trace.isEnabled(64))
        trace.debug(s_setLISPValueListToSizeMHasNextPage, list.size(), list.hasNextPage(), list.hasPrevPage());
    for (int i = 0; i < list.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, list.at(i).toString().c_str());
    }
    m_stub.setLI_SP_ValueList(list);
}

void CGNavAppCtrl::setRG_RoadnameList(const CGNavAppRouteEventList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGOUT);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_setRGRoadnameListToSize, list.count());
        for (int i = 0; i < list.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_format3, i, list.at(i).toString().c_str());
        }
    }
    m_stub.setRG_RoadnameList(list);
}

void CGNavAppCtrl::setRG_MotorwayExitList(const CGNavAppRouteEventList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGOUT);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_setRGMotorwayExitListToSize, list.count());
        for (int i = 0; i < list.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_format3, i, list.at(i).toString().c_str());
        }
    }
    m_stub.setRG_MotorwayExitList(list);
}

void CGNavAppCtrl::setRG_MajorRoadList(const CGNavAppRouteEventList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGOUT);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_setRGMajorRoadListToSize, list.count());
        for (int i = 0; i < list.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_format3, i, list.at(i).toString().c_str());
        }
    }
    m_stub.setRG_MajorRoadList(list);
}

void CGNavAppCtrl::setRG_IntersectionList(const CGNavAppRouteEventList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGOUT);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_setRGIntersectionListToSize, list.count());
        for (int i = 0; i < list.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_format3, i, list.at(i).toString().c_str());
        }
    }
    m_stub.setRG_IntersectionList(list);
}

void CGNavAppCtrl::setRG_ManeuverList(const CGNavAppManeuverList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGOUT);
    if (trace.isEnabled(8)) {
        if (trace.isEnabled(64))
            trace.debug(s_setRGManeuverListToSize, list.count());
        for (int i = 0; i < list.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_format3, i, list.at(i).toString().c_str());
        }
    }
    m_stub.setRG_ManeuverList(list);
}

void CGNavAppCtrl::setRG_LaneRecommendation(const CGNavAppLaneList &list)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGOUT);
    if (list.count() == 0) {
        trace.info(s_setRGLaneRecommendationToEmpty);
    } else {
        trace.info(s_setRGLaneRecommendationTo);
        for (int i = 0; i < list.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_lane, i, list.at(i).toString().c_str());
        }
    }
    m_stub.setRG_LaneRecommendation(list);
}

void CGNavAppCtrl::sendDM_LastDestinations_GetAllResult(const int &resultCode, const CNavNumberedDestinations &destinations)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMOUT);
    if (trace.isEnabled(64))
        trace.debug(s_sendDMLastDestinationsGetAllResultResultCodeDestinationsSize, resultCode, destinations.count());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < destinations.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_idL, i, destinations.at(i).id(), destinations.at(i).destination().toString().c_str());
        }
    }
    m_stub.sendDM_LastDestinations_GetAllResult(resultCode, destinations);
}

void CGNavAppCtrl::requestDM_LastDestinations_ReplaceAll(const CNavNumberedDestinations &destinations)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedDMLastDestinationsReplaceAllDestinationsSize, destinations.count());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < destinations.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_idL, i, destinations.at(i).id(), destinations.at(i).destination().toString().c_str());
        }
    }
    if (m_onOff->isReady()) {
        m_lastDestinations->replaceAll(destinations);
    } else {
        trace.warning(s_warningIgnoredDMLastDestinationsReplaceAll);
        trace.warning(s_sendingErrorDMLastDestinationsReplaceAll);
        m_stub.sendError(80);
    }
}
