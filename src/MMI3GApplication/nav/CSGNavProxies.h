#ifndef CSGNAVPROXIES_H
#define CSGNAVPROXIES_H

#pragma interface
#include "CNavRoute.h"
#include "CSPHNavPresCtrl.h"

class CSPHNavTraceCtrl;
class CSGNavAppEventListener;
class CSGNavLiPoiEventListener;
class CSGNavAppRequest;
class CNavAppStringList;
class CNavAppValueList;
struct CNavAppCoordinate;
struct CNavAppSegment;

class CNavValueListEntry {
public:
    CHBString m_name;
    int m_4[5];
    int m_criterion;
    int m_hasId;
    int m_id;
    CNavGeoPos m_position;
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

class CNavPoiStates {
    friend class CSGNavLiPoiProxy;

public:
    int valueListCount() const { return m_valueListCount; }
    int valueList() const { return m_valueList; }

private:
    char m_pad0[36];
    CNavAttributeState m_currentLD;
    CNavAttributeState m_available;
    char m_pad44[8];
    CNavAttributeState m_valueListCount;
    CNavAttributeState m_valueList;
};

class CSGNavLiPoiProxy {
public:
    void requestNotification(unsigned id, CSGNavLiPoiEventListener *listener) __asm__("FUN_08175598");
    int requestLI_AddCharacter(CSGNavListener *listener, const CHBString &character) __asm__("FUN_08175e98");
    int requestLI_DeleteAllCharacters(CSGNavListener *listener) __asm__("FUN_08175f48");
    int requestLI_RequestValueList(CSGNavListener *listener, const CHBString &start, int count, int flags) __asm__("FUN_08175f90");
    int requestLI_SelectListItem(CSGNavListener *listener, int index) __asm__("FUN_08176014");
    int requestLI_SelectInput(CSGNavListener *listener) __asm__("FUN_08176068");
    int requestLI_SetInput(CSGNavListener *listener, const CHBString &input, int criterion) __asm__("FUN_081760b0");
    int requestLI_UndoCharacter(CSGNavListener *listener) __asm__("FUN_0817612c");
    int requestPOI_AddCharacter(CSGNavListener *listener, const CHBString &character) __asm__("FUN_0817637c");
    int requestPOI_DeleteAllCharacters(CSGNavListener *listener) __asm__("FUN_081763e4");
    int requestPOI_RequestValueList(CSGNavListener *listener, const CHBString &start, int count, int flags) __asm__("FUN_08176868");
    int requestPOI_SelectInput(CSGNavListener *listener, int flags) __asm__("FUN_081769c4");
    int requestPOI_SelectListItem(CSGNavListener *listener, int index, int flags) __asm__("FUN_08176a18");
    int requestPOI_SetInput(CSGNavListener *listener, const CHBString &input, int criterion, int flags) __asm__("FUN_08176a84");
    int requestPOI_UndoCharacter(CSGNavListener *listener) __asm__("FUN_08176b5c");
    int requestLI_SetCurrentLD(CSGNavListener *listener, const CNavLocation &location, int mode, int flags) __asm__("FUN_08176174");
    int requestPOI_EnterByLD(CSGNavListener *listener, const CNavLocation &location) __asm__("FUN_0817642c");
    int requestPOI_EnterBySurrounding(CSGNavListener *listener, const CNavLocation &location, const CNavLocation &filter) __asm__("FUN_08176530");

    const CNavLocation &getLI_CurrentLD(int &state) const { state = m_liCurrentLDState; return m_liCurrentLD; }
    const CNavLocation &getPOI_CurrentLD(int &state) const { state = m_poiStates.m_currentLD; return m_poiCurrentLD; }
    int getPOI_Available(int &state) const { state = m_poiStates.m_available; return m_poiAvailable; }
    const CNavValueList &getPOI_ValueList(int &state) const { state = m_poiStates.m_valueList; return m_poiValueList; }
    unsigned getPOI_ValueListCount(int &state) const { state = m_poiStates.m_valueListCount; return m_poiValueListCount; }
    const CNavLocationDetails &getLI_LocationDetails(int &state) const { state = m_liLocationDetailsState; return m_liLocationDetails; }
    const CNavPoiStates &poiStates() const { return m_poiStates; }
    const CNavValueList &poiValueList() const { return m_poiValueList; }
    unsigned poiValueListCount() const { return m_poiValueListCount; }
    const int &getPOI_Result() const { return m_poiResult; }
    const int &getLI_Result() const { return m_liResult; }
    const int &getLI_Result(int &state) const { state = m_liResultState; return m_liResult; }

    const int &getETC_IsOperable(int &state) const { state = m_etcIsOperableState; return m_etcIsOperable; }
    const CNavPosition &getSO_Position(int &state) const { state = m_soPositionState; return m_soPosition; }
    const CNavLocationDetails &getSO_VicinityDescription(int &state) const { state = m_soVicinityDescriptionState; return m_soVicinityDescription; }
    void requestSO_UpdateVicinityDescription(int active, int cycle, int distance, const int &flags) __asm__("FUN_0817726c");

private:
    char m_pad0[176];
    int m_etcIsOperable;
    char m_pad180[36];
    CNavLocation m_liCurrentLD;
    char m_pad248[320];
    CNavLocation m_poiCurrentLD;
    char m_pad600[56];
    int m_poiAvailable;
    char m_pad660[112];
    CNavValueList m_poiValueList;
    unsigned m_poiValueListCount;
    char m_pad864[2520];
    CNavLocationDetails m_liLocationDetails;
    char m_pad3484[572];
    CNavPosition m_soPosition;
    char m_pad4076[60];
    CNavLocationDetails m_soVicinityDescription;
    char m_pad4236[72];
    CNavAttributeState m_etcIsOperableState;
    char m_pad4312[60];
    CNavAttributeState m_liCurrentLDState;
    char m_pad4376[44];
    CNavAttributeState m_soPositionState;
    char m_pad4424[48];
    CNavAttributeState m_soVicinityDescriptionState;
    CNavPoiStates m_poiStates;
    char m_pad4536[20];
    CNavAttributeState m_liLocationDetailsState;
    char m_pad4560[128];
    CNavAttributeState m_liResultState;
    char m_pad4692[48];
    int m_poiResult;
    char m_pad4744[640];
    int m_liResult;
};

class CNavRrdInfo {
public:
    CNavRrdInfo(const CNavRrdInfo &other);
    CHBString toString() const __asm__("FUN_08339ee4");

    int m_0[3];
    int m_distance;
    int m_16[5];
};

class CNavTrailMemoryUtilization {
public:
    CNavTrailMemoryUtilization(const CNavTrailMemoryUtilization &other);

private:
    int m_data[4];
};

class CSGNavAppProxy {
public:
    void requestNotification(unsigned id, CSGNavAppEventListener *listener) __asm__("FUN_08105c50");
    int requestETC_CountryAbbreviation(CSGNavAppEventListener *listener, const CHBString &country) __asm__("FUN_08105e70");
    int requestLI_GetDetails(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_0810619c");
    int requestLI_GetLocationDescriptionTransform(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_08106378");
    int requestLI_GetSpeakableContent(CSGNavAppEventListener *listener, const CNavLocation &location, const CHBString &request) __asm__("FUN_08106ab8");
    int requestRG_RestartRouteGuidance(CSPHNavTraceCtrl *listener, const CNavRoute &route, int resume) __asm__("FUN_08106704");
    void requestRG_StartRouteGuidance(const CNavRoute &route) __asm__("FUN_081067c8");
    void requestRRD_StartCalculation(const CNavRoute &route) __asm__("FUN_08106920");
    int requestCodeText(CSGNavAppEventListener *listener, short subCode, unsigned short code, const CHBString &text) __asm__("FUN_08105df0");
    void requestMode(const int &mode, const int &value, unsigned char isPersistent) __asm__("FUN_08106014");
    int requestOrigin(CSGNavAppEventListener *listener, const CNavLocation &origin) __asm__("FUN_08106068");
    int requestLocationQuery(CSGNavAppEventListener *listener, const CNavLocation &location, int type, int first, int second, int third, const CHBString &text, int count) __asm__("FUN_0810626c");
    int requestDestination(CSGNavAppEventListener *listener, const CNavLocation &destination, unsigned char isResumed) __asm__("FUN_08106448");
    int requestValueFilter(CSGNavAppEventListener *listener, const CNavAppValueList &input, const CNavAppValueList &filter, int index) __asm__("FUN_0810651c");
    void requestRoute(const CNavRoute &route, int index, short count) __asm__("FUN_081065ac");
    int requestTripArea(CSGNavAppEventListener *listener, int first, int second, int third, int index, const CNavAppCoordinate &a, const CNavAppCoordinate &b, const CNavAppCoordinate &c, const CNavAppCoordinate &d) __asm__("FUN_08106870");
    int requestValues(CSGNavAppEventListener *listener, const CNavAppValueList &values, const int &order, int first, int count, int flags) __asm__("FUN_08106990");
    int requestLocationTexts(CSGNavAppEventListener *listener, const CNavLocation &location, const CHBString &first, const CHBString &second) __asm__("FUN_08106a24");
    int requestLocationType(CSGNavAppEventListener *listener, const CNavLocation &location, int type, const int &value) __asm__("FUN_08106b40");
    int requestSegment(CSGNavAppEventListener *listener, const CNavAppSegment &segment, int first, int last, unsigned short count) __asm__("FUN_08106c64");
    int requestSegmentMode(CSGNavAppEventListener *listener, const CNavAppSegment &segment, const int &mode) __asm__("FUN_08106d68");
    int requestNames(CSGNavAppEventListener *listener, const CNavAppStringList &names, const CHBString &first, const CHBString &second, const CHBString &third) __asm__("FUN_08106f10");
    const CNavLocation &getLI_TransformResult(int &state) const { state = m_liTransformResultState; return m_liTransformResult; }
    const CNavRrdInfo &getRRD_CalculatedInfo(int &state) const { state = m_rrdCalculatedInfoState; return m_rrdCalculatedInfo; }
    const CHBString &getETC_CountryAbbreviation(int &state) const { state = m_countryAbbreviationState; return m_countryAbbreviation; }
    const CNavTrailMemoryUtilization &getWP_TrailMemoryUtilization(int &state) const { state = m_wpTrailMemoryUtilizationState; return m_wpTrailMemoryUtilization; }
    const int &getWP_TrailOperatingMode(int &state) const { state = m_wpTrailOperatingModeState; return m_wpTrailOperatingMode; }
    const CHBString &getSpeakableContent(int &state) const { state = m_resultCodeState; return m_speakableContent; }
    const int &getResultCode(int &state) const { state = m_resultCodeState; return m_resultCode; }
    const int &getWP_Timestamp(int &state) const { state = m_wpTimestampState; return m_wpTimestamp; }
    const int &getWP_ErrorCode(int &state) const { state = m_wpErrorCodeState; return m_wpErrorCode; }

private:
    void track(unsigned request, int id, CSGNavAppEventListener *listener) __asm__("FUN_08094130");
    CSGNavAppRequest *createRequest(int type) __asm__("FUN_08105c90");
    void post(CSGNavAppRequest *request) __asm__("FUN_08093164");

    char m_pad0[16];
    int m_lastId;
    char m_pad20[732];

public:
    int m_rrdBusy;

private:
    CNavRrdInfo m_rrdCalculatedInfo;
    char m_pad792[3544];
    CNavTrailMemoryUtilization m_wpTrailMemoryUtilization;
    int m_wpTrailOperatingMode;
    char m_pad4356[584];
    CNavAttributeState m_rrdCalculatedInfoState;
    char m_pad4944[40];
    CNavAttributeState m_wpTrailMemoryUtilizationState;
    CNavAttributeState m_wpTrailOperatingModeState;
    char m_pad4992[144];
    CNavAttributeState m_liTransformResultState;
    char m_pad5140[60];
    CNavAttributeState m_countryAbbreviationState;
    char m_pad5204[4];
    int m_wpTimestampState;
    int m_resultCodeState;
    char m_pad5216[4];
    int m_wpErrorCodeState;
    char m_pad5224[60];
    int m_resultCode;
    char m_pad5288[4];
    CHBString m_countryAbbreviation;
    char m_pad5296[144];
    CNavLocation m_liTransformResult;
    char m_pad5472[1204];
    CHBString m_speakableContent;
    char m_pad6680[184];
    int m_wpTimestamp;
    int m_wpErrorCode;
};

#endif
