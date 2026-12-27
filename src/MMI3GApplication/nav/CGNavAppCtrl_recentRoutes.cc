/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZTV13CGNavAppPOISM=0x093f7c9c _ZN20CGNavAppPoiValueListD1Ev=0x0813fdd4 _ZN13CGNavAppPOISMD1Ev=0x0813ff40 _ZN13CGNavAppPOISMD0Ev=0x0813fe60 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppCtrl.h"

extern const char s_receivedRGWPStart[] __asm__("s_093f0c60");
extern const char s_routeR[] __asm__("s_093f0c38");
extern const char s_format[] __asm__("s_093f0c44");
extern const char s_warningIgnoredRequestRGWPStart[] __asm__("s_093f0c78");
extern const char s_sendingErrorRGWPStart[] __asm__("s_093f0c9c");
extern const char s_receivedRGStart[] __asm__("s_093f0cb8");
extern const char s_warningIgnoredRequestRGStart[] __asm__("s_093f0ccc");
extern const char s_sendingErrorRGStart[] __asm__("s_093f0cf0");
extern const char s_receivedDMRecentRoutesReplaceIdTitle[] __asm__("s_093f0d24");
extern const char s_warningIgnoredDMRecentRoutesReplaceTitle[] __asm__("s_093f0d58");
extern const char s_sendingErrorDMRecentRoutesReplace[] __asm__("s_093f0d90");
extern const char s_receivedDMRecentRoutesAddRTitle[] __asm__("s_093f0e00");
extern const char s_warningIgnoredDMRecentRoutesAddRTitle[] __asm__("s_093f0e30");
extern const char s_sendingErrorDMRecentRoutesAdd[] __asm__("s_093f0e68");
extern const char s_sendDMRecentRoutesGetResultResultCodeRoute[] __asm__("s_093f0db8");
extern const char s_routeRoute[] __asm__("s_093f0df0");
extern const char s_setRICRoutesToSize[] __asm__("s_093f1134");
extern const char s_routeRH[] __asm__("s_093f1150");
extern const char s_destinationNameRouteOptions[] __asm__("s_093f1164");
extern const char s_primaryLD[] __asm__("s_093f1198");
extern const char s_detailLD[] __asm__("s_093f11b0");
extern const char s_guidableLD[] __asm__("s_093f11c4");
extern const char s_state[] __asm__("s_093f11dc");
extern const char s_routeInfo[] __asm__("s_093f11f0");
extern const char s_sendDMRecentRoutesGetAllResult[] __asm__("s_093f0e8c");
extern const char s_receivedDMRecentRoutesReplaceAll[] __asm__("s_093f0ee0");
extern const char s_routeId[] __asm__("s_093f0ed4");
extern const char s_warningIgnoredDMRecentRoutesReplaceAll[] __asm__("s_093f0f18");
extern const char s_sendingErrorDMRecentRoutesReplaceAll[] __asm__("s_093f0f44");
extern const CHBTraceInfo traceInterfaceSGNavAppRGIN __asm__("d_09a6ce44");
extern const CHBTraceInfo traceInterfaceSGNavAppDMIN __asm__("d_09a6ceec");
extern const CHBTraceInfo traceInterfaceSGNavAppDMOUT __asm__("d_09a6cee0");
extern const CHBTraceInfo traceInterfaceSGNavAppRICOUT __asm__("d_09a6ce50");

void CGNavAppCtrl::requestRG_WP_Start(const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRGWPStart);
    trace.info(s_routeR);
    {
        CNavStringList lines;
        route.getDescription(lines);
        for (int i = 0; i < lines.count(); i++)
            trace.info(s_format, lines.at(i).c_str());
    }
    if (m_onOff->isReady()) {
        m_routeGuidance->startWaypointGuidance(route, 1);
    } else {
        trace.warning(s_warningIgnoredRequestRGWPStart);
        trace.warning(s_sendingErrorRGWPStart);
        m_stub.sendError(78);
    }
}

void CGNavAppCtrl::requestRG_Start(const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavAppRGIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRGStart);
    trace.info(s_routeR);
    {
        CNavStringList lines;
        route.getDescription(lines);
        for (int i = 0; i < lines.count(); i++)
            trace.info(s_format, lines.at(i).c_str());
    }
    if (m_onOff->isReady()) {
        m_routeGuidance->startGuidance(route, 1);
    } else {
        trace.warning(s_warningIgnoredRequestRGStart);
        trace.warning(s_routeR);
        {
            CNavStringList lines;
            route.getDescription(lines);
            for (int i = 0; i < lines.count(); i++)
                trace.warning(s_format, lines.at(i).c_str());
        }
        trace.warning(s_sendingErrorRGStart);
        m_stub.sendError(3);
    }
}

void CGNavAppCtrl::requestDM_RecentRoutes_Replace(const int &id, const CNavRoute &route, const CHBString &title)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedDMRecentRoutesReplaceIdTitle, id, title.c_str());
    trace.info(s_routeR);
    {
        CNavStringList lines;
        route.getDescription(lines);
        for (int i = 0; i < lines.count(); i++)
            trace.info(s_format, lines.at(i).c_str());
    }
    if (m_onOff->isReady()) {
        m_recentRoutes->replaceRoute(id, route, title);
    } else {
        trace.warning(s_warningIgnoredDMRecentRoutesReplaceTitle, id, title.c_str());
        trace.warning(s_routeR);
        {
            CNavStringList lines;
            route.getDescription(lines);
            for (int i = 0; i < lines.count(); i++)
                trace.warning(s_format, lines.at(i).c_str());
        }
        trace.warning(s_sendingErrorDMRecentRoutesReplace);
        m_stub.sendError(27);
    }
}

void CGNavAppCtrl::requestDM_RecentRoutes_Add(const CNavRoute &route, const CHBString &title)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedDMRecentRoutesAddRTitle, route.toString().c_str(), title.c_str());
    trace.info(s_routeR);
    {
        CNavStringList lines;
        route.getDescription(lines);
        for (int i = 0; i < lines.count(); i++)
            trace.info(s_format, lines.at(i).c_str());
    }
    if (m_onOff->isReady()) {
        m_recentRoutes->addRoute(route, title, 1);
    } else {
        trace.warning(s_warningIgnoredDMRecentRoutesAddRTitle, route.toString().c_str(), title.c_str());
        trace.warning(s_routeR);
        {
            CNavStringList lines;
            route.getDescription(lines);
            for (int i = 0; i < lines.count(); i++)
                trace.warning(s_format, lines.at(i).c_str());
        }
        trace.warning(s_sendingErrorDMRecentRoutesAdd);
        m_stub.sendError(28);
    }
}

void CGNavAppCtrl::sendDM_RecentRoutes_GetResult(const int &resultCode, const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMOUT);
    if (trace.isEnabled(64))
        trace.debug(s_sendDMRecentRoutesGetResultResultCodeRoute, resultCode, route.toString().c_str());
    trace.info(s_routeRoute);
    {
        CNavStringList lines;
        route.getDescription(lines);
        for (int i = 0; i < lines.count(); i++)
            trace.info(s_format, lines.at(i).c_str());
    }
    m_stub.sendDM_RecentRoutes_GetResult(resultCode, route);
}

void CGNavAppCtrl::setRIC_Routes(const CGNavAppRouteList &routes)
{
    CHBTrace trace(&traceInterfaceSGNavAppRICOUT);
    if (trace.isEnabled(64))
        trace.debug(s_setRICRoutesToSize, routes.count());
    for (int i = 0; i < routes.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_routeRH, i, routes.at(i).m_routeHandle);
        for (int j = 0; j < routes.at(i).m_route.size(); j++) {
            if (trace.isEnabled(64))
                trace.debug(s_destinationNameRouteOptions, j, routes.at(i).m_route.at(j).getName().c_str(), routes.at(i).m_route.at(j).m_option.toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(s_primaryLD, routes.at(i).m_route.at(j).m_details.getDescription().toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(s_detailLD, routes.at(i).m_route.at(j).m_details.getLocation().toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(s_guidableLD, routes.at(i).m_route.at(j).m_details.getDetails().toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(s_state, getCalculationStateName(routes.at(i).m_states.at(j)));
            if (trace.isEnabled(64))
                trace.debug(s_routeInfo, routes.at(i).m_infos.at(j).toString().c_str());
        }
    }
    m_stub.setRIC_Routes(routes);
}

void CGNavAppCtrl::sendDM_RecentRoutes_GetAllResult(const int &resultCode, const CNavNumberedRoutes &routes)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMOUT);
    if (trace.isEnabled(64))
        trace.debug(s_sendDMRecentRoutesGetAllResult, resultCode, routes.count());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < routes.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_routeId, i, routes.at(i).id());
            bool isShort = true;
            if (trace.isEnabled(8)) {
                isShort = false;
                CNavStringList lines;
                routes.at(i).route().getDescription(lines);
                for (int j = 0; j < lines.count(); j++)
                    trace.info(s_format, lines.at(j).c_str());
            }
            if (isShort && trace.isEnabled(64))
                trace.debug(s_format, routes.at(i).route().toString().c_str());
        }
    }
    m_stub.sendDM_RecentRoutes_GetAllResult(resultCode, routes);
}

void CGNavAppCtrl::requestDM_RecentRoutes_ReplaceAll(const CNavNumberedRoutes &routes)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedDMRecentRoutesReplaceAll, routes.count());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < routes.count(); i++) {
            if (trace.isEnabled(64))
                trace.debug(s_routeId, i, routes.at(i).id());
            bool isShort = true;
            if (trace.isEnabled(8)) {
                isShort = false;
                CNavStringList lines;
                routes.at(i).route().getDescription(lines);
                for (int j = 0; j < lines.count(); j++)
                    trace.info(s_format, lines.at(j).c_str());
            }
            if (isShort && trace.isEnabled(64))
                trace.debug(s_format, routes.at(i).route().toString().c_str());
        }
    }
    if (m_onOff->isReady()) {
        m_recentRoutes->replaceAll(routes);
    } else {
        trace.warning(s_warningIgnoredDMRecentRoutesReplaceAll);
        trace.warning(s_sendingErrorDMRecentRoutesReplaceAll);
        m_stub.sendError(82);
    }
}
