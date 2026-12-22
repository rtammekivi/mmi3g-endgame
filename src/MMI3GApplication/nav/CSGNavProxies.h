#ifndef CSGNAVPROXIES_H
#define CSGNAVPROXIES_H

#include "CHBList.h"

#pragma interface
#include "CNavRoute.h"
#include "CSPHNavPresCtrl.h"

class CSPHNavTraceCtrl;
class CSGNavAppEventListener;
class CSGNavLiPoiEventListener;

class CNavValueListEntry {
public:
    const CHBString &getText() const { return *(const CHBString *)&m_text; }
    const int &isNavigable() const { return m_isNavigable; }
    const int &hasDetail() const { return m_hasDetail; }
    CHBString toString() const __asm__("FUN_0813faa0");

    char *m_text;
    int m_isNavigable;
    int m_hasDetail;
    char m_pad12[12];
    int m_criterion;
    int m_28[2];
    CNavGeoPos m_position;
};

class CNavValueListPage {
public:
    const CNavValueListEntry &operator[](int index) const __asm__("FUN_08132350");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[19];
};

class CNavValueList {
public:
    CNavValueList();
    CNavValueList(const CNavValueList &other);
    ~CNavValueList();
    CNavValueList &operator=(const CNavValueList &other) __asm__("FUN_08140ab4");
    const CNavValueListEntry &operator[](int index) const __asm__("FUN_081400d0");
    bool operator==(const CNavValueList &other) const __asm__("FUN_08141c04");
    CNavValueList &operator=(const CNavValueListPage &page) __asm__("FUN_08101974");
    void append(const CNavValueListEntry &entry) __asm__("FUN_08140a98");
    void insert(int index, int count, const CNavValueListEntry *entries) __asm__("FUN_0814092c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[19];

public:
    int m_hasNextPage;
    int m_hasPrevPage;
};

class CNavPoiReference {
public:
    CNavPoiReference &operator=(const CNavPoiReference &other) __asm__("FUN_08340678");

private:
    int m_data[2];
};

class CNavSpeakableList {
public:
    CNavSpeakableList &operator=(const CNavSpeakableList &other) __asm__("FUN_0816fe3c");

private:
    int m_data[29];
};

class CSGNavLiPoiRequest;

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
    int requestPOI_EnterByFilter(CSGNavListener *listener, const CNavLocation &location, const CNavLocation &filter) __asm__("FUN_081765b8");
    int requestPOI_EnterByReference(CSGNavListener *listener, const int &type, const CNavPoiReference &reference, const CNavLocation &location, const CNavLocation &filter) __asm__("FUN_08176494");
    int requestPOI_EnterByRadius(CSGNavListener *listener, int minimum, int maximum, const CNavLocation &location, int flags) __asm__("FUN_081766a8");
    int requestPOI_EnterByRoute(CSGNavListener *listener, const int &type, const CNavPoiReference &reference, int distance, const CNavLocation &filter) __asm__("FUN_0817672c");
    int requestPOI_RequestListRange(CSGNavListener *listener, int index, int count, int flags) __asm__("FUN_081768ec");
    int requestLI_SetInputMode(CSGNavListener *listener, const int &mode, const int &type, const CHBString &input, int criterion, int count, int offset, int flags) __asm__("FUN_081761f8");
    int requestLI_SetInputRange(CSGNavListener *listener, const int &range, const CHBString &input, int criterion, int count, int offset, int flags) __asm__("FUN_0817628c");
    int requestLD_Add(CSGNavListener *listener, const CNavLocationDetails &details, const CHBString &title) __asm__("FUN_08175714");
    int requestLD_Replace(CSGNavListener *listener, int id, const CNavLocationDetails &details, const CHBString &title) __asm__("FUN_081758cc");
    int requestLR_Add(CSGNavListener *listener, const CNavRoute &route, const CHBString &title) __asm__("FUN_08175954");
    int requestLR_Replace(CSGNavListener *listener, int id, const CNavRoute &route, const CHBString &title) __asm__("FUN_08175b10");
    int requestSO_Speak(CSGNavListener *listener, const CNavSpeakableList &texts) __asm__("FUN_08177cd4");
    void setMapSettings(const int &mode, const int &type, bool isActive) __asm__("FUN_08175cec");
    void setMapView(const int &mode, int x, int y, int width, int height, int scale, int flags) __asm__("FUN_08175d48");

    const CNavLocation &getLI_CurrentLD(int &state) const { state = m_liCurrentLDState; return m_liCurrentLD; }
    const CNavLocation &getPOI_CurrentLD(int &state) const { state = m_poiCurrentLDState; return m_poiCurrentLD; }
    int getPOI_Available(int &state) const { state = m_poiAvailableState; return m_poiAvailable; }
    const CNavValueList &getPOI_ValueList(int &state) const { state = m_poiValueListState; return m_poiValueList; }
    unsigned getPOI_ValueListCount(int &state) const { state = m_poiValueListCountState; return m_poiValueListCount; }
    const CNavLocationDetails &getLI_LocationDetails(int &state) const { state = m_liLocationDetailsState; return m_liLocationDetails; }
    const int &getPOI_Result() const { return m_poiResult; }
    const int &getLI_Result() const { return m_liResult; }
    const int &getLI_Result(int &state) const { state = m_liResultState; return m_liResult; }

    const int &getETC_IsOperable(int &state) const { state = m_etcIsOperableState; return m_etcIsOperable; }
    const CNavPosition &getSO_Position(int &state) const { state = m_soPositionState; return m_soPosition; }
    const CNavLocationDetails &getSO_VicinityDescription(int &state) const { state = m_soVicinityDescriptionState; return m_soVicinityDescription; }
    void requestSO_UpdateVicinityDescription(int active, int cycle, int distance, const int &flags) __asm__("FUN_0817726c");

private:
    CSGNavLiPoiRequest *createRequest(int kind) __asm__("FUN_081755c0");
    void track(unsigned attribute, int id, CSGNavListener *listener) __asm__("FUN_08094130");
    void send(CSGNavLiPoiRequest *request) __asm__("FUN_08093164");
    void begin(unsigned attribute, CSGNavListener *listener) { track(attribute, ++m_requestId, listener); }
    int finish(CSGNavLiPoiRequest *request);

    char m_pad0[16];
    int m_requestId;
    char m_pad20[156];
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

class CNavSegmentId;

class CNavTrailSegmentId {
public:
    CNavTrailSegmentId();
    CNavTrailSegmentId(const CNavTrailSegmentId &other);
    ~CNavTrailSegmentId();
    CNavTrailSegmentId &operator=(const CNavTrailSegmentId &other) __asm__("FUN_081b03bc");
    bool operator==(const CNavTrailSegmentId &other) const __asm__("FUN_081b029c");
    CHBString &toString(CHBString &text) const __asm__("FUN_081b060c");

private:
    int m_data[5];
};

class CNavTrail {
public:
    int m_0[3];
    CNavTrailSegmentId m_segmentId;
    int m_32[25];
    CNavGeoPos m_start;
    CNavGeoPos m_end;
};

class CNavTrailVector {
public:
    const CNavTrail &operator[](int index) const __asm__("FUN_08132548");
    int count() const { return m_count; }

private:
    int m_count;
};

class CNavRoadSegmentInfos;
class CNavIntersections;

class CSGNavAppProxy {
public:
    void cancelNotification(unsigned id, CSGNavAppEventListener *listener) __asm__("FUN_08105c64");
    int requestWP_StoreTrail(CSGNavAppEventListener *listener, const CNavSegmentId &segmentId, int start, int end, int flags) __asm__("FUN_08106c64");
    int requestWP_RemoveTrail(CSGNavAppEventListener *listener, const CNavSegmentId &segmentId) __asm__("FUN_08106d00");
    int requestWP_TrailVisibility(CSGNavAppEventListener *listener, const CNavSegmentId &segmentId, const int &visibility) __asm__("FUN_08106d68");
    const CNavTrailVector &getWP_TrailVector(int &state) const { state = m_wpTrailVectorState; return m_wpTrailVector; }
    const CNavSegmentId &getWP_SegmentId() const { return *(const CNavSegmentId *)m_wpSegmentId; }
    void requestNotification(unsigned id, CSGNavAppEventListener *listener) __asm__("FUN_08105c50");
    int requestETC_CountryAbbreviation(CSGNavAppEventListener *listener, const CHBString &country) __asm__("FUN_08105e70");
    int requestLI_ExpandZipCode(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_081060cc");
    int requestLI_GetAvailableSelectionCriteria(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_08106134");
    int requestLI_GetSpellerData(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_08106204");
    int requestLI_GetValueCount(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_08106310");
    int requestLI_GetValueList(CSGNavAppEventListener *listener, const CNavLocation &location, int direction, int offset, int isCountry, int flags, const CHBString &text, int count) __asm__("FUN_0810626c");
    int requestLI_GetDetails(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_0810619c");
    int requestLI_GetDetails(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_0810619c");
    int requestLI_GetLocationDescriptionTransform(CSGNavAppListener *listener, const CNavLocation &location) __asm__("FUN_08106378");
    int requestLI_GetLocationDescriptionTransform(CSGNavAppEventListener *listener, const CNavLocation &location) __asm__("FUN_08106378");
    int requestLI_GetSpeakableContent(CSGNavAppEventListener *listener, const CNavLocation &location, const CHBString &request) __asm__("FUN_08106ab8");
    int requestRG_RestartRouteGuidance(CSPHNavTraceCtrl *listener, const CNavRoute &route, int resume) __asm__("FUN_08106704");
    int requestRG_RestartRouteGuidance(CSGNavAppEventListener *listener, const CNavRoute &route, int resume) __asm__("FUN_08106704");
    void requestRG_StartRouteGuidance(const CNavRoute &route) __asm__("FUN_081067c8");
    void requestRRD_StartCalculation(const CNavRoute &route) __asm__("FUN_08106920");
    const CNavLocation &getLI_TransformResult(int &state) const { state = m_liTransformResultState; return m_liTransformResult; }
    const CNavValueListPage &getLI_Data(int &state) const { state = m_liDataState; return m_liData; }
    const int &getLI_HasNextPage(int &state) const { state = m_liHasNextPageState; return m_liHasNextPage; }
    const int &getLI_HasPrevPage(int &state) const { state = m_liHasPrevPageState; return m_liHasPrevPage; }
    const CHBString &getLI_ValidCharacters(int &state) const { state = m_liValidCharactersState; return m_liValidCharacters; }
    const CHBString &getLI_UniqueCharacters(int &state) const { state = m_liUniqueCharactersState; return m_liUniqueCharacters; }
    const int &getLI_IsFullMatch(int &state) const { state = m_liIsFullMatchState; return m_liIsFullMatch; }
    const CHBList<int> &getLI_SelectionCriteria(int &state) const { state = m_liSelectionCriteriaState; return m_liSelectionCriteria; }
    const int &getLI_IsNavigable(int &state) const { state = m_liIsNavigableState; return m_liIsNavigable; }
    const int &getLI_IsExtendableByStreet(int &state) const { state = m_liIsExtendableByStreetState; return m_liIsExtendableByStreet; }
    const int &getLI_IsExtendableByTown(int &state) const { state = m_liIsExtendableByTownState; return m_liIsExtendableByTown; }
    const unsigned &getLI_Count(int &state) const { state = m_liCountState; return m_liCount; }
    const CNavRrdInfo &getRRD_CalculatedInfo(int &state) const { state = m_rrdCalculatedInfoState; return m_rrdCalculatedInfo; }
    const CHBString &getETC_CountryAbbreviation(int &state) const { state = m_countryAbbreviationState; return m_countryAbbreviation; }
    const CNavTrailMemoryUtilization &getWP_TrailMemoryUtilization(int &state) const { state = m_wpTrailMemoryUtilizationState; return m_wpTrailMemoryUtilization; }
    const int &getWP_TrailOperatingMode(int &state) const { state = m_wpTrailOperatingModeState; return m_wpTrailOperatingMode; }
    const CHBString &getSpeakableContent(int &state) const { state = m_resultCodeState; return m_speakableContent; }
    const int &getAFA_RequestAudio(int &state) const { state = m_afaRequestAudioState; return m_afaRequestAudio; }
    const int &getAFA_Speaking(int &state) const { state = m_afaSpeakingState; return m_afaSpeaking; }
    const int &getDISK_DatabaseAccess(int &state) const { state = m_diskDatabaseAccessState; return m_diskDatabaseAccess; }
    const int &getETC_DemoModeState(int &state) const { state = m_etcDemoModeState; return m_etcDemoMode; }
    const int &getETC_MetricSystem(int &state) const { state = m_etcMetricSystemState; return m_etcMetricSystem; }
    const CNavRoadSegmentInfos &getRRD_JunctionSegments() const { return *(const CNavRoadSegmentInfos *)(m_pad792 + 1532); }
    const CNavRoadSegmentInfos &getRRD_CountrySegments() const { return *(const CNavRoadSegmentInfos *)(m_pad792 + 2672); }
    const CNavRoadSegmentInfos &getRRD_RoadSegments() const { return *(const CNavRoadSegmentInfos *)(m_pad792 + 3052); }
    const CNavIntersections &getRRD_Intersections() const { return *(const CNavIntersections *)(m_pad5868 + 408); }
    const int &getRRD_IsMoreAvailable() const { return *(const int *)(m_pad5868 + 788); }
    const int &getRG_RouteState() const { return m_428[67]; }
    const int &getETC_NavState() const { return m_etcNavState; }
    const int &getRG_DistanceToDestination() const { return m_rgDistanceToDestination; }
    const int &getETC_NavState(int &state) const { state = m_etcNavStateState; return m_etcNavState; }
    const int &getUsedOvergivenRoute(int &state) const { state = m_usedOvergivenRouteState; return m_usedOvergivenRoute; }
    const int &getLANG_CurrentLanguage(int &state) const { state = m_langCurrentLanguageState; return m_langCurrentLanguage; }
    const unsigned char &getLANG_CurrentSpeakerId(int &state) const { state = m_langCurrentSpeakerIdState; return m_langCurrentSpeakerId; }
    const int &getLANG_LoadStatus(int &state) const { state = m_langLoadStatusState; return m_langLoadStatus; }
    const int &getLANG_LoadProgress(int &state) const { state = m_langLoadProgressState; return m_langLoadProgress; }
    void setDemoMode(int isOn, int speed) __asm__("FUN_08105f38");
    void setMetricSystem(const int &metricSystem) __asm__("FUN_08105f78");
    void setSpeaker(const int &language, const int &type, unsigned char speakerId) __asm__("FUN_08106014");
    void muteADR(int isMuted) __asm__("FUN_08105d40");
    void requestAFA_Demute() __asm__("FUN_08105ce4");
    void requestAFA_Repeat() __asm__("FUN_08105d74");
    const int &getResultCode(int &state) const { state = m_resultCodeState; return m_resultCode; }
    const int &getWP_Timestamp(int &state) const { state = m_wpTimestampState; return m_wpTimestamp; }
    const int &getWP_ErrorCode(int &state) const { state = m_wpErrorCodeState; return m_wpErrorCode; }

private:
    int m_pad0[26];
    int m_afaRequestAudio;
    int m_afaSpeaking;
    int m_diskDatabaseAccess;
    int m_116[3];
    int m_etcDemoMode;
    int m_etcMetricSystem;
    int m_etcNavState;
    int m_140[54];
    int m_langCurrentLanguage;
    unsigned char m_langCurrentSpeakerId;
    int m_langLoadStatus;
    int m_langLoadProgress;
    int m_372[13];
    int m_rgDistanceToDestination;
    int m_428[81];

public:
    int m_rrdBusy;

private:
    CNavRrdInfo m_rrdCalculatedInfo;
    char m_pad792[3544];
    CNavTrailMemoryUtilization m_wpTrailMemoryUtilization;
    int m_wpTrailOperatingMode;
    CNavTrailVector m_wpTrailVector;
    int m_pad4360[116];
    int m_etcNavStateState;
    int m_4828;
    int m_afaSpeakingState;
    int m_afaRequestAudioState;
    int m_4840[5];
    int m_diskDatabaseAccessState;
    int m_4864;
    int m_etcMetricSystemState;
    int m_etcDemoModeState;
    int m_4876[10];
    int m_langCurrentLanguageState;
    int m_langLoadProgressState;
    int m_langLoadStatusState;
    int m_4928[3];
    CNavAttributeState m_rrdCalculatedInfoState;
    int m_4944[6];
    int m_langCurrentSpeakerIdState;
    int m_4972[2];
    CNavAttributeState m_wpTrailVectorState;
    CNavAttributeState m_wpTrailMemoryUtilizationState;
    CNavAttributeState m_wpTrailOperatingModeState;
    char m_pad4992[88];
    int m_liDataState;
    int m_liHasNextPageState;
    int m_liHasPrevPageState;
    int m_liValidCharactersState;
    int m_liUniqueCharactersState;
    int m_liIsFullMatchState;
    int m_liSelectionCriteriaState;
    int m_liIsNavigableState;
    int m_liIsExtendableByStreetState;
    CNavAttributeState m_liIsExtendableByTownState;
    int m_5120;
    int m_liCountState;
    int m_5128[2];
    CNavAttributeState m_liTransformResultState;
    char m_pad5140[44];
    int m_usedOvergivenRouteState;
    char m_pad5188[12];
    int m_countryAbbreviationState;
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
    int m_liIsNavigable;
    int m_liIsExtendableByStreet;
    int m_liIsExtendableByTown;
    CHBList<int> m_liSelectionCriteria;
    CHBString m_liValidCharacters;
    CHBString m_liUniqueCharacters;
    int m_liIsFullMatch;
    CNavValueListPage m_liData;
    int m_liHasNextPage;
    int m_liHasPrevPage;
    unsigned m_liCount;
    int m_5604[65];
    int m_usedOvergivenRoute;
    char m_pad5868[808];
    CHBString m_speakableContent;
    char m_pad6680[184];
    int m_wpTimestamp;
    int m_wpErrorCode;
    int m_wpSegmentId[4];
};

#endif
