#ifndef LIPOIAH_H
#define LIPOIAH_H

#pragma interface
#include "CSPHNavPresCtrl.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceLiPoiAh __asm__("d_09ce1450");
extern const CHBTraceInfo traceLiPoiAhResponse __asm__("d_09ce1444");

enum LiPoiMode { LIPOI_MODE_LI, LIPOI_MODE_POI };

class CNavValueListEntry {
public:
    char m_pad0[24];
    int m_criterion;
};

class CNavValueList {
public:
    CNavValueList();
    ~CNavValueList();
    CNavValueList &operator=(const CNavValueList &other) __asm__("FUN_08140ab4");
    const CNavValueListEntry &operator[](int index) const __asm__("FUN_081400d0");

private:
    int m_data[22];
};

class CSGNavLiPoiProxy {
public:
    int requestLI_AddCharacter(CSGNavListener *listener, const CHBString &character) __asm__("FUN_08175e98");
    int requestLI_DeleteAllCharacters(CSGNavListener *listener) __asm__("FUN_08175f48");
    int requestLI_RequestValueList(CSGNavListener *listener, const int &start, int count, int flags) __asm__("FUN_08175f90");
    int requestLI_SelectListItem(CSGNavListener *listener, int index) __asm__("FUN_08176014");
    int requestLI_SelectInput(CSGNavListener *listener) __asm__("FUN_08176068");
    int requestLI_SetInput(CSGNavListener *listener, const CHBString &input, int criterion) __asm__("FUN_081760b0");
    int requestLI_UndoCharacter(CSGNavListener *listener) __asm__("FUN_0817612c");
    int requestPOI_AddCharacter(CSGNavListener *listener, const CHBString &character) __asm__("FUN_0817637c");
    int requestPOI_DeleteAllCharacters(CSGNavListener *listener) __asm__("FUN_081763e4");
    int requestPOI_RequestValueList(CSGNavListener *listener, const int &start, int count, int flags) __asm__("FUN_08176868");
    int requestPOI_SelectInput(CSGNavListener *listener, int flags) __asm__("FUN_081769c4");
    int requestPOI_SelectListItem(CSGNavListener *listener, int index, int flags) __asm__("FUN_08176a18");
    int requestPOI_SetInput(CSGNavListener *listener, const CHBString &input, int criterion, int flags) __asm__("FUN_08176a84");
    int requestPOI_UndoCharacter(CSGNavListener *listener) __asm__("FUN_08176b5c");
    int requestLI_SetCurrentLD(CSGNavListener *listener, const CNavLocation &location, int mode, int flags) __asm__("FUN_08176174");
    int requestPOI_EnterByLD(CSGNavListener *listener, const CNavLocation &location) __asm__("FUN_0817642c");
    int requestPOI_EnterBySurrounding(CSGNavListener *listener, const CNavLocation &location, const CNavLocation &filter) __asm__("FUN_08176530");

    const CNavLocation &getLI_CurrentLD(int &state) const { state = m_liCurrentLDState; return m_liCurrentLD; }
    const CNavLocation &getPOI_CurrentLD(int &state) const { state = m_poiCurrentLDState; return m_poiCurrentLD; }
    int getPOI_Available(int &state) const { state = m_poiAvailableState; return m_poiAvailable; }
    const CNavValueList &getPOI_ValueList(int &state) const { state = m_poiValueListState; return m_poiValueList; }
    unsigned getPOI_ValueListCount(int &state) const { state = m_poiValueListCountState; return m_poiValueListCount; }
    const CNavValueList &getLiValueList() const { return m_liValueList; }
    const CNavValueList &getLiDetailValueList() const { return m_liDetailValueList; }

private:
    char m_pad0[216];
    CNavLocation m_liCurrentLD;
    char m_pad248[320];
    CNavLocation m_poiCurrentLD;
    char m_pad600[56];
    int m_poiAvailable;
    char m_pad660[112];
    CNavValueList m_poiValueList;
    unsigned m_poiValueListCount;
    char m_pad864[3508];
    CNavAttributeState m_liCurrentLDState;
    char m_pad4376[136];
    CNavAttributeState m_poiCurrentLDState;
    CNavAttributeState m_poiAvailableState;
    char m_pad4520[8];
    CNavAttributeState m_poiValueListCountState;
    CNavAttributeState m_poiValueListState;
    char m_pad4536[204];
    CNavValueList m_liValueList;
    char m_pad4828[556];
    CNavValueList m_liDetailValueList;
};

class CSGNavAppProxy {
public:
    int requestLI_GetDetails(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_0810619c");
    int requestLI_GetLocationDescriptionTransform(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_08106378");
};

class CLiPoiFsm {
public:
    char m_pad0[552];
    CNavLocation m_detailLocation;
    char m_pad584[120];
    CNavLocation m_transformLocation;
    char m_pad736[88];
    int m_positionReplaced;
};

int parseSelectionCriterion(const CHBString &text) __asm__("FUN_085a10f0");
int isAddressCriterion(const int &criterion) __asm__("FUN_085a136e");
int getPoiIconCategory(const int &category) __asm__("FUN_085a12ac");
CNavLocation reducePoiDetail(const CNavLocation &location, const CNavLocation &detail) __asm__("FUN_085a15d8");
CNavLocation reduceToGeoPos(const CNavLocation &location) __asm__("FUN_085a16ec");
void prependLocation(CNavLocation &location, const CNavLocation &source) __asm__("FUN_085a148c");
void removeFollowingCriterion(CNavLocation &location, const int &criterion) __asm__("FUN_085a1518");
CNavLocation reduceToPosition(const CNavLocation &location) __asm__("FUN_085a1764");
CNavLocation reduceToAddress(const CNavLocation &location) __asm__("FUN_085a17fc");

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
    void responseLiCurrentStateWithOrigDetailAndPOIValueList(const CNavLocation &detail) __asm__("FUN_0859f5c4");
    void requestLiSetCurrentLDWithReducedPOIDetail(const CNavLocation &location, const CNavLocation &detail) __asm__("FUN_0859fb7c");
    void requestPOI_EnterByCurrentLDWithUpdatedGeoPos() __asm__("FUN_0859fc30");
    void requestPOI_EnterByTopPoi(const CNavLocation &location) __asm__("FUN_0859fe54");
    void requestPOI_EnterByLDOrSurroundingStartedByCategory(const CNavLocation &location) __asm__("FUN_085a0050");
    void requestPOI_EnterByLDOrSurrounding(const CNavLocation &location) __asm__("FUN_085a01b0");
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
    CLiPoiFsm *m_fsm;
};

#endif
