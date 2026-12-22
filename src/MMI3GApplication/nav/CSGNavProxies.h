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
class CNavNumberedDestinations;
class CNavNumberedRoutes;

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
    const CNavLocation &getPOI_CurrentLD(int &state) const { state = m_poiStates.m_currentLD; return m_poiCurrentLD; }
    int getPOI_Available(int &state) const { state = m_poiStates.m_available; return m_poiAvailable; }
    const CNavValueList &getPOI_ValueList(int &state) const { state = m_poiStates.m_valueList; return m_poiValueList; }
    unsigned getPOI_ValueListCount(int &state) const { state = m_poiStates.m_valueListCount; return m_poiValueListCount; }
    const CNavLocationDetails &getLI_LocationDetails(int &state) const { state = m_liLocationDetailsState; return m_liLocationDetails; }
    const CNavPoiStates &poiStates() const { return m_poiStates; }
    const CNavValueList &poiValueList() const { return m_poiValueList; }
    unsigned poiValueListCount() const { return m_poiValueListCount; }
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
    CNavPoiStates m_poiStates;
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

class CGNavAppRouteEvent {
public:
    CHBString toString() const __asm__("FUN_0833af28");

private:
    int m_0;

public:
    int m_type;
    int m_isCalculated;

private:
    int m_12[11];

public:
    int m_routeHandle;
    int isValid() const { return !m_hasError; }
    int isPending() const { return !m_isFinished; }

private:
    unsigned m_60 : 6;
    unsigned m_hasError : 1;
    unsigned m_isFinished : 1;
};

class CGNavAppRouteEventList {
public:
    const int &count() const { return m_count; }
    const CGNavAppRouteEvent &at(int index) const __asm__("FUN_08132548");

private:
    int m_count;
};

class CNavManeuverDistance {
    int m_0[4];
};

class CNavManeuverDescriptor {
    int m_0[6];
};

class CNavManeuverDescriptorEx {
    int m_0[3];
};

class CNavAnnouncementTime {
    int m_0[2];
};

class CGNavAppLane {
public:
    CHBString toString() const __asm__("FUN_0833aaa0");
};

class CGNavAppLaneList {
public:
    const int &count() const { return m_count; }
    const CGNavAppLane &at(int index) const __asm__("FUN_080c1678");

private:
    int m_count;
};

class CNavPositionAttributes {
    int m_0[7];
};

class CNavSignpost {
public:
    CNavSignpost &operator=(const CNavSignpost &other) __asm__("FUN_08341458");
    CHBString toString() const __asm__("FUN_083411ac");

private:
    int m_0[6];
};

class CSGNavAppProxy {
public:
    void requestNotification(unsigned id, CSGNavAppEventListener *listener) __asm__("FUN_08105c50");
    int requestETC_CountryAbbreviation(CSGNavAppEventListener *listener, const CHBString &country) __asm__("FUN_08105e70");
    int requestETC_SendACLineCommand(void *listener, const CHBString &command) __asm__("FUN_08105fb0");
    int requestLI_GetValueList(CSGNavAppEventListener *listener, const CNavLocation &location, int nextPage, int sortOrder, int isCountRequested, int flags, const CHBString &anchor, int count) __asm__("FUN_0810626c");
    void requestLI_SetStartPosition(const CNavLocation &location) __asm__("FUN_08106780");
    int requestLI_GetDetails(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_0810619c");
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
    void cancelNotification(unsigned id, CSGNavAppEventListener *listener) __asm__("FUN_08105c64");
    int requestLI_GetVicinityDescription(CSGNavAppEventListener *listener, const CNavLocation &location, int requestSignpost, const int &optionFlags) __asm__("FUN_08106b40");
    void requestRG_StopRouteCalculation(int routeHandle) __asm__("FUN_0810665c");
    void requestRG_DeleteRoute(int routeHandle) __asm__("FUN_08106694");
    void requestRG_CalculateRoute(const CNavRoute &route, int alternative, int flags) __asm__("FUN_081065ac");
    void requestRG_StartRoute(int routeHandle) __asm__("FUN_08106810");
    void requestRG_RestartRoute(int routeHandle) __asm__("FUN_081066cc");
    int requestRG_PrepareRoute(CSGNavAppEventListener *listener, const CNavRoute &route) __asm__("FUN_081063e0");
    const CNavPosition &getSO_PosPosition(int &state) const { state = m_soPosPositionState; return m_soPosPosition; }
    const CNavPositionAttributes &getSO_PosPositionAttributes(int &state) const { state = m_soPosPositionAttributesState; return m_soPosPositionAttributes; }
    const CNavLocation &getSO_PosPositionDescription(int &state) const { state = m_soPosPositionDescriptionState; return m_soPosPositionDescription; }
    const CNavLocation &getCurrentLD(int &state) const { state = m_soCurrentLDState; return m_soCurrentLD; }
    const CNavLocation &getNextLD(int &state) const { state = m_soNextLDState; return m_soNextLD; }
    const CNavLocation &getPreviousLD(int &state) const { state = m_soPreviousLDState; return m_soPreviousLD; }
    const CNavSignpost &getCurrentSignPost(int &state) const { state = m_soCurrentSignPostState; return m_soCurrentSignPost; }
    const CNavSignpost &getNextSignPost(int &state) const { state = m_soNextSignPostState; return m_soNextSignPost; }
    const CNavSignpost &getPreviousSignPost(int &state) const { state = m_soPreviousSignPostState; return m_soPreviousSignPost; }
    const CGNavAppRouteEventList &getRT2_Ways(int &state) const { state = m_rt2WaysState; return m_rt2Ways; }
    const int &getRG_RouteGuidanceState(int &state) const { state = m_rgRouteGuidanceStateState; return m_rgRouteGuidanceState; }
    const int &getRT_CurrentDestinationAttributeIndexL1(int &state) const { state = m_rtCurrentDestinationAttributeIndexL1State; return m_rtCurrentDestinationAttributeIndexL1; }
    const CGNavAppRouteEventList &getRT2_Route(int &state) const { state = m_rt2RouteState; return m_rt2Route; }
    const CNavRoute &getPreparedRoute(int &state) const { state = m_preparedRouteState; return m_preparedRoute; }
    const int &getRG_AirDistanceToNextDestination(int &state) const { state = m_rgAirDistanceToNextDestinationState; return m_rgAirDistanceToNextDestination; }
    const CHBString &getRG_CurrentStreet(int &state) const { state = m_rgCurrentStreetState; return m_rgCurrentStreet; }
    const unsigned char &getRG_DirectionToNextDestination(int &state) const { state = m_rgDirectionToNextDestinationState; return m_rgDirectionToNextDestination; }
    const CNavManeuverDistance &getRG_DistanceToNextManeuver(int &state) const { state = m_rgDistanceToNextManeuverState; return m_rgDistanceToNextManeuver; }
    const int &getRG_DistanceToNextDestination(int &state) const { state = m_rgDistanceToNextDestinationState; return m_rgDistanceToNextDestination; }
    const CGNavAppLaneList &getRG_LaneRecommendation(int &state) const { state = m_rgLaneRecommendationState; return m_rgLaneRecommendation; }
    const CNavManeuverDescriptor &getRG_NextManeuverDescriptor(int &state) const { state = m_rgNextManeuverDescriptorState; return m_rgNextManeuverDescriptor; }
    const CNavManeuverDescriptorEx &getRG_NextManeuverDescriptorEx(int &state) const { state = m_rgNextManeuverDescriptorExState; return m_rgNextManeuverDescriptorEx; }
    const CHBString &getRG_TurnToStreet(int &state) const { state = m_rgTurnToStreetState; return m_rgTurnToStreet; }
    const CNavRouteOption &getRG_UnfulfilledRouteOptions(int &state) const { state = m_rgUnfulfilledRouteOptionsState; return m_rgUnfulfilledRouteOptions; }
    const int &getRG_TimeToNextDestination(int &state) const { state = m_rgTimeToNextDestinationState; return m_rgTimeToNextDestination; }
    const int &getRG_TimeToNextDestinationEx(int &state) const { state = m_rgTimeToNextDestinationExState; return m_rgTimeToNextDestinationEx; }
    const CNavSignpost &getRG_SignpostDescription(int &state) const { state = m_rgSignpostDescriptionState; return m_rgSignpostDescription; }
    const CNavAnnouncementTime &getRG_EstimatedTravelTimeOfNextAnnouncement(int &state) const { state = m_rgEstimatedTravelTimeOfNextAnnouncementState; return m_rgEstimatedTravelTimeOfNextAnnouncement; }
    const int &getWP_DistanceToBaseline(int &state) const { state = m_wpDistanceToBaselineState; return m_wpDistanceToBaseline; }
    const unsigned char &getWP_DirectionToWaypoint(int &state) const { state = m_wpDirectionToWaypointState; return m_wpDirectionToWaypoint; }
    const CHBString &getETC_ACAnswer(int &state) const { state = m_acAnswerState; return m_acAnswer; }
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
    void track(unsigned request, int id, CSGNavAppEventListener *listener) __asm__("FUN_08094130");
    CSGNavAppRequest *createRequest(int type) __asm__("FUN_08105c90");
    void post(CSGNavAppRequest *request) __asm__("FUN_08093164");

    char m_pad0[16];
    int m_lastId;
    char m_pad20[388];
    int m_rgAirDistanceToNextDestination;
    char m_pad412[4];
    CHBString m_rgCurrentStreet;
    unsigned char m_rgDirectionToNextDestination;
    char m_pad421[3];
    int m_rgDistanceToNextDestination;
    CNavManeuverDistance m_rgDistanceToNextManeuver;
    CNavAnnouncementTime m_rgEstimatedTravelTimeOfNextAnnouncement;
    char m_pad452[28];
    CGNavAppLaneList m_rgLaneRecommendation;
    char m_pad484[108];
    CNavManeuverDescriptor m_rgNextManeuverDescriptor;
    CNavManeuverDescriptorEx m_rgNextManeuverDescriptorEx;
    char m_pad628[64];
    int m_rgRouteCalculateState;
    int m_rgRouteGuidanceState;
    int m_rgRouteHandle;
    CNavSignpost m_rgSignpostDescription;
    int m_rgTimeToNextDestination;
    int m_rgTimeToNextDestinationEx;
    CHBString m_rgTurnToStreet;
    CNavRouteOption m_rgUnfulfilledRouteOptions;

public:
    int m_rrdBusy;

private:
    CNavRrdInfo m_rrdCalculatedInfo;
    int m_rtCurrentDestinationAttributeIndexL1;
    char m_pad796[2668];
    CGNavAppRouteEventList m_rt2Route;
    char m_pad3468[376];
    CGNavAppRouteEventList m_rt2Ways;
    char m_pad3848[376];
    CNavPosition m_soPosPosition;
    CNavPositionAttributes m_soPosPositionAttributes;
    CNavLocation m_soPosPositionDescription;
    unsigned char m_wpDirectionToWaypoint;
    char m_pad4305[3];
    int m_wpDistanceToBaseline;
    char m_pad4312[24];
    CNavTrailMemoryUtilization m_wpTrailMemoryUtilization;
    int m_wpTrailOperatingMode;
    char m_pad4356[444];
    int m_rgRouteGuidanceStateState;
    int m_rgCurrentStreetState;
    int m_rgTurnToStreetState;
    int m_rgDistanceToNextManeuverState;
    int m_rgNextManeuverDescriptorState;
    int m_rgDistanceToNextDestinationState;
    char m_pad4824[16];
    int m_soPosPositionState;
    int m_soPosPositionDescriptionState;
    int m_rgTimeToNextDestinationState;
    int m_rgDirectionToNextDestinationState;
    char m_pad4856[8];
    int m_rgUnfulfilledRouteOptionsState;
    char m_pad4868[12];
    int m_rgLaneRecommendationState;
    char m_pad4884[44];
    int m_rgAirDistanceToNextDestinationState;
    int m_rtCurrentDestinationAttributeIndexL1State;
    char m_pad4936[4];
    CNavAttributeState m_rrdCalculatedInfoState;
    char m_pad4944[8];
    int m_rgSignpostDescriptionState;
    char m_pad4956[16];
    int m_soPosPositionAttributesState;
    char m_pad4976[8];
    CNavAttributeState m_wpTrailMemoryUtilizationState;
    CNavAttributeState m_wpTrailOperatingModeState;
    char m_pad4992[8];
    int m_wpDistanceToBaselineState;
    int m_wpDirectionToWaypointState;
    int m_rt2RouteState;
    int m_rt2WaysState;
    char m_pad5016[4];
    int m_rgRouteHandleState;
    int m_rgRouteCalculateStateState;
    int m_rgNextManeuverDescriptorExState;
    char m_pad5032[20];
    int m_rgEstimatedTravelTimeOfNextAnnouncementState;
    char m_pad5056[12];
    int m_rgTimeToNextDestinationExState;
    char m_pad5072[56];
    int m_soCurrentLDState;
    int m_soNextLDState;
    CNavAttributeState m_liTransformResultState;
    int m_soPreviousLDState;
    char m_pad5144[8];
    int m_preparedRouteState;
    char m_pad5156[12];
    int m_acAnswerState;
    char m_pad5172[16];
    int m_soCurrentSignPostState;
    int m_soNextSignPostState;
    int m_soPreviousSignPostState;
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
    char m_pad5296[88];
    CHBString m_acAnswer;
    char m_pad5388[52];
    CNavLocation m_liTransformResult;
    char m_pad5472[132];
    CNavRoute m_preparedRoute;
    char m_pad5740[936];
    CHBString m_speakableContent;
    char m_pad6680[16];
    CNavLocation m_soCurrentLD;
    CNavSignpost m_soCurrentSignPost;
    CNavLocation m_soNextLD;
    CNavSignpost m_soNextSignPost;
    CNavLocation m_soPreviousLD;
    CNavSignpost m_soPreviousSignPost;
    int m_wpTimestamp;
    int m_wpErrorCode;
};

#endif
