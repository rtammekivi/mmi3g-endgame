/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZTV13CGNavAppPOISM=0x093f7c9c _ZN20CGNavAppPoiValueListD1Ev=0x0813fdd4 _ZN13CGNavAppPOISMD1Ev=0x0813ff40 _ZN13CGNavAppPOISMD0Ev=0x0813fe60 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppCtrl.h"

extern const char s_receivedLIRestoreState[] __asm__("s_093ee254");
extern const char s_warningIgnoredLIRestoreState[] __asm__("s_093ee270");
extern const char s_sendingErrorLIRestoreState[] __asm__("s_093ee294");
extern const char s_receivedLISetCurrentLDLdUpdateValidDestinationUpdateAvailableSelectionCritera[] __asm__("s_093ee2b4");
extern const char s_warningIgnoredLISetCurrentLDLdUpdateValidDestinationUpdateAvailableSelectionCritera[] __asm__("s_093ee314");
extern const char s_sendingErrorLISetCurrentLD[] __asm__("s_093ee37c");
extern const char s_receivedLIStartSpellerSelectionCriterionInitialInputRemoveZipCodeRemoveTown[] __asm__("s_093ee39c");
extern const char s_warningIgnoredLIStartSpellerSelectionCriterionInitialInputRemoveZipCode[] __asm__("s_093ee438");
extern const char s_sendingErrorLIStartSpeller[] __asm__("s_093ee4d8");
extern const char s_receivedLISPAddCharacterC[] __asm__("s_093ee4f8");
extern const char s_warningIgnoredLISPAddCharacterC[] __asm__("s_093ee51c");
extern const char s_sendingErrorLISPAddCharacter[] __asm__("s_093ee548");
extern const char s_receivedLISPSetInputSAutoSelectInput[] __asm__("s_093ee790");
extern const char s_warningIgnoredLISPSetInputSSelectInput[] __asm__("s_093ee7c4");
extern const char s_sendingErrorLISPSetInput[] __asm__("s_093ee7fc");
extern const char s_receivedLISPRequestValueListAnchorNextPageJumpToTopOfList[] __asm__("s_093ee81c");
extern const char s_warningIgnoredLISPRequestValueListAnchorNextPage[] __asm__("s_093ee868");
extern const char s_sendingErrorLISPRequestValueList[] __asm__("s_093ee8bc");
extern const char s_receivedLIStartMultiCriteriaSpellerC1C2SRemoveZipCode[] __asm__("s_093ee8e4");
extern const char s_sendingErrorLIStartMultiCriteriaSpeller[] __asm__("s_093ee974");
extern const CHBTraceInfo traceInterfaceSGNavAppLIIN __asm__("d_09a6cebc");

void CGNavAppCtrl::requestLI_RestoreState(const CNavLocation &state)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLIRestoreState);
    if (m_onOff->isReady()) {
        m_locationInput->restoreState(state);
    } else {
        trace.warning(s_warningIgnoredLIRestoreState);
        trace.warning(s_sendingErrorLIRestoreState);
        m_stub.sendError(21);
    }
}

void CGNavAppCtrl::requestLI_SetCurrentLD(const CNavLocation &location, const int &updateValidDestination, const int &updateSelectionCriteria)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLISetCurrentLDLdUpdateValidDestinationUpdateAvailableSelectionCritera, location.toString().c_str(), updateValidDestination, updateSelectionCriteria);
    if (m_onOff->isReady()) {
        m_locationInput->setCurrentLD(location, updateValidDestination, updateSelectionCriteria);
    } else {
        trace.warning(s_warningIgnoredLISetCurrentLDLdUpdateValidDestinationUpdateAvailableSelectionCritera, location.toString().c_str(), updateValidDestination, updateSelectionCriteria);
        trace.warning(s_sendingErrorLISetCurrentLD);
        m_stub.sendError(7);
    }
}

void CGNavAppCtrl::requestLI_StartSpeller(const int &criterion, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLIStartSpellerSelectionCriterionInitialInputRemoveZipCodeRemoveTown, locationElementTypeText(criterion), criterion, initialInput.c_str(), removeZip, removeTown, removeStreet, isAmbiguousListEnabled);
    if (m_onOff->isReady()) {
        m_locationInput->startSpeller(criterion, initialInput, removeZip, removeTown, removeStreet, isAmbiguousListEnabled);
    } else {
        trace.warning(s_warningIgnoredLIStartSpellerSelectionCriterionInitialInputRemoveZipCode, criterion, initialInput.c_str(), removeZip, removeTown, removeStreet, isAmbiguousListEnabled);
        trace.warning(s_sendingErrorLIStartSpeller);
        m_stub.sendError(8);
    }
}

void CGNavAppCtrl::requestLI_SP_AddCharacter(const CHBString &character)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLISPAddCharacterC, character.c_str());
    if (m_onOff->isReady()) {
        m_locationInput->addCharacter(character);
    } else {
        trace.warning(s_warningIgnoredLISPAddCharacterC, character.c_str());
        trace.warning(s_sendingErrorLISPAddCharacter);
        m_stub.sendError(9);
    }
}

void CGNavAppCtrl::requestLI_SP_SetInput(const CHBString &input, const int &autoSelectInput)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLISPSetInputSAutoSelectInput, input.c_str(), autoSelectInput);
    if (m_onOff->isReady()) {
        m_locationInput->setInput(input, autoSelectInput);
    } else {
        trace.warning(s_warningIgnoredLISPSetInputSSelectInput, input.c_str(), autoSelectInput);
        trace.warning(s_sendingErrorLISPSetInput);
        m_stub.sendError(14);
    }
}

void CGNavAppCtrl::requestLI_SP_RequestValueList(const CHBString &anchor, const int &nextPage, const int &jumpToTopOfList)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLISPRequestValueListAnchorNextPageJumpToTopOfList, anchor.c_str(), nextPage, jumpToTopOfList);
    if (m_onOff->isReady()) {
        m_locationInput->requestValueList(anchor, nextPage, jumpToTopOfList);
    } else {
        trace.warning(s_warningIgnoredLISPRequestValueListAnchorNextPage, anchor.c_str(), nextPage, jumpToTopOfList);
        trace.warning(s_sendingErrorLISPRequestValueList);
        m_stub.sendError(17);
    }
}

void CGNavAppCtrl::requestLI_StartMultiCriteriaSpeller(const int &criterion1, const int &criterion2, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled)
{
    CHBTrace trace(&traceInterfaceSGNavAppLIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLIStartMultiCriteriaSpellerC1C2SRemoveZipCode, locationElementTypeText(criterion1), criterion1, locationElementTypeText(criterion2), criterion2, initialInput.c_str(), removeZip, removeTown, removeStreet, isAmbiguousListEnabled);
    if (m_onOff->isReady()) {
        m_locationInput->startMultiCriteriaSpeller(criterion1, criterion2, initialInput, removeZip, removeTown, removeStreet, isAmbiguousListEnabled, 0);
    } else {
        trace.warning(s_sendingErrorLIStartMultiCriteriaSpeller);
        m_stub.sendError(22);
    }
}
