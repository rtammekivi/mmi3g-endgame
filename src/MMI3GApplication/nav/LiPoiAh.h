#ifndef LIPOIAH_H
#define LIPOIAH_H

#pragma interface
#include "CHmiLocationDetails.h"
#include "CLiPoiFSM.h"
#include "CSGNavProxies.h"
#include "navLocationFilters.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLiPoiAh __asm__("d_09ce1450");
extern const CHBTraceInfo traceLiPoiAhResponse __asm__("d_09ce1444");

enum LiPoiMode { LIPOI_MODE_LI, LIPOI_MODE_POI };

class LiPoiAh {
public:
    virtual void started() __asm__("FUN_0859e574");
    virtual void slot1() __asm__("FUN_0859e598");
    virtual void slot2() __asm__("FUN_0859e5c8");
    virtual void requestCancelSpeller() __asm__("FUN_0859e674");
    virtual void requestRequestValueList(const LiPoiMode &mode, const CHBString &start, const int &count) __asm__("FUN_0859ee90");
    virtual void requestAddCharacter(const LiPoiMode &mode, const CHBString &character) __asm__("FUN_0859e5d8");
    virtual void requestUndoCharacter(const LiPoiMode &mode) __asm__("FUN_0859ee00");
    virtual void requestSetInput(const LiPoiMode &mode, const CHBString &input, const int &criterion) __asm__("FUN_0859ed54");
    virtual void requestSelectInput(const LiPoiMode &mode) __asm__("FUN_0859ec24");
    virtual void requestSelectListItem(const LiPoiMode &mode, const int &index) __asm__("FUN_0859ecb8");
    virtual void requestDeleteAllCharacters(const LiPoiMode &mode) __asm__("FUN_0859e6d8");
    virtual void requestLI_GetDetails(const CNavLocation &location) __asm__("FUN_085a0ad4");
    virtual void requestLI_GetDetailsForCurrentLD(const int &addGeoPos, const CNavLocation &source) __asm__("FUN_085a09e0");
    virtual void requestLI_RestoreState(const CNavPoiCategory &state) __asm__("FUN_0859e964");
    virtual void requestLI_SetCurrentLD(const CNavLocation &location) __asm__("FUN_0859e9d0");
    virtual void requestLI_StartSpeller(const int &type, const CHBString &country, const int &criterion, const int &reset, const int &maxCount) __asm__("FUN_0859ea48");
    virtual void requestStartMultiCriteriaSpeller(const int &type, const int &mode, const CHBString &country, const int &criterion, const int &reset, const int &maxCount) __asm__("FUN_0859e8cc");
    virtual void requestLI_GetLocationDescriptionTransform(const CNavLocation &location, const int &reduce) __asm__("FUN_085a08cc");
    virtual void requestLI_SetCurrentLDWithGetDetailsResult(const CNavLocation &location) __asm__("FUN_085a0800");
    virtual void requestETC_GetCountryAbbreviation(const CHBString &country) __asm__("FUN_0859e768");
    virtual void responseRequestValueList(const LiPoiMode &mode) __asm__("FUN_0859f328");
    virtual void responseLIResults(const int &updateSpellerResult, const int &currentState, const int &liValueList, const int &poiValueList) __asm__("FUN_0859efc0");
    virtual void responseLIResultsAfterSetInput(const int &available) __asm__("FUN_0859f064");
    virtual void responseLIResultsAfterSetInputWithTown(const int &addNavID, const CNavLocationEntry &navID, const int &hasName, const CHBString &name, const int &addGeoPos, const CNavLocationEntry &geoPos) __asm__("FUN_0859f43c");
    virtual void responseLiCurrentStateWithOrigDetail(const CNavLocation &detail, const CNavLocation &origin, const CNavLocation &additionalInfo) __asm__("FUN_0859f744");
    virtual void responseLiCurrentStateWithOrigDetailAndPOIValueList(const CNavLocation &detail) __asm__("FUN_0859f5c4");
    virtual void responseLiCurrentStateWithAdditionalInfoAndNavID(const CNavLocation &detail, const int &addNavID, const CNavLocationEntry &navID, const CNavLocation &origin, const int &addGeoPos, const CNavLocationEntry &geoPos) __asm__("FUN_0859fa24");
    virtual void responseLiGetLocationDescriptionTransformResult(const CNavLocation &location, const int &hasPosition, const CNavGeoPos &position, const CNavLocation &details) __asm__("FUN_085a0cd4");
    virtual void responseEtcGetCountryAbbreviationResult(const CHBString &abbreviation, const int &resultCode) __asm__("FUN_0859ef40");
    virtual void requestLiSetCurrentLDWithReducedPOIDetail(const CNavLocation &location, const CNavLocation &detail) __asm__("FUN_0859fb7c");
    virtual void requestPOI_EnterByLDOrSurrounding(const CNavLocation &location, const CNavLocation &origin) __asm__("FUN_085a01b0");
    virtual void requestPOI_EnterByLDOrSurroundingStartedByCategory(const CNavLocation &location, const CNavLocation &origin) __asm__("FUN_085a0050");
    virtual void requestPOI_EnterByTopPoi(const CNavLocation &location, const CNavLocation &origin) __asm__("FUN_0859fe54");
    virtual void requestPOI_EnterByName(const CNavLocation &location) __asm__("FUN_0859fdc8");
    virtual void requestPOI_EnterByPhonenumber(const CNavLocation &location) __asm__("FUN_0859eadc");
    virtual void requestPOI_EnterByLDForChildCategory(const CNavLocation &location) __asm__("FUN_085a0778");
    virtual void requestPOI_EnterByLDForChildName(const CNavLocation &location) __asm__("FUN_085a06f0");
    virtual void requestPOI_EnterByRoute(const int &routeClass, const int &radius) __asm__("FUN_0859fd2c");
    virtual void requestPOI_EnterByCurrentLDWithUpdatedGeoPos() __asm__("FUN_0859fc30");
    virtual void requestPOI_SelectListItem(const int &criterion) __asm__("FUN_085a0f3c");
    virtual void requestPOI_RestoreState(const CNavPoiCategory &state) __asm__("FUN_0859eb48");
    virtual void requestPOI_SetSortOrder(const int &sortOrder) __asm__("FUN_0859ebb4");
    virtual void responsePOIResults(const int &updateSpellerResult, const int &currentState, const int &liValueList, const int &poiValueList) __asm__("FUN_0859f118");
    virtual void responsePOIResultsAfterSetInput() __asm__("FUN_0859f1d4");
    virtual void responsePOIResultsAfterSelectInput() __asm__("FUN_0859f268");
    virtual void responsePoiGetDetailsResult(const CNavLocation &location, const CNavLocation &details) __asm__("FUN_085a0b84");


    void prepareLdforGetDetails(CNavLocation &location) __asm__("FUN_0859e7d8");
    void requestPOI_EnterByLDForChildByStartCrit(const CHBString &startCriterion, const CNavLocation &location) __asm__("FUN_085a03a0");
    short findPoiCriterion(int criterion) __asm__("FUN_085a0e6c");

private:
    CSGNavLiPoiProxy *m_proxy;
    CSGNavAppProxy *m_navApp;
    CSPHNavPresCtrl *m_ctrl;
    CLiPoiFSM *m_fsm;
};

#endif
