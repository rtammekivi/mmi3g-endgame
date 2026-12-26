#ifndef CGNAVDEVCTRL_H
#define CGNAVDEVCTRL_H

#pragma interface

#include "CGNavDevEventBroker.h"
#include "CGNavDevRGSM.h"
#include "CGNavDevRequests.h"
#include "CGNavDevStateMachines.h"
#include "CGNavDevTypes.h"

class CGNavDevDirectionToWaypoint;
class CGNavDevDistanceToBaseline;
class CGNavDevPositionAttributes;
class CGNavDevPositionToManeuver;
class CGNavDevRouteDistance;
class CGNavDevTrackpointMode;
class CGNavDevTrailMemoryUtilization;

class CGNavDevManeuverDistance {
public:
    CGNavDevManeuverDistance();
    ~CGNavDevManeuverDistance();

    int m_isValid;
    int m_distance;
    int m_hasBarGraph;
    int m_barGraph;
};

class CGNavDevRerouteInformation {
public:
    CGNavDevRerouteInformation();
    explicit CGNavDevRerouteInformation(const CHBString &text);

private:
    int m_0[4];
};

class CGNavDevDistanceInformation {
public:
    CGNavDevDistanceInformation();
    CGNavDevDistanceInformation(int maneuverTime, int announcementTime, int distance, int unit);
    CGNavDevDistanceInformation(const CGNavDevDistanceInformation &other);

private:
    int m_0[4];
};

class CGNavDevObject {
public:
    CGNavDevObject();
    virtual ~CGNavDevObject();

private:
    int m_4[4];
};

class CGNavDevStub {
public:
    CGNavDevStub();
    virtual ~CGNavDevStub();
    void selectRequest(int requestHandle) __asm__("FUN_0806f7f0");
    int detachRequest() __asm__("FUN_0806fb00");
    const CNavPosition &position() const { return m_position; }
    void responseETC_CountryAbbreviationResult(const int &result, const CHBString &abbreviation) __asm__("FUN_08100428");
    void responseETC_CountrySetAbbreviationResult(const int &result, const CHBString &abbreviation) __asm__("FUN_08100374");
    void responseGDT_VisibilityResult(const int &result, const CGNavDevSegmentId &segmentId) __asm__("FUN_081000c4");
    void responseGDT_ImportResult(const int &result, const int &routeHandle, const CHBString &name) __asm__("FUN_08100178");
    void responseLI_GetSpellerDataResult(const int &result, const CHBString &validCharacters, const CHBString &uniqueCharacters, const int &isFullMatch) __asm__("FUN_080ffdc4");
    void responseLI_GetDetailsResult(const int &result, const CNavLocation &location) __asm__("FUN_080ffe9c");
    void responseLI_GetLocationDescriptionTransformResult(const int &result, const CNavLocation &location) __asm__("FUN_080ffc64");
    void responseLI_ExpandZipCodeResult(const int &result, const CNavLocation &location, const int &isNavigable, const int &isExtendableByStreet, const int &isExtendableByTown) __asm__("FUN_080fff50");
    void responseRG_GetXACIntersectionDescription(const int &result, const unsigned short &messageId, const CHBMemoryStream &description) __asm__("FUN_080ff848");
    void responseSDS_PrepareListFileResult(const int &result, const CHBString &fileName) __asm__("FUN_080ff794");
    void responseSO_GetVicinityDescriptionResult(const int &result, const CNavLocation &current, const CGNavDevSignpost &currentSignpost, const CNavLocation &next, const CGNavDevSignpost &nextSignpost, const CNavLocation &previous, const CGNavDevSignpost &previousSignpost) __asm__("FUN_080ff5e8");
    void responseWP_RecordingResult(const int &result, const int &timestamp, const int &error) __asm__("FUN_080ff530");
    void responseWP_Result(const int &result, const CGNavDevSegmentId &segmentId, const int &error) __asm__("FUN_080ff46c");
    void responseWP_Waypoint(const int &result, const CGNavDevWaypoint &waypoint, const int &error) __asm__("FUN_080ff3a8");
    void responseLI_GetPrepareRoute(const int &result, const CNavRoute &route) __asm__("FUN_080ffbb0");
    void responseLI_GetAvailableSelectionCriteriaResult(const int &result, const CGNavDevIntList &criteria) __asm__("FUN_08100710");
    void responseRT2_GetSegmentationResult(const int &result, const CGNavDevSegments &segments, const int &hasMoreElements) __asm__("FUN_08100b30");
    void responseRT_GetSpecialListResult(const int &result, const CGNavDevSegments &segments) __asm__("FUN_08100bf4");
    void responseLI_GetValueListResult(const int &result, const CGNavDevValues &values, const int &hasNextPage, const int &hasPreviousPage) __asm__("FUN_081019b4");
    void responseETC_getCriteriaTranslation(const int &result, const CGNavDevValues &values, const int &isComplete) __asm__("FUN_08101a88");
    void responseLI_TryBestMatchResult(const int &result, const unsigned char &id, const CNavLocation &location, const CGNavDevByteList &states) __asm__("FUN_08100608");
    void responseLI_TryBestMatchPlusResult(const int &result, const CGNavDevBestMatches &matches) __asm__("FUN_080ffafc");
    void setDISK_Request(const int &request) __asm__("FUN_081058e0");
    void setRG_LaneRecommendation(const CGNavDevLanes &lanes) __asm__("FUN_081052d4");
    void setLANG_AvailableLangSpeaker(const CGNavDevSpeakers &speakers) __asm__("FUN_08105a34");
    void setWP_TrailVector(const CGNavDevSegments &trails) __asm__("FUN_081045fc");
    void setRT_StreetSegmentList(const CGNavDevSegments &segments) __asm__("FUN_08104b7c");
    void setRT_StreetList(const CGNavDevSegments &segments) __asm__("FUN_08104bdc");
    void setRT_DestinationAttributeListL1(const CGNavDevSegments &segments) __asm__("FUN_08104c78");
    void setRT2_GuidedTours(const CGNavDevSegments &segments) __asm__("FUN_08104a5c");
    void setRT2_Previous(const CGNavDevSegments &segments) __asm__("FUN_081049fc");
    void setRT2_Blocks(const CGNavDevSegments &segments) __asm__("FUN_0810499c");
    void setRT2_Ways(const CGNavDevSegments &segments) __asm__("FUN_0810493c");
    void setRT2_Route(const CGNavDevSegments &segments) __asm__("FUN_08104abc");
    CGNavDevSegments &ways() { return m_ways; }

private:
    int m_4[962];
    CGNavDevSegments m_ways;
    CNavPosition m_position;
    int m_f1c[209];
};

class CGNavDevConfiguration;

class CGNavDevNotifications {
public:
    explicit CGNavDevNotifications(CGNavDevCtrl *controller);
    int enable(unsigned short functionId) __asm__("FUN_08da070c");
    int disable(unsigned short functionId) __asm__("FUN_08da0798");
    void cancel(int request) __asm__("FUN_08da08d8");
    void setMetricSystem(int metricSystem) __asm__("FUN_08da0824");
    int sendCommand(unsigned short &handle, const CHBString &command) __asm__("FUN_08da0a1c");
    void releaseListFile(const CHBString &fileName) __asm__("FUN_08da098c");
    void translateList(const CGNavDevTextList &texts, const CHBString &from, const CHBString &to, const CHBString &options) __asm__("FUN_08da0a9c");
    int getDetail(const CNavTripStart &location) __asm__("FUN_08da0d78");
    void getListInfo(const CNavTripStart &location, const CHBString &infoId, const CHBString &options) __asm__("FUN_08da0c2c");
    void prepareListFile(const CNavTripStart &location, const CHBString &path) __asm__("FUN_08da0cdc");

private:
    int m_0[1];
};

class CGNavDevCtrl : public CGNavDevObject, public CGNavDevStub {
public:
    explicit CGNavDevCtrl(CGNavDevConfiguration *configuration);
    virtual ~CGNavDevCtrl();
    virtual void requestAFA_Abort() __asm__("FUN_08d81aa0");
    virtual void requestAFA_Repeat() __asm__("FUN_08d81b34");
    virtual void requestAFA_Mute(const int &isOn) __asm__("FUN_08d81a04");
    virtual void requestAFA_AudioChannelAcknowledge(const int &isApproved) __asm__("FUN_08d81968");
    virtual void requestAFA_TriggerVoiceOutput(const CHBString &announcement, const unsigned short &priority) __asm__("FUN_08d818c0");
    virtual void requestAFA_TriggerVoiceOutputEx(const unsigned short &requestHandle, const unsigned short &command, const CHBString &utterance) __asm__("FUN_08d81804");
    virtual void requestDISK_CancelRequest() __asm__("FUN_08d81770");
    virtual void requestETC_CountryAbbreviation(const CHBString &country) __asm__("FUN_08d81698");
    virtual void requestETC_CountrySetAbbreviation(const CHBString &country) __asm__("FUN_08d815c0");
    virtual void requestETC_SetDemoMode(const int &isOn, const int &useSpeechOutput) __asm__("FUN_08d81518");
    virtual void requestETC_SetMetricSystem(const int &metricSystem) __asm__("FUN_08d81470");
    virtual void requestETC_getCriteriaTranslation(const CGNavDevIntList &criteria, const int &isSorted) __asm__("FUN_08d81f10");
    virtual void requestETC_SetACLineCommand(const CHBString &command) __asm__("FUN_08d813bc");
    virtual void requestETC_TriggerCommand(const unsigned short &command, const unsigned short &parameter, const CHBString &text) __asm__("FUN_08d812f8");
    virtual void requestGDT_Delete(const CGNavDevIntList &handles) __asm__("FUN_08d821b8");
    virtual void requestGDT_Visibility(const CGNavDevSegmentId &segmentId, const int &visibility) __asm__("FUN_08d81214");
    virtual void requestGDT_Import() __asm__("FUN_08d81158");
    virtual void requestLANG_LoadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId) __asm__("FUN_08d810a0");
    virtual void requestLI_CheckLastLocationDescriptor(const CNavLocation &location) __asm__("FUN_08d80fe0");
    virtual void requestLI_ExpandZipCode(const CNavLocation &location) __asm__("FUN_08d82744");
    virtual void requestLI_GetValueList(const CNavLocation &location, const int &nextPage, const int &sortOrder, const int &additionalInfo, const int &matchForReduction, const CHBString &details, const int &maximum) __asm__("FUN_08d83e60");
    virtual void requestLI_GetValueCount(const CNavLocation &location) __asm__("FUN_08d80f08");
    virtual void requestLI_GetSpellerData(const CNavLocation &location) __asm__("FUN_08d80df4");
    virtual void requestLI_GetAvailableSelectionCriteria(const CNavLocation &location) __asm__("FUN_08d820c8");
    virtual void requestLI_GetDetails(const CNavLocation &location) __asm__("FUN_08d82654");
    virtual void requestLI_GetLocationDescriptionTransform(const CNavLocation &location) __asm__("FUN_08d82564");
    virtual void requestLI_GetPrepareRoute(const CNavRoute &route) __asm__("FUN_08d81d38");
    virtual void requestLI_TryBestMatch(const CNavLocation &location, const unsigned char &id) __asm__("FUN_08d82434");
    virtual void requestLI_TryBestMatchPlus(const int &maximumHits, const int &startIndex, const int &count, const unsigned char &options, const unsigned char &method, const int &resultOptions, const CNavLocation &location) __asm__("FUN_08d822b4");
    virtual void requestRG_Calculate(const CNavRoute &route, const int &isExclusive, const unsigned short &options) __asm__("FUN_08d80d24");
    virtual void requestRG_ChangeRouteOptions(const int &routeHandle, const unsigned char &destination, const CHBString &node, const CNavRouteOption &options) __asm__("FUN_08d80c30");
    virtual void requestRG_StartRouteGuidance(const CNavRoute &route) __asm__("FUN_08d809a0");
    virtual void requestRG_StartGuidance(const int &routeHandle) __asm__("FUN_08d80b94");
    virtual void requestRG_RemoveWay(const int &routeHandle) __asm__("FUN_08d80af8");
    virtual void requestRG_RemoveAllWays(const int &routeHandle) __asm__("FUN_08d80a5c");
    virtual void requestRG_StopRouteGuidance() __asm__("FUN_08d8090c");
    virtual void requestRG_RestartRouteGuidance(const int &routeHandle) __asm__("FUN_08d80870");
    virtual void requestRG_RestartRouteGuidanceAfterReboot(const CNavRoute &route, const int &routeHandle) __asm__("FUN_08d807a4");
    virtual void requestRG_SetStartPosition(const CNavLocation &location) __asm__("FUN_08d806e8");
    virtual void requestRG_ClearStartPosition() __asm__("FUN_08d80654");
    virtual void requestRG_BlockRouteAhead(const int &length) __asm__("FUN_08d805bc");
    virtual void requestRG_BlockRouteSegments(const CGRouteSegment &from, const CGRouteSegment &to, const int &flags) __asm__("FUN_08d804cc");
    virtual void requestRG_ClearBlockRouteAhead() __asm__("FUN_08d8043c");
    virtual void requestRG_ClearBlockRouteSegment(const CGRouteSegment &segment) __asm__("FUN_08d80380");
    virtual void requestRG_GetXACIntersectionDescription(const int &messageId, const int &command, const int &type, const int &flags, const CNavGeoPos &corner1, const CNavGeoPos &corner2, const CNavGeoPos &corner3, const CNavGeoPos &corner4) __asm__("FUN_08d801cc");
    virtual void requestRT_GetStreetSegmentList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance) __asm__("FUN_08d7ffa4");
    virtual void requestRT_GetSpecialList(const CGRouteSegment &segment, const int &maximumSegments, const int &maximumDistance) __asm__("FUN_08d82978");
    virtual void requestRT2_GetSegmentation(const CGRouteSegment &segment, const int &type, const int &maximumSegments, const int &maximumDistance, const int &options) __asm__("FUN_08d8283c");
    virtual void requestRRD_StartCalculation(const CNavRoute &route) __asm__("FUN_08d80110");
    virtual void requestRRD_StopCalculation() __asm__("FUN_08d8007c");
    virtual void requestSDS_GetListInfo(const CNavLocation &location, const CHBString &infoId, const CHBString &options) __asm__("FUN_08d82a78");
    virtual void requestSDS_PrepareListFile(const CNavLocation &location, const CHBString &path) __asm__("FUN_08d7feb8");
    virtual void requestSDS_ReleaseListFile(const CHBString &fileName) __asm__("FUN_08d7fe14");
    virtual void requestSDS_TranslateList(const CGNavDevTextList &texts, const CHBString &from, const CHBString &to, const CHBString &options) __asm__("FUN_08d82dc0");
    virtual void requestSO_GetVicinityDescription(const CNavLocation &location, const int &useSignpost, const int &options) __asm__("FUN_08d82eec");
    virtual void requestWP_StartRecording(const int &mode) __asm__("FUN_08d7fd5c");
    virtual void requestWP_StopRecording() __asm__("FUN_08d7fcb4");
    virtual void requestWP_StoreTrail(const CGNavDevSegmentId &segmentId, const int &minimumTime, const int &maximumTime, const unsigned short &maximumNumber) __asm__("FUN_08d7fbbc");
    virtual void requestWP_SetTrailMetaInfo(const CGNavDevSegmentId &segmentId, const CHBMemoryStream &metaInfo) __asm__("FUN_08d7faa4");
    virtual void requestWP_RemoveTrail(const CGNavDevSegmentId &segmentId) __asm__("FUN_08d7f9d8");
    virtual void requestWP_RemoveAllTrails() __asm__("FUN_08d7f91c");
    virtual void requestWP_TrailVisibility(const CGNavDevSegmentId &segmentId, const int &visibility) __asm__("FUN_08d7f828");
    virtual void requestWP_CreateWaypoint() __asm__("FUN_08d7f76c");
    virtual void requestWP_ClearRecordingMemory() __asm__("FUN_08d7f6d8");
    virtual void requestWP_TrackpointSetOperatingMode(const int &mode, const int &parameter1, const int &parameter2) __asm__("FUN_08d7f618");
    virtual void enqueueCommand(CGNavDevCommand &command, int queue) __asm__("FUN_08d7f4c0");
    virtual void clearCommandQueues() __asm__("FUN_08d7f53c");
    virtual void setLI_GetValueListStatus(const CGNavDevValueListStatus &status) __asm__("FUN_08d7c0d4");
    virtual void setRG_RouteGuidanceState(const int &state) __asm__("FUN_08d7c168");
    virtual void setRG_RouteCalculateState(const int &state) __asm__("FUN_08d7c1dc");
    virtual void setRG_CurrentStreet(const CHBString &street) __asm__("FUN_08d7c2b8");
    virtual void setRG_TurnToStreet(const CHBString &street) __asm__("FUN_08d7c330");
    virtual void setRG_DistanceToNextManeuver(const CGNavDevManeuverDistance &distance) __asm__("FUN_08d7c3a8");
    virtual void setRG_NextManeuverDescriptor(const CGManeuverDescriptor &maneuver) __asm__("FUN_08d7c43c");
    virtual void setRG_NextManeuverDescriptorEx(const CGManeuverDescriptor &maneuver) __asm__("FUN_08d7c4d0");
    virtual void setRG_NextManeuverIcon(const CHBMemoryStream &icon) __asm__("FUN_08d7c5d8");
    virtual void setRG_ManeuverDescriptionList(const CHBMemoryStream &maneuvers) __asm__("FUN_08d7c564");
    virtual void setRG_DistanceToNextDestination(int distance) __asm__("FUN_08d7c64c");
    virtual void setRG_AirDistanceToNextDestination(int distance) __asm__("FUN_08d7c6c0");
    virtual void setRG_TimeToNextDestination(int time) __asm__("FUN_08d7c734");
    virtual void setRG_TimeToNextDestinationEx(int time) __asm__("FUN_08d7c7a8");
    virtual void setRG_DirectionToNextDestination(int direction) __asm__("FUN_08d7c81c");
    virtual void setRG_BlockActive(int isActive) __asm__("FUN_08d7c890");
    virtual void setRG_UnfulfilledRouteOptions(const CNavRouteOption &options) __asm__("FUN_08d7c904");
    virtual void setRG_LaneRecommendation(const CGNavDevLanes &lanes) __asm__("FUN_08d83068");
    virtual void setRG_ManeuverAnnouncement(const CHBMemoryStream &announcement) __asm__("FUN_08d7c998");
    virtual void setRG_ISZPositionToManeuver(const CGNavDevPositionToManeuver &position) __asm__("FUN_08d7ca0c");
    virtual void setRG_SignpostDescription(const CGNavDevSignpost &signpost) __asm__("FUN_08d7caa0");
    virtual void setRG_RerouteInformation(const CGNavDevRerouteInformation &information) __asm__("FUN_08d7cb34");
    virtual void setRRD_Active(int isActive) __asm__("FUN_08d7cc50");
    virtual void setRRD_CalculatedInfo(const CGNavDevRouteDistance &distance) __asm__("FUN_08d7ccc4");
    virtual void setETC_DemoModeState(const int &state) __asm__("FUN_08d7cd58");
    virtual void setETC_NavState(const int &state) __asm__("FUN_08d7cdcc");
    virtual void setETC_MetricSystem(const int &metricSystem) __asm__("FUN_08d7ce40");
    virtual void setETC_TestCommand(const int &command) __asm__("FUN_08d7cec0");
    virtual void setETC_TestStartPosition(const CNavLocation &location) __asm__("FUN_08d7cf34");
    virtual void setETC_TestRoute(const CNavRoute &route) __asm__("FUN_08d7cfc8");
    virtual void setDISK_DatabaseAccess(int isBusy) __asm__("FUN_08d7d05c");
    virtual void setDISK_Error(const int &error) __asm__("FUN_08d7d0d0");
    virtual void setDISK_Request(const int &request) __asm__("FUN_08d7d144");
    virtual void setDISK_InsertStatus(const int &status) __asm__("FUN_08d7d1e0");
    virtual void setAFA_Muted(int isMuted) __asm__("FUN_08d7d254");
    virtual void setAFA_Speaking(int isSpeaking) __asm__("FUN_08d7d2c8");
    virtual void setAFA_RequestAudio(int isRequested) __asm__("FUN_08d7d33c");
    virtual void setSO_PosPosition(const CNavPosition &position) __asm__("FUN_08d7d3b0");
    virtual void setSO_PosPositionDescription(const CNavLocation &location) __asm__("FUN_08d7d444");
    virtual void setSO_PosPositionAttributes(const CGNavDevPositionAttributes &attributes) __asm__("FUN_08d7d4d8");
    virtual void setLANG_CurrentLanguage(const int &language) __asm__("FUN_08d7d56c");
    virtual void setLANG_LoadStatus(const int &status) __asm__("FUN_08d7d5e0");
    virtual void setLANG_AvailableLangSpeaker(const CGNavDevSpeakers &speakers) __asm__("FUN_08d83158");
    virtual void setVER_VersionIds(const CGNavDevVersionIds &ids) __asm__("FUN_08d7d728");
    virtual void responseAFA_TriggerVoiceOutputExResult(const int &result, const unsigned short &requestHandle) __asm__("FUN_08d7e338");
    virtual void responseLI_CheckLastLocationDescriptorResult(const int &state) __asm__("FUN_08d7e750");
    virtual void responseLI_ExpandZipCodeResult(const int &result, const CNavLocation &location, const int &isNavigable, const int &isExtendableByStreet, const int &isExtendableByTown) __asm__("FUN_08d7ea88");
    virtual void responseLI_GetPrepareRoute(const int &result, const CNavRoute &route) __asm__("FUN_08d81bc8");
    virtual void responseLI_TryBestMatchResult(const int &result, const unsigned char &id, const CNavLocation &location, const CGNavDevByteList &states) __asm__("FUN_08d840f4");
    virtual void responseLI_TryBestMatchPlusResult(const int &result, const CGNavDevBestMatches &matches) __asm__("FUN_08d841f8");
    virtual void responseETC_getCriteriaTranslation(const int &result, const CGNavDevValues &values, const int &isComplete) __asm__("FUN_08d83fdc");
    virtual void responseETC_SetACLineCommandResult(const CHBString &answer) __asm__("FUN_08d7e504");
    virtual void responseETC_TriggerCommandResult(const unsigned short &result) __asm__("FUN_08d7e57c");
    virtual void responseGDT_DeleteResult(const int &result, const CGNavDevTextList &texts) __asm__("FUN_08d82d04");
    virtual void responseGDT_VisibilityResult(const int &result, const CGNavDevSegmentId &segmentId) __asm__("FUN_08d7e5f4");
    virtual void responseGDT_ImportResult(const int &result, const int &routeHandle, const CHBString &name) __asm__("FUN_08d7e6a4");
    virtual void responseRG_ChangeRouteOptionsResult(const int &result, const int &routeHandle) __asm__("FUN_08d7eb68");
    virtual void responseRG_GetXACIntersectionDescription(const int &result, const unsigned short &messageId, const CHBMemoryStream &description) __asm__("FUN_08d7ecc8");
    virtual void responseRT_GetSpecialListResult(const int &result, const CGNavDevSegments &segments) __asm__("FUN_08d833e0");
    virtual void responseRT2_GetSegmentationResult(const int &result, const CGNavDevSegments &segments, int hasMoreElements, int requestHandle) __asm__("FUN_08d832f0");
    virtual void setRT_DestinationAttributeListL1(const CGNavDevSegments &segments) __asm__("FUN_08d83658");
    virtual void setRT_CurrentDestinationAttributeIndexL1(const int &index) __asm__("FUN_08d7e080");
    virtual void setRT_CurrentDestinationDistanceL1(const int &distance) __asm__("FUN_08d7e0f4");
    virtual void setRT_StreetList(const CGNavDevSegments &segments) __asm__("FUN_08d83588");
    virtual void setRT_CurrentStreetIndex(const int &index) __asm__("FUN_08d7e168");
    virtual void setRT_CurrentStreetDistance(const int &distance) __asm__("FUN_08d7e1dc");
    virtual void setRT_StreetSegmentList(const CGNavDevSegments &segments) __asm__("FUN_08d834b8");
    virtual void setRT_CurrentStreetSegmentIndex(const int &index) __asm__("FUN_08d7e250");
    virtual void setRT_CurrentStreetSegmentDistance(const int &distance) __asm__("FUN_08d7e2c4");
    virtual void setRT2_Route(const CGNavDevSegments &segments) __asm__("FUN_08d83c18");
    virtual void setRT2_Ways(const CGNavDevSegments &segments) __asm__("FUN_08d83adc");
    virtual void setRT2_Blocks(const CGNavDevSegments &segments) __asm__("FUN_08d839a0");
    virtual void setRT2_Previous(const CGNavDevSegments &segments) __asm__("FUN_08d83864");
    virtual void setRT2_GuidedTours(const CGNavDevSegments &segments) __asm__("FUN_08d83728");
    virtual void responseSDS_GetListInfoResult(const int &result, const CGNavDevTextList &texts) __asm__("FUN_08d82c3c");
    virtual void responseSDS_PrepareListFileResult(const int &result, const CHBString &fileName) __asm__("FUN_08d7ed58");
    virtual void responseSDS_ReleaseListFileResult(const int &result) __asm__("FUN_08d7ede8");
    virtual void responseSDS_TranslateListResult(const int &result, const CGNavDevTextList &texts) __asm__("FUN_08d82b74");
    virtual void responseWP_RecordingResult(const int &result, const int &timestamp, const int &error) __asm__("FUN_08d7efc4");
    virtual void responseWP_Result(const int &result, const CGNavDevSegmentId &segmentId, const int &error) __asm__("FUN_08d7f06c");
    virtual void responseWP_Waypoint(const int &result, const CGNavDevWaypoint &waypoint, const int &error) __asm__("FUN_08d7f134");
    virtual void setWP_TrailVector(const CGNavDevSegments &trails) __asm__("FUN_08d8322c");
    virtual void setWP_TrailMemoryUtilization(const CGNavDevTrailMemoryUtilization &utilization) __asm__("FUN_08d7f1fc");
    virtual void setWP_TrailOperatingMode(const int &mode) __asm__("FUN_08d7f290");
    virtual void setWP_DistanceToBaseline(const CGNavDevDistanceToBaseline &distance) __asm__("FUN_08d7f310");
    virtual void setWP_DirectionToWaypoint(const CGNavDevDirectionToWaypoint &direction) __asm__("FUN_08d7f3a4");
    virtual void setWP_TrackpointMode(const CGNavDevTrackpointMode &mode) __asm__("FUN_08d7f438");
    CGNavDevDevice &device() { return m_device; }
    const int &isConnected() const { return m_isConnected; }
    CGNavDevNotifications &notifications() { return m_notifications; }
    int isReady() const __asm__("FUN_08d7f5dc");
    void responseETC_CountryAbbreviationResult(const int &result, const CHBString &abbreviation, int requestHandle) __asm__("FUN_08d7e3b8");
    void responseETC_CountrySetAbbreviationResult(const int &result, const CHBString &abbreviation, int requestHandle) __asm__("FUN_08d7e458");
    void setLI_ValueListHandle(const int &requestHandle) __asm__("FUN_08d7c060");
    void responseLI_GetValueCountResult(const int &result, const int &count, int requestHandle) __asm__("FUN_08d7e7b8");
    void responseLI_GetSpellerDataResult(const int &result, const CHBString &validCharacters, const CHBString &uniqueCharacters, const int &isFullMatch, int requestHandle) __asm__("FUN_08d7e848");
    void responseLI_GetDetailsResult(const int &result, const CNavLocation &location, int requestHandle) __asm__("FUN_08d7e90c");
    void responseLI_GetLocationDescriptionTransformResult(const int &result, const CNavLocation &location, int requestHandle) __asm__("FUN_08d7e9c4");
    void setRG_CurrentRouteHandle(const int &routeHandle) __asm__("FUN_08d7c244");
    void setRG_DistanceInformation(const CGNavDevDistanceInformation &information) __asm__("FUN_08d7cbbc");
    void setLANG_CurrentSpeaker(const unsigned char &speaker) __asm__("FUN_08d7d6b0");
    void setLANG_LoadProgress(const int &progress) __asm__("FUN_08d7d648");
    void responseRG_BlockRouteAccepted(int isAccepted) __asm__("FUN_08d7ebe4");
    void responseRG_RestartRouteGuidanceAfterRebootResult(const int &result, int useRoute) __asm__("FUN_08d7ec4c");
    void responseSO_GetVicinityDescriptionResult(const int &result, const CNavLocation &current, const CGNavDevSignpost &currentSignpost, const CNavLocation &next, const CGNavDevSignpost &nextSignpost, const CNavLocation &previous, const CGNavDevSignpost &previousSignpost, const int &requestHandle) __asm__("FUN_08d7ee5c");
    void responseLI_GetAvailableSelectionCriteriaResult(const int &result, const CGNavDevIntList &criteria, int requestHandle) __asm__("FUN_08d81fd8");
    void responseLI_GetValueListResult(const int &result, const CGNavDevValues &values, const int &hasNextPage, const int &hasPreviousPage, int requestHandle) __asm__("FUN_08d83d48");

private:
    CGNavDevVersionIds m_versionIds;
    CGNavDevMonitor m_monitor;
    int m_isConnected;
    CGNavDevDevice m_device;
    CGNavDevNotifications m_notifications;
    CGNavDevEventBroker m_broker;
    CGNavDevConfiguration *m_configuration;
    CGNavDevOnOff *m_onOff;
    CGNavDevRGSM *m_routeGuidance;
    CGNavDevLI *m_locationInput;
    CGNavDevAFA *m_audio;
    CGNavDevETC *m_control;
    CGNavDevSO *m_speechOutput;
    CGNavDevRT *m_routeTree;
    CGNavDevCommandQueue *m_commandQueue;
    CGNavDevCommandQueue *m_slowCommandQueue;
    CGNavDevCommandQueue *m_spellerQueue;
    CGNavDevCommandQueue *m_routeTreeQueue;
    CGNavDevZip *m_zipCodeExpander;
    CGNavDevDISK *m_disk;
    CGNavDevSDS *m_speech;
    CGNavDevLANG *m_language;
    CGNavDevPrepareRoute *m_prepareRoute;
    CGNavDevLastDescriptor *m_lastDescriptor;
    CGNavDevRRD *m_roadDistance;
    CGNavDevIntersection *m_intersection;
    CGNavDevWP *m_waypoints;
};

#endif
