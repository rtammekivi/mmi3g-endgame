/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZTV13CGNavAppPOISM=0x093f7c9c _ZN20CGNavAppPoiValueListD1Ev=0x0813fdd4 _ZN13CGNavAppPOISMD1Ev=0x0813ff40 _ZN13CGNavAppPOISMD0Ev=0x0813fe60 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppCtrl.h"

extern const char s_receivedDMLastDestinationsAddLTitle[] __asm__("s_093ed848");
extern const char s_warningIgnoredDMLastDestinationsAddLTitle[] __asm__("s_093ed87c");
extern const char s_sendingErrorDMLastDestinationsAdd[] __asm__("s_093ed8b8");
extern const char s_receivedDMLastDestinationsReplaceIdLTitle[] __asm__("s_093edb24");
extern const char s_warningIgnoredDMLastDestinationsReplaceIdL[] __asm__("s_093edb60");
extern const char s_sendingErrorDMLastDestinationsReplace[] __asm__("s_093edba4");
extern const char s_sendDMLastDestinationsGetResultResultCodeL[] __asm__("s_093edaec");
extern const char s_sendDMResultRequestIdResultCodeId[] __asm__("s_093eddac");
extern const char s_receivedETCSendACLineCommandWithCommand[] __asm__("s_093edf10");
extern const char s_sendETCCreateMemoryPointResultResultCodeLocation[] __asm__("s_093edf44");
extern const char s_receivedETCSetLanguageLanguageSpeakerSpeakerId[] __asm__("s_093edfb4");
extern const char s_receivedETCSetStartPositionLocation[] __asm__("s_093ee028");
extern const char s_receivedETCSetListOptionsListTypeEnableMinSegmentsMaxSegments[] __asm__("s_093ee054");
extern const char s_receivedDBGSetStartPositionIndex[] __asm__("s_093f0814");
extern const char s_startPosition[] __asm__("s_093f083c");
extern const CHBTraceInfo traceInterfaceSGNavAppDMIN __asm__("d_09a6ceec");
extern const CHBTraceInfo traceInterfaceSGNavAppDMOUT __asm__("d_09a6cee0");
extern const CHBTraceInfo traceInterfaceSGNavAppETCIN __asm__("d_09a6ced4");
extern const CHBTraceInfo traceInterfaceSGNavAppETCOUT __asm__("d_09a6cec8");
extern const CHBTraceInfo traceInterfaceSGNavAppDBGIN __asm__("d_09a6cf04");

void CGNavAppCtrl::requestDM_LastDestinations_Add(const CNavLocationDetails &location, const CHBString &title)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedDMLastDestinationsAddLTitle, location.toString().c_str(), title.c_str());
    if (m_onOff->isReady()) {
        m_lastDestinations->addLastDestination(location, title, 1);
    } else {
        trace.warning(s_warningIgnoredDMLastDestinationsAddLTitle, location.toString().c_str(), title.c_str());
        trace.warning(s_sendingErrorDMLastDestinationsAdd);
        m_stub.sendError(29);
    }
}

void CGNavAppCtrl::requestDM_LastDestinations_Replace(const int &id, const CNavLocationDetails &location, const CHBString &title)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedDMLastDestinationsReplaceIdLTitle, id, location.toString().c_str(), title.c_str());
    if (m_onOff->isReady()) {
        m_lastDestinations->replaceLastDestination(id, location, title);
    } else {
        trace.warning(s_warningIgnoredDMLastDestinationsReplaceIdL, id, location.toString().c_str(), title.c_str());
        trace.warning(s_sendingErrorDMLastDestinationsReplace);
        m_stub.sendError(33);
    }
}

void CGNavAppCtrl::sendDM_LastDestinations_GetResult(const int &resultCode, const CNavLocationDetails &location)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMOUT);
    if (trace.isEnabled(64))
        trace.debug(s_sendDMLastDestinationsGetResultResultCodeL, resultCode, location.toString().c_str());
    m_stub.sendDM_LastDestinations_GetResult(resultCode, location);
}

void CGNavAppCtrl::sendDM_Result(const int &requestId, const int &resultCode, const int &id)
{
    CHBTrace trace(&traceInterfaceSGNavAppDMOUT);
    if (trace.isEnabled(64))
        trace.debug(s_sendDMResultRequestIdResultCodeId, requestId, resultCode, id);
    m_stub.sendDM_Result(requestId, resultCode, id);
}

void CGNavAppCtrl::requestETC_SendACLineCommand(const CHBString &command)
{
    CHBTrace trace(&traceInterfaceSGNavAppETCIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedETCSendACLineCommandWithCommand, command.c_str());
    m_nav->requestETC_SendACLineCommand(&m_listener, command);
}

void CGNavAppCtrl::sendETC_CreateMemoryPointResult(const int &resultCode, const CNavLocationDetails &location)
{
    CHBTrace trace(&traceInterfaceSGNavAppETCOUT);
    if (trace.isEnabled(64))
        trace.debug(s_sendETCCreateMemoryPointResultResultCodeLocation, resultCode, location.toString().c_str());
    m_stub.sendETC_CreateMemoryPointResult(resultCode, location);
}

void CGNavAppCtrl::requestETC_SetLanguage(const int &language, const int &speaker, const unsigned char &speakerId)
{
    CHBTrace trace(&traceInterfaceSGNavAppETCIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedETCSetLanguageLanguageSpeakerSpeakerId, getLanguageName(language), language, speaker, speakerId);
    m_etc->setLanguage(language, speaker, speakerId);
}

void CGNavAppCtrl::requestETC_SetStartPosition(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavAppETCIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedETCSetStartPositionLocation, location.toString().c_str());
    m_etc->setStartPosition(location);
}

void CGNavAppCtrl::requestETC_SetListOptions(const int &listType, const int &enable, const int &minSegments, const int &maxSegments, const int &minDistance, const int &maxDistance, const int &shrinkList)
{
    CHBTrace trace(&traceInterfaceSGNavAppETCIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedETCSetListOptionsListTypeEnableMinSegmentsMaxSegments, listType, enable, minSegments, maxSegments, minDistance, maxDistance, shrinkList);
    m_listOptions.m_listType = listType;
    m_listOptions.m_enable = enable;
    m_listOptions.m_minSegments = minSegments;
    m_listOptions.m_maxSegments = maxSegments;
    m_listOptions.m_minDistance = minDistance;
    m_listOptions.m_maxDistance = maxDistance;
    m_listOptions.m_shrinkList = shrinkList;
    updateOptions(4);
}

void CGNavAppCtrl::requestDBG_SetStartPosition(const int &index)
{
    CHBTrace trace(&traceInterfaceSGNavAppDBGIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedDBGSetStartPositionIndex, index);
    CNavLocation location;
    location = m_lastDestinations->getStartPosition(index);
    if (!location.isEmpty()) {
        m_nav->requestLI_SetStartPosition(location);
        if (trace.isEnabled(64))
            trace.debug(s_startPosition, location.toString().c_str());
    }
}
