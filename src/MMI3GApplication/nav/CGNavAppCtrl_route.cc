/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZTV13CGNavAppPOISM=0x093f7c9c _ZN20CGNavAppPoiValueListD1Ev=0x0813fdd4 _ZN13CGNavAppPOISMD1Ev=0x0813ff40 _ZN13CGNavAppPOISMD0Ev=0x0813fe60 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppCtrl.h"

extern const char s_receivedRGRestart[] __asm__("s_093efafc");
extern const char s_warningIgnoredRequestRGRestart[] __asm__("s_093efb10");
extern const char s_sendingErrorRGRestart[] __asm__("s_093efb34");
extern const char s_receivedRISetLocationLSetDefaultRouteOptions[] __asm__("s_093f0000");
extern const char s_warningIgnoredRequestRISetLocationLSetDefaultRouteOptions[] __asm__("s_093f003c");
extern const char s_sendingErrorRISetLocation[] __asm__("s_093f0084");
extern const char s_receivedRICAddRouteR[] __asm__("s_093f0318");
extern const char s_warningIgnoredRequestRICAddRoute[] __asm__("s_093f0334");
extern const char s_sendingErrorRICAddRoute[] __asm__("s_093f035c");
extern const char s_receivedRICAlterRouteOptionsRo[] __asm__("s_093f0378");
extern const char s_warningIgnoredRequestRICAlterRouteOptions[] __asm__("s_093f03a0");
extern const char s_sendingErrorRICAlterRouteOptions[] __asm__("s_093f03d0");
extern const char s_receivedRICCalculateRouteR[] __asm__("s_093f0450");
extern const char s_warningIgnoredRequestRICCalculateRoute[] __asm__("s_093f0474");
extern const char s_sendingErrorRICCalculateRoute[] __asm__("s_093f04a0");
extern const char s_receivedRICRemoveRouteIndex[] __asm__("s_093f0574");
extern const char s_responeRICResultRequestIdResultCodeRouteIndexRouteHandle[] __asm__("s_093f0598");
extern const char s_receivedSOUpdateVicinityDescriptionUpdateIntervallRequestSignPostGetOptionFlags[] __asm__("s_093f06d8");
extern const char s_warningIgnoredSOUpdateVicinityDescriptionUpdateIntervallRequestSignPost[] __asm__("s_093f0740");
extern const char s_sendingErrorADRAbort[] __asm__("s_093ed72c");
extern const char s_setSOVicinityDescriptionTo[] __asm__("s_093f0648");
extern const char s_previousLd[] __asm__("s_093f0668");
extern const char s_previousSp[] __asm__("s_093f067c");
extern const char s_currentLd[] __asm__("s_093f0690");
extern const char s_currentSp[] __asm__("s_093f06a4");
extern const char s_nextLd[] __asm__("s_093f06b8");
extern const char s_nextSp[] __asm__("s_093f06c8");
extern const CHBTraceInfo traceInterfaceSGNavAppRGIN __asm__("d_09a6ce44");
extern const CHBTraceInfo traceInterfaceSGNavAppRIIN __asm__("d_09a6ce74");
extern const CHBTraceInfo traceInterfaceSGNavAppRICIN __asm__("d_09a6ce5c");
extern const CHBTraceInfo traceInterfaceSGNavAppRICOUT __asm__("d_09a6ce50");
extern const CHBTraceInfo traceInterfaceSGNavAppSOIN __asm__("d_09a6ce08");
extern const CHBTraceInfo traceInterfaceSGNavAppSOOUT __asm__("d_09a6cdfc");

void CGNavAppCtrl::requestRG_Restart()
{
    CHBTrace trace(&traceInterfaceSGNavAppRGIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRGRestart);
    if (m_onOff->isReady()) {
        m_routeGuidance->restartGuidance(1);
    } else {
        trace.warning(s_warningIgnoredRequestRGRestart);
        trace.warning(s_sendingErrorRGRestart);
        m_stub.sendError(6);
    }
}

void CGNavAppCtrl::requestRI_SetLocation(const CNavLocationDetails &location, const int &isDefaultRouteOptionsSet)
{
    CHBTrace trace(&traceInterfaceSGNavAppRIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRISetLocationLSetDefaultRouteOptions, location.toString().c_str(), isDefaultRouteOptionsSet);
    if (m_onOff->isReady()) {
        m_routeInfo->setLocation(location, isDefaultRouteOptionsSet);
    } else {
        trace.warning(s_warningIgnoredRequestRISetLocationLSetDefaultRouteOptions, location.toString().c_str(), isDefaultRouteOptionsSet);
        trace.warning(s_sendingErrorRISetLocation);
        m_stub.sendError(52);
    }
}

void CGNavAppCtrl::requestRIC_AddRoute(const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavAppRICIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRICAddRouteR, route.toString().c_str());
    if (m_onOff->isReady()) {
        m_routeInfo->addRoute(route);
    } else {
        trace.warning(s_warningIgnoredRequestRICAddRoute);
        trace.warning(s_sendingErrorRICAddRoute);
        m_stub.sendError(74);
    }
}

void CGNavAppCtrl::requestRIC_AlterRouteOptions(const CNavRouteOption &options)
{
    CHBTrace trace(&traceInterfaceSGNavAppRICIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRICAlterRouteOptionsRo, options.toString().c_str());
    if (m_onOff->isReady()) {
        m_routeInfo->alterRouteOptions(options);
    } else {
        trace.warning(s_warningIgnoredRequestRICAlterRouteOptions);
        trace.warning(s_sendingErrorRICAlterRouteOptions);
        m_stub.sendError(75);
    }
}

void CGNavAppCtrl::requestRIC_CalculateRoute(const CNavRoute &route)
{
    CHBTrace trace(&traceInterfaceSGNavAppRICIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRICCalculateRouteR, route.toString().c_str());
    if (m_onOff->isReady()) {
        m_routeInfo->calculateRoute(route);
    } else {
        trace.warning(s_warningIgnoredRequestRICCalculateRoute);
        trace.warning(s_sendingErrorRICCalculateRoute);
        m_stub.sendError(76);
    }
}

void CGNavAppCtrl::requestRIC_RemoveRoute(const int &index)
{
    CHBTrace trace(&traceInterfaceSGNavAppRICIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedRICRemoveRouteIndex, index);
    m_routeInfo->removeRoute(index);
}

void CGNavAppCtrl::sendRIC_Result(const int &requestId, const int &resultCode, const int &routeIndex, const int &routeHandle)
{
    CHBTrace trace(&traceInterfaceSGNavAppRICOUT);
    if (trace.isEnabled(64))
        trace.debug(s_responeRICResultRequestIdResultCodeRouteIndexRouteHandle, requestId, resultCode, routeIndex, routeHandle);
    m_stub.sendRIC_Result(requestId, resultCode, routeIndex, routeHandle);
}

void CGNavAppCtrl::requestSO_UpdateVicinityDescription(const int &update, const int &interval, const int &requestSignpost, const int &optionFlags)
{
    CHBTrace trace(&traceInterfaceSGNavAppSOIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedSOUpdateVicinityDescriptionUpdateIntervallRequestSignPostGetOptionFlags, update, interval, requestSignpost, optionFlags);
    if (m_onOff->isReady()) {
        m_speechOutput->updateVicinityDescription(update, interval, requestSignpost, optionFlags);
    } else {
        trace.warning(s_warningIgnoredSOUpdateVicinityDescriptionUpdateIntervallRequestSignPost, update, interval, requestSignpost, optionFlags);
        trace.warning(s_sendingErrorADRAbort);
        m_stub.sendError(19);
    }
}

void CGNavAppCtrl::setSO_VicinityDescription(const CGNavAppVicinity &vicinity)
{
    CHBTrace trace(&traceInterfaceSGNavAppSOOUT);
    if (trace.isEnabled(64))
        trace.debug(s_setSOVicinityDescriptionTo);
    if (trace.isEnabled(64))
        trace.debug(s_previousLd, vicinity.m_previousLocation.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_previousSp, vicinity.m_previousSignpost.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_currentLd, vicinity.m_currentLocation.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_currentSp, vicinity.m_currentSignpost.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_nextLd, vicinity.m_nextLocation.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(s_nextSp, vicinity.m_nextSignpost.toString().c_str());
    m_stub.setSO_VicinityDescription(vicinity);
}
