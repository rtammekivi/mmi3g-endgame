/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZTV13CGNavAppPOISM=0x093f7c9c _ZN20CGNavAppPoiValueListD1Ev=0x0813fdd4 _ZN13CGNavAppPOISMD1Ev=0x0813ff40 _ZN13CGNavAppPOISMD0Ev=0x0813fe60 _ZN19CNavLocationDetailsC1ERK12CNavLocationS2_S2_RK9CHBString=0x08345338 _ZN16CGNavAppVicinityD1Ev=0x08339df4 _ZN16CGNavAppVicinityC1Ev=0x08339e40 _ZTV12CGNavAppSOSM=0x093f2dfc _ZTV12CGNavAppRISM=0x093f6bac _ZTV12CGNavAppRGSM=0x093f39ac _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CGNavAppPersistentHandleD1Ev=0x0813718c _ZN24CGNavAppPersistentHandleC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137fac _ZN23CGNavAppPersistentRouteD1Ev=0x08137154 _ZN23CGNavAppPersistentRouteC1ERK9CNavRouteRK9CHBStringP19CGNavAppPersistencei=0x08137f54 _ZN23CGNavAppPersistentCountD1Ev=0x08137134 _ZN23CGNavAppPersistentCountC1ERKjRK9CHBStringP19CGNavAppPersistencei=0x08137f10 _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CGNavAppPersistentFlagD1Ev=0x08137114 _ZN22CGNavAppPersistentFlagC1ERKiRK9CHBStringP19CGNavAppPersistencei=0x08137ecc _ZN20CGNavAppStateMachineD2Ev=0x08150ba4 _ZN20CGNavAppStateMachineC2EP12CGNavAppImpl=0x08150b8c _ZN19CGNavAppSOInterfaceC2Ev=0x08135ef0 _ZN19CGNavAppRIInterfaceC2Ev=0x0813ad28 _ZN19CGNavAppRGInterfaceC2Ev=0x081370fc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN12CNavPositionC1Ev=0x0833c870 _ZN12CGNavAppSOSMC1EP12CGNavAppImpl=0x08136740 _ZN12CGNavAppRISMD1Ev=0x0813bb28 _ZN12CGNavAppRISMD0Ev=0x0813ba3c _ZN12CGNavAppRISMC1EP12CGNavAppImpl=0x0813bc00 _ZN12CGNavAppRGSMD1Ev=0x08138414 _ZN12CGNavAppRGSMD0Ev=0x08138190 _ZN12CGNavAppRGSMC1EP12CGNavAppImpl=0x08138680 _ZdlPv=0x0807e414 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN15CNavRouteOptionC1ERKS_=0x0833d0b8 _ZN14CNavRoutePointC1ERK19CNavLocationDetailsRK15CNavRouteOptioni=0x0833f648 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN17CGNavAppRouteListC1Ev=0x0813bdbc _ZN17CGNavAppRouteListC1ERKS_=0x0813d89c _ZN17CGNavAppRouteListD1Ev=0x0813b55c _ZN13CGNavAppRouteC1ERK9CNavRoute=0x083362b4 _ZN13CGNavAppRouteD1Ev=0x08335d0c _ZN18CNavNumberedRoutesC1Ev=0x08132e50 _ZN18CNavNumberedRoutesD1Ev=0x08131060 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1EPK13SNavLDElement=0x0834433c _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionC1Ei=0x0833d210 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN19CNavLocationDetailsC1ERK12CNavLocationRK9CHBString=0x08345384 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN9CNavRouteC1ERKS_=0x0833ee94 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN9CNavRouteC1ERK19CNavLocationDetailsRK15CNavRouteOption=0x0833ef10 */
#include "CGNavAppCtrl.h"

extern const char s_receivedPOIRestoreState[] __asm__("s_093eede8");
extern const char s_warningIgnoredPOIRestoreState[] __asm__("s_093eee04");
extern const char s_sendingErrorPOIRestoreState[] __asm__("s_093eee28");
extern const char s_sendPOIGetDetailsResultResultCodeLocation[] __asm__("s_093eeeac");
extern const char s_receivedPOIAddCharacterC[] __asm__("s_093eeee4");
extern const char s_warningIgnoredPOIAddCharacterC[] __asm__("s_093eef04");
extern const char s_sendingErrorPOIAddCharacter[] __asm__("s_093eef2c");
extern const char s_receivedPOISelectListItemIndexRefine[] __asm__("s_093ef094");
extern const char s_warningIgnoredPOISelectListItemIndexRefine[] __asm__("s_093ef0c8");
extern const char s_sendingErrorPOISelectListItem[] __asm__("s_093ef104");
extern const char s_receivedPOISetInputSAutoSelectInputRefine[] __asm__("s_093ef128");
extern const char s_warningIgnoredPOISetInputSSelectInputRefine[] __asm__("s_093ef164");
extern const char s_sendingErrorPOISetInput[] __asm__("s_093ef1a4");
extern const char s_receivedPOISetSortOrderSortOrder[] __asm__("s_093ef1c0");
extern const char s_warningIgnoredPOISetSortOrderSortOrder[] __asm__("s_093ef1e8");
extern const char s_sendingErrorPOISetSortOrder[] __asm__("s_093ef218");
extern const char s_receivedPOIRequestValueListAnchorNextPageJumpToTopOfList[] __asm__("s_093ef238");
extern const char s_warningIgnoredPOIRequestValueListAnchorNextPageJumpToTopOfList[] __asm__("s_093ef280");
extern const char s_sendingErrorPOIRequestValueList[] __asm__("s_093ef2d4");
extern const char s_receivedPOIRequestValueListByIndexIndexNextPageJumpToTopOfList[] __asm__("s_093ef2f8");
extern const char s_warningIgnoredPOIRequestValueListIndexNextPageJumpToTopOfList[] __asm__("s_093ef348");
extern const char s_sendingErrorPOIRequestValueListByIndex[] __asm__("s_093ef398");
extern const char s_receivedPOIEnterByLDLdCategoryLD[] __asm__("s_093ef41c");
extern const char s_warningIgnoredPOIEnterByLDLdCategoryLD[] __asm__("s_093ef44c");
extern const char s_sendingErrorPOIEnterByLD[] __asm__("s_093ef484");
extern const char s_receivedPOIEnterByGeoIndexPositionWgs84LdCategoryLD[] __asm__("s_093ef4a0");
extern const char s_warningPOIEnterByGeoIndexPositionWgs84LdCategoryLD[] __asm__("s_093ef4ec");
extern const char s_sendingErrorPOIEnterByGeoIndex[] __asm__("s_093ef538");
extern const char s_receivedPOIEnterByNameLdCategoryLD[] __asm__("s_093ef55c");
extern const char s_warningIgnoredPOIEnterByNameLdCategoryLD[] __asm__("s_093ef58c");
extern const char s_sendingErrorPOIEnterByName[] __asm__("s_093ef5c4");
extern const char s_receivedPOIEnterByRouteLengthCorridorCategoryLDEnableGeoIndex[] __asm__("s_093ef664");
extern const char s_warningIgnoredPOIEnterByRouteLengthCorridorCategoryLD[] __asm__("s_093ef6b8");
extern const char s_receivedPOIEnterBySurroundingPositionWgs84RadiusCategory[] __asm__("s_093ef714");
extern const char s_warningIgnoredPOIEnterBySurroundingPositionWgs84Radius[] __asm__("s_093ef768");
extern const char s_sendingErrorPOIEnterBySurrounding[] __asm__("s_093ef7c4");
extern const CHBTraceInfo traceInterfaceSGNavAppPOIIN __asm__("d_09a6ce8c");
extern const CHBTraceInfo traceInterfaceSGNavAppPOIOUT __asm__("d_09a6ce80");

void CGNavAppCtrl::requestPOI_RestoreState(const CNavLocation &state)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIRestoreState);
    if (m_onOff->isReady()) {
        m_poiInput->restoreState(state);
    } else {
        trace.warning(s_warningIgnoredPOIRestoreState);
        trace.warning(s_sendingErrorPOIRestoreState);
        m_stub.sendError(47);
    }
}

void CGNavAppCtrl::sendPOI_GetDetailsResult(const int &resultCode, const CNavLocationDetails &location)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIOUT);
    if (trace.isEnabled(64))
        trace.debug(s_sendPOIGetDetailsResultResultCodeLocation, resultCode, location.toString().c_str());
    m_stub.sendPOI_GetDetailsResult(resultCode, location);
}

void CGNavAppCtrl::requestPOI_AddCharacter(const CHBString &character)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIAddCharacterC, character.c_str());
    if (m_onOff->isReady()) {
        m_poiInput->addCharacter(character);
    } else {
        trace.warning(s_warningIgnoredPOIAddCharacterC, character.c_str());
        trace.warning(s_sendingErrorPOIAddCharacter);
        m_stub.sendError(37);
    }
}

void CGNavAppCtrl::requestPOI_SelectListItem(const int &index, const int &refine)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOISelectListItemIndexRefine, index, refine);
    if (m_onOff->isReady()) {
        m_poiInput->selectListItem(index, refine);
    } else {
        trace.warning(s_warningIgnoredPOISelectListItemIndexRefine, index, refine);
        trace.warning(s_sendingErrorPOISelectListItem);
        m_stub.sendError(41);
    }
}

void CGNavAppCtrl::requestPOI_SetInput(const CHBString &input, const int &autoSelectInput, const int &refine)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOISetInputSAutoSelectInputRefine, input.c_str(), autoSelectInput, refine);
    if (m_onOff->isReady()) {
        m_poiInput->setInput(input, autoSelectInput, refine);
    } else {
        trace.warning(s_warningIgnoredPOISetInputSSelectInputRefine, input.c_str(), autoSelectInput, refine);
        trace.warning(s_sendingErrorPOISetInput);
        m_stub.sendError(39);
    }
}

void CGNavAppCtrl::requestPOI_SetSortOrder(const int &sortOrder)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOISetSortOrderSortOrder, sortOrder);
    if (m_onOff->isReady()) {
        m_poiInput->setSortOrder(sortOrder);
    } else {
        trace.warning(s_warningIgnoredPOISetSortOrderSortOrder, sortOrder);
        trace.warning(s_sendingErrorPOISetSortOrder);
        m_stub.sendError(66);
    }
}

void CGNavAppCtrl::requestPOI_RequestValueList(const CHBString &anchor, const int &nextPage, const int &jumpToTopOfList)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIRequestValueListAnchorNextPageJumpToTopOfList, anchor.c_str(), nextPage, jumpToTopOfList);
    if (m_onOff->isReady()) {
        m_poiInput->requestValueList(anchor, nextPage, jumpToTopOfList);
    } else {
        trace.warning(s_warningIgnoredPOIRequestValueListAnchorNextPageJumpToTopOfList, anchor.c_str(), nextPage, jumpToTopOfList);
        trace.warning(s_sendingErrorPOIRequestValueList);
        m_stub.sendError(45);
    }
}

void CGNavAppCtrl::requestPOI_RequestValueListByIndex(const int &index, const int &nextPage, const int &jumpToTopOfList)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIRequestValueListByIndexIndexNextPageJumpToTopOfList, index, nextPage, jumpToTopOfList);
    if (m_onOff->isReady()) {
        m_poiInput->requestValueListByIndex(index, nextPage, jumpToTopOfList);
    } else {
        trace.warning(s_warningIgnoredPOIRequestValueListIndexNextPageJumpToTopOfList, index, nextPage, jumpToTopOfList);
        trace.warning(s_sendingErrorPOIRequestValueListByIndex);
        m_stub.sendError(61);
    }
}

void CGNavAppCtrl::requestPOI_EnterByLD(const CNavLocation &location, const CNavLocation &category)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIEnterByLDLdCategoryLD, location.toString().c_str(), category.toString().c_str());
    if (m_onOff->isReady()) {
        m_poiInput->enterByLD(location, category);
    } else {
        trace.warning(s_warningIgnoredPOIEnterByLDLdCategoryLD, location.toString().c_str(), category.toString().c_str());
        trace.warning(s_sendingErrorPOIEnterByLD);
        m_stub.sendError(49);
    }
}

void CGNavAppCtrl::requestPOI_EnterByGeoIndex(const int &position, const CNavGeoPos &coordinates, const CNavLocation &location, const CNavLocation &category)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIEnterByGeoIndexPositionWgs84LdCategoryLD, position, coordinates.toString().c_str(), location.toString().c_str(), category.toString().c_str());
    if (m_onOff->isReady()) {
        m_poiInput->enterByGeoIndex(position, coordinates, location, category);
    } else {
        trace.warning(s_warningPOIEnterByGeoIndexPositionWgs84LdCategoryLD, position, coordinates.toString().c_str(), location.toString().c_str(), category.toString().c_str());
        trace.warning(s_sendingErrorPOIEnterByGeoIndex);
        m_stub.sendError(63);
    }
}

void CGNavAppCtrl::requestPOI_EnterByName(const CNavLocation &location, const CNavLocation &category)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIEnterByNameLdCategoryLD, location.toString().c_str(), category.toString().c_str());
    if (m_onOff->isReady()) {
        m_poiInput->enterByName(location, category);
    } else {
        trace.warning(s_warningIgnoredPOIEnterByNameLdCategoryLD, location.toString().c_str(), category.toString().c_str());
        trace.warning(s_sendingErrorPOIEnterByName);
        m_stub.sendError(36);
    }
}

void CGNavAppCtrl::requestPOI_EnterByRoute(const int &length, const int &corridor, const CNavLocation &category, const int &isGeoIndexEnabled)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIEnterByRouteLengthCorridorCategoryLDEnableGeoIndex, length, corridor, category.toString().c_str(), isGeoIndexEnabled);
    if (m_onOff->isReady()) {
        m_poiInput->enterByRoute(length, corridor, category, isGeoIndexEnabled);
    } else {
        trace.warning(s_warningIgnoredPOIEnterByRouteLengthCorridorCategoryLD, length, corridor, category.toString().c_str(), isGeoIndexEnabled);
    }
}

void CGNavAppCtrl::requestPOI_EnterBySurrounding(const int &position, const CNavGeoPos &coordinates, const int &radius, const CNavLocation &category)
{
    CHBTrace trace(&traceInterfaceSGNavAppPOIIN);
    if (trace.isEnabled(64))
        trace.debug(s_receivedPOIEnterBySurroundingPositionWgs84RadiusCategory, getPositionTypeName(position), position, coordinates.toString().c_str(), radius, category.toString().c_str());
    if (m_onOff->isReady()) {
        m_poiInput->enterBySurrounding(coordinates, position, radius, category);
    } else {
        trace.warning(s_warningIgnoredPOIEnterBySurroundingPositionWgs84Radius, getPositionTypeName(position), position, coordinates.toString().c_str(), radius, category.toString().c_str());
        trace.warning(s_sendingErrorPOIEnterBySurrounding);
        m_stub.sendError(50);
    }
}
