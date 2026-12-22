#ifndef CSGNAVPROXIES_H
#define CSGNAVPROXIES_H

#pragma interface
#include "CNavRoute.h"
#include "CSPHNavPresCtrl.h"

class CSPHNavTraceCtrl;
class CSGNavAppEventListener;
class CSGNavLiPoiEventListener;
class CNavNumberedDestinations;
class CNavNumberedRoutes;

class CNavValueListEntry {
public:
    char m_pad0[24];
    int m_criterion;
    int m_28[2];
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

class CNavInputState {
public:
    CNavInputState &operator=(const CNavInputState &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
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
    static CSGNavLiPoiProxy *getInstance(const char *name) __asm__("FUN_0817550c");
    static void releaseInstance(const char *name) __asm__("FUN_08175538");
    static void releaseInstance(CSGNavLiPoiProxy *proxy) __asm__("FUN_08175550");
    int requestDM_LastDestinations_ReplaceAll(CSGNavListener *listener, const CNavNumberedDestinations &destinations) __asm__("FUN_08177cd4");
    int requestDM_RecentRoutes_ReplaceAll(CSGNavListener *listener, const CNavNumberedRoutes &routes) __asm__("FUN_08177d38");
    int requestETC_CreateMemoryPoint(CSGNavListener *listener, const CNavLocation &location) __asm__("FUN_08175b9c");
    int requestETC_SendACLineCommand(CSGNavListener *listener, const CHBString &command) __asm__("FUN_08175c04");
    void requestETC_SetLanguage(const int &language, const int &speaker, int speakerId) __asm__("FUN_08175cec");
    void requestETC_SetListOptions(const int &listType, int enable, int minSegments, int maxSegments, int minDistance, int maxDistance, int shrinkList) __asm__("FUN_08175d48");
    void requestETC_SetMetricSystem(const int &metricSystem) __asm__("FUN_08175da4");
    int requestLI_StartSpeller(CSGNavListener *listener, const int &criterion, const CHBString &initialInput, int removeZip, int removeTown, int removeStreet, int isAmbiguousListEnabled) __asm__("FUN_0817628c");
    int requestLI_StartMultiCriteriaSpeller(CSGNavListener *listener, const int &criterion1, const int &criterion2, const CHBString &initialInput, int removeZip, int removeTown, int removeStreet, int isAmbiguousListEnabled) __asm__("FUN_081761f8");
    int requestPOI_EnterByGeoIndex(CSGNavListener *listener, const int &position, const CNavGeoPos &coordinates, const CNavLocation &location, const CNavLocation &category) __asm__("FUN_08176494");
    int requestPOI_EnterByLD(CSGNavListener *listener, const CNavLocation &location, const CNavLocation &category) __asm__("FUN_08176530");
    int requestPOI_EnterByName(CSGNavListener *listener, const CNavLocation &location, const CNavLocation &category) __asm__("FUN_081765b8");
    int requestPOI_EnterByPhonenumber(CSGNavListener *listener, const CNavLocation &location) __asm__("FUN_08176640");
    int requestPOI_EnterByRoute(CSGNavListener *listener, int length, int corridor, const CNavLocation &category, int isGeoIndexEnabled) __asm__("FUN_081766a8");
    int requestPOI_EnterBySurrounding(CSGNavListener *listener, const int &positionType, const CNavGeoPos &coordinates, int radius, const CNavLocation &category) __asm__("FUN_0817672c");
    int requestPOI_RequestValueListByIndex(CSGNavListener *listener, int index, int nextPage, int jumpToTopOfList) __asm__("FUN_081768ec");
    void requestRG_Start(const CNavRoute &route) __asm__("FUN_08176c4c");
    void requestRG_WP_Start(const CNavRoute &route) __asm__("FUN_08176ce4");
    int requestRI_SetLocation(CSGNavListener *listener, const CNavLocationDetails &location, int isDefaultRouteOptionsSet) __asm__("FUN_08176e28");
    int requestRIC_AddRoute(CSGNavListener *listener, const CNavRoute &route) __asm__("FUN_08176ff0");
    int requestRIC_AlterRouteOptions(CSGNavListener *listener, const CNavRouteOption &options) __asm__("FUN_08177058");
    int requestRIC_CalculateRoute(CSGNavListener *listener, const CNavRoute &route) __asm__("FUN_08177108");
    int requestPOI_GetDetails(CSGNavListener *listener, int index) __asm__("FUN_081767c0");
    int requestRIC_StartGuidance(CSGNavListener *listener, int index) __asm__("FUN_08177218");
    int requestRIC_CalculateStopover(CSGNavListener *listener, int index) __asm__("FUN_08177170");

    const CNavLocation &getLI_CurrentLD(int &state) const { state = m_liCurrentLDState; return m_liCurrentLD; }
    const CNavLocation &getPOI_CurrentLD(int &state) const { state = m_poiCurrentLDState; return m_poiCurrentLD; }
    int getPOI_Available(int &state) const { state = m_poiAvailableState; return m_poiAvailable; }
    const CNavValueList &getPOI_ValueList(int &state) const { state = m_poiValueListState; return m_poiValueList; }
    unsigned getPOI_ValueListCount(int &state) const { state = m_poiValueListCountState; return m_poiValueListCount; }
    const CNavLocationDetails &getLI_LocationDetails(int &state) const { state = m_liLocationDetailsState; return m_liLocationDetails; }
    const int &getPOI_Result() const { return m_poiResult; }
    const CNavInputState &getLI_State() const { return m_liState; }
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
    char m_pad4476[36];
    CNavAttributeState m_poiCurrentLDState;
    CNavAttributeState m_poiAvailableState;
    char m_pad4520[8];
    CNavAttributeState m_poiValueListCountState;
    CNavAttributeState m_poiValueListState;
    char m_pad4536[20];
    CNavAttributeState m_liLocationDetailsState;
    char m_pad4560[128];
    CNavAttributeState m_liResultState;
    char m_pad4692[48];
    int m_poiResult;
    char m_pad4744[616];
    CNavInputState m_liState;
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
    int requestETC_SendACLineCommand(void *listener, const CHBString &command) __asm__("FUN_08105fb0");
    void requestLI_SetStartPosition(const CNavLocation &location) __asm__("FUN_08106780");
    int requestLI_GetDetails(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_0810619c");
    int requestLI_GetLocationDescriptionTransform(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_08106378");
    int requestLI_GetSpeakableContent(CSGNavAppEventListener *listener, const CNavLocation &location, const CHBString &request) __asm__("FUN_08106ab8");
    int requestRG_RestartRouteGuidance(CSPHNavTraceCtrl *listener, const CNavRoute &route, int resume) __asm__("FUN_08106704");
    void requestRG_StartRouteGuidance(const CNavRoute &route) __asm__("FUN_081067c8");
    void requestRRD_StartCalculation(const CNavRoute &route) __asm__("FUN_08106920");
    void cancelNotification(unsigned id, CSGNavAppEventListener *listener) __asm__("FUN_08105c64");
    int requestLI_GetVicinityDescription(CSGNavAppEventListener *listener, const CNavLocation &location, int requestSignpost, const int &optionFlags) __asm__("FUN_08106b40");
    void requestRG_StopRouteCalculation(int routeHandle) __asm__("FUN_0810665c");
    void requestRG_DeleteRoute(int routeHandle) __asm__("FUN_08106694");
    void requestRG_CalculateRoute(const CNavRoute &route, int alternative, int flags) __asm__("FUN_081065ac");
    void requestRG_StartRoute(int routeHandle) __asm__("FUN_08106810");
    void requestRG_RestartRoute(int routeHandle) __asm__("FUN_081066cc");
    int requestRG_PrepareRoute(CSGNavAppEventListener *listener, const CNavRoute &route) __asm__("FUN_081063e0");
    const int &getRG_RouteHandle(int &state) const { state = m_rgRouteHandleState; return m_rgRouteHandle; }
    const int &getRG_RouteCalculateState(int &state) const { state = m_rgRouteCalculateStateState; return m_rgRouteCalculateState; }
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
    char m_pad0[692];
    int m_rgRouteCalculateState;
    int m_pad696;
    int m_rgRouteHandle;
    char m_pad704[48];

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
    char m_pad4992[28];
    int m_rgRouteHandleState;
    int m_rgRouteCalculateStateState;
    char m_pad5028[108];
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
