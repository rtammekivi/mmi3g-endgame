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
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5();
    virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19(); virtual void slot20();
    virtual void onLiResultsAfterSetInput(const int &available, const int &last, const int &unique, const int &error);
    virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33();
    virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41();
    virtual void onPoiResultsAfterSelectInput(const int &available, const int &last, const int &unique, const int &error);

    void requestAddCharacter(const LiPoiMode &mode, const CHBString &character) __asm__("FUN_0859e5d8");
    void requestDeleteAllCharacters(const LiPoiMode &mode) __asm__("FUN_0859e6d8");
    void requestSelectInput(const LiPoiMode &mode) __asm__("FUN_0859ec24");
    void requestSelectListItem(const LiPoiMode &mode, const int &index) __asm__("FUN_0859ecb8");
    void requestSetInput(const LiPoiMode &mode, const CHBString &input, const int &criterion) __asm__("FUN_0859ed54");
    void requestUndoCharacter(const LiPoiMode &mode) __asm__("FUN_0859ee00");
    void requestRequestValueList(const LiPoiMode &mode, const int &start, const int &count) __asm__("FUN_0859ee90");

    void prepareLdforGetDetails(CNavLocation &location) __asm__("FUN_0859e7d8");
    void responseLIResultsAfterSetInput(const int &available) __asm__("FUN_0859f064");
    void responsePOIResultsAfterSelectInput() __asm__("FUN_0859f268");
    void responseRequestValueList(const LiPoiMode &mode) __asm__("FUN_0859f328");
    void responseLIResultsAfterSetInputWithTown(const int &addNavID, const CNavLocationEntry &navID, const int &hasName,
                                                const CHBString &name, const int &addGeoPos,
                                                const CNavLocationEntry &geoPos) __asm__("FUN_0859f43c");
    void responseLiCurrentStateWithOrigDetail(const CNavLocation &detail, const CNavLocation &origin,
                                              const CNavLocation &additionalInfo) __asm__("FUN_0859f744");
    void responseLiCurrentStateWithAdditionalInfoAndNavID(const CNavLocation &detail, const int &addNavID,
                                                          const CNavLocationEntry &navID, const CNavLocation &origin,
                                                          const int &addGeoPos, const CNavLocationEntry &geoPos) __asm__("FUN_0859fa24");
    void responsePoiGetDetailsResult(const CNavLocation &location, const CNavLocation &details) __asm__("FUN_085a0b84");
    void responseLiGetLocationDescriptionTransformResult(const CNavLocation &location, const int &hasPosition,
                                                         const CNavGeoPos &position, const CNavLocation &details) __asm__("FUN_085a0cd4");
    void responseLiCurrentStateWithOrigDetailAndPOIValueList(const CNavLocation &detail) __asm__("FUN_0859f5c4");
    void requestLiSetCurrentLDWithReducedPOIDetail(const CNavLocation &location, const CNavLocation &detail) __asm__("FUN_0859fb7c");
    void requestPOI_EnterByCurrentLDWithUpdatedGeoPos() __asm__("FUN_0859fc30");
    void requestPOI_EnterByTopPoi(const CNavLocation &location) __asm__("FUN_0859fe54");
    void requestPOI_EnterByLDOrSurroundingStartedByCategory(const CNavLocation &location) __asm__("FUN_085a0050");
    void requestPOI_EnterByLDOrSurrounding(const CNavLocation &location) __asm__("FUN_085a01b0");
    void requestPOI_EnterByLDForChildByStartCrit(const CHBString &startCriterion, const CNavLocation &location) __asm__("FUN_085a03a0");
    void requestLI_SetCurrentLDWithGetDetailsResult(const CNavLocation &location) __asm__("FUN_085a0800");
    void requestLI_GetLocationDescriptionTransform(const CNavLocation &location, const int &reduce) __asm__("FUN_085a08cc");
    void requestLI_GetDetailsForCurrentLD(const int &addGeoPos, const CNavLocation &source) __asm__("FUN_085a09e0");
    void requestLI_GetDetails(const CNavLocation &location) __asm__("FUN_085a0ad4");
    short findPoiCriterion(int criterion) __asm__("FUN_085a0e6c");
    void requestPOI_SelectListItem(const int &criterion) __asm__("FUN_085a0f3c");

private:
    CSGNavLiPoiProxy *m_proxy;
    CSGNavAppProxy *m_navApp;
    CSPHNavPresCtrl *m_ctrl;
    CLiPoiFSM *m_fsm;
};

#endif
