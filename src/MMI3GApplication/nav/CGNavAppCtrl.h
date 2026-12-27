#ifndef CGNAVAPPCTRL_H
#define CGNAVAPPCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CNavNumberedLists.h"
#include "CNavRoute.h"
#include "CNavStringList.h"
#include "CSGNavProxies.h"

class CGNavAppTitle {
public:
    CHBString toString() const __asm__("FUN_0833a4f8");
};

class CGNavAppTitleList {
public:
    const int &count() const { return m_count; }
    const CGNavAppTitle &at(int index) const __asm__("FUN_081311ac");

private:
    int m_count;
};

class CGNavAppCriterionList {
public:
    const int &count() const { return m_count; }
    const int &at(int index) const __asm__("FUN_080d3950");

private:
    int m_count;
};

class CGNavAppValue {
public:
    CHBString toString() const __asm__("FUN_0833cb38");
};

class CGNavAppValueList {
public:
    const int &count() const { return m_count; }
    const CGNavAppValue &at(int index) const __asm__("FUN_08132350");
    int size() const { return m_count; }
    int hasNextPage() const { return m_hasNextPage; }
    int hasPrevPage() const { return m_hasPrevPage; }

private:
    int m_count;
    int m_4[19];
    int m_hasNextPage;
    int m_hasPrevPage;
};

class CGNavAppManeuver {
public:
    CHBString toString() const __asm__("FUN_0833639c");
};

class CGNavAppManeuverList {
public:
    const int &count() const { return m_count; }
    const CGNavAppManeuver &at(int index) const __asm__("FUN_081329d0");

private:
    int m_count;
};

class CGNavAppCalculationStates {
public:
    const int &at(int index) const __asm__("FUN_08132b20");
    int &at(int index) __asm__("FUN_0813cdb4");
    const int &count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CGNavAppRoute {
public:
    explicit CGNavAppRoute(const CNavRoute &route);
    ~CGNavAppRoute();
    CGNavAppRoute &operator=(const CGNavAppRoute &other) __asm__("FUN_0813d7d8");
    const int &handle() const { return m_routeHandle; }
    int isCalculated(int leg) const __asm__("FUN_08335df0");
    int hasFailed() const __asm__("FUN_08335e7c");
    void setCalculationState(int leg, int state) __asm__("FUN_08335d88");
    void setCalculationInfo(int leg, const CGNavAppRouteEvent &info) __asm__("FUN_08335db4");

    int m_routeHandle;
    CGNavAppCalculationStates m_states;
    CNavRoute m_route;
    CGNavAppRouteEventList m_infos;

private:
    int m_160[94];
};

class CGNavAppRouteList {
public:
    CGNavAppRouteList();
    CGNavAppRouteList(const CGNavAppRouteList &other);
    ~CGNavAppRouteList();
    const int &count() const { return m_count; }
    int size() const { return m_count; }
    const CGNavAppRoute &at(int index) const __asm__("FUN_08132ae4");
    CGNavAppRoute &at(int index) __asm__("FUN_0813be04");
    void append(const CGNavAppRoute &route) __asm__("FUN_0813e6a8");
    void remove(int first, int last) __asm__("FUN_0813e938");

private:
    int m_count;
    int m_capacity;
    CGNavAppRoute *m_items;
    int m_12[134];
};

class CGNavAppPoiSegmentList {
public:
    const int &count() const { return m_count; }

private:
    int m_count;
};

class CGNavAppPoiData {
    int m_0[17];

public:
    int m_roadDistance;
    int m_72;
    int m_arrivalTime;
};

class CGNavAppPoiPosition {
public:
    CGNavAppPoiPosition();
    void getPoi(CNavLocationDetails &poi) const __asm__("FUN_083354bc");

    int m_0;
    int m_airDistance;
    const CGNavAppPoiData *m_data;
    int m_segment;
    int m_16;
};

class CGNavAppPoiReader {
public:
    CGNavAppPoiReader(const CGNavAppPoiSegmentList &segments);
    bool next(CGNavAppPoiPosition &position) __asm__("FUN_083355d8");

private:
    int m_0[3];
};

class CGNavAppVicinity {
public:
    CGNavAppVicinity();
    ~CGNavAppVicinity();

    int m_0;
    CNavLocation m_currentLocation;
    CNavLocation m_previousLocation;
    CNavLocation m_nextLocation;
    CNavSignpost m_currentSignpost;
    CNavSignpost m_previousSignpost;
    CNavSignpost m_nextSignpost;
};

template <class T>
class CGNavAppAttribute {
public:
    const T &get() const { return m_value; }
    T &value() { return m_value; }

private:
    T m_value;
};

class CGNavAppStub {
public:
    void sendError(int request) __asm__("FUN_0816e074");
    void sendRIC_Result(const int &requestId, const int &resultCode, const int &routeIndex, const int &routeHandle) __asm__("FUN_0816efb4");
    void sendETC_CreateMemoryPointResult(const int &resultCode, const CNavLocationDetails &location) __asm__("FUN_0816f514");
    void sendDM_Result(const int &requestId, const int &resultCode, const int &id) __asm__("FUN_0816f5c8");
    void sendDM_RecentRoutes_GetResult(const int &resultCode, const CNavRoute &route) __asm__("FUN_0816f680");
    void sendDM_LastDestinations_GetResult(const int &resultCode, const CNavLocationDetails &location) __asm__("FUN_0816f734");
    void sendPOI_GetDetailsResult(const int &resultCode, const CNavLocationDetails &location) __asm__("FUN_0816f274");
    void sendDM_LastDestinations_GetAllResult(const int &resultCode, const CNavNumberedDestinations &destinations) __asm__("FUN_0816fe7c");
    void sendDM_RecentRoutes_GetAllResult(const int &resultCode, const CNavNumberedRoutes &routes) __asm__("FUN_0817000c");
    void setSO_VicinityDescription(const CGNavAppVicinity &vicinity) __asm__("FUN_08173848");
    void setRG_RoadnameList(const CGNavAppRouteEventList &list) __asm__("FUN_08173d2c");
    void setRG_MotorwayExitList(const CGNavAppRouteEventList &list) __asm__("FUN_081740d4");
    void setRG_ManeuverList(const CGNavAppManeuverList &list) __asm__("FUN_08174134");
    void setRG_MajorRoadList(const CGNavAppRouteEventList &list) __asm__("FUN_08174194");
    void setRG_LaneRecommendation(const CGNavAppLaneList &list) __asm__("FUN_081741f4");
    void setRG_IntersectionList(const CGNavAppRouteEventList &list) __asm__("FUN_0817432c");
    void setRIC_Routes(const CGNavAppRouteList &routes) __asm__("FUN_081753f0");
    void setRG_POIOnRouteList(const CGNavAppPoiSegmentList &segments) __asm__("FUN_08173dec");
    void setPOI_ValueList(const CGNavAppValueList &list) __asm__("FUN_081744e8");
    void setLI_SP_ValueList(const CGNavAppValueList &list) __asm__("FUN_08174a9c");
    void setLI_AvailableSelectionCriteria(const CGNavAppCriterionList &list) __asm__("FUN_0817500c");
    void setDM_RecentRoutes_List(const CGNavAppTitleList &list) __asm__("FUN_0817527c");
    void setDM_LastDestinations_List(const CGNavAppTitleList &list) __asm__("FUN_081752dc");

private:
    int m_0[354];

public:
    CGNavAppAttribute<int> m_rgIsActive;

private:
    int m_1420[349];

public:
    CGNavAppAttribute<CNavRoute> m_rgCurrentRoute;

private:
    int m_2952[110];

public:
    CGNavAppAttribute<CNavLocationDetails> m_riLocation;
    CGNavAppAttribute<CNavRouteOption> m_riRouteOptions;
    CGNavAppAttribute<int> m_ricActiveLeg;
    CGNavAppAttribute<int> m_ricCurrentRouteIndex;
    CGNavAppAttribute<int> m_ricStatus;
    CGNavAppAttribute<CGNavAppRouteList> m_ricRoutes;

private:
    int m_4064[157];
};

class CGNavAppOnOffSM {
public:
    virtual void processEvent(int event);
    virtual void slot1();
    virtual int isReady();
};

class CGNavAppDMSM {
public:
    virtual void processEvent(int event);
    virtual void addLastDestination(const CNavLocationDetails &location, const CHBString &title, int isStored);
    virtual void slot2();
    virtual void slot3();
    virtual CNavLocation getStartPosition(int index);
    virtual void slot5();
    virtual void slot6();
    virtual void replaceLastDestination(const int &id, const CNavLocationDetails &location, const CHBString &title);
    virtual void replaceAll(const CNavNumberedDestinations &destinations);
};

class CGNavAppRRSM {
public:
    CGNavAppRRSM();
    virtual void processEvent(int event);
    virtual void addRoute(const CNavRoute &route, const CHBString &title, int isStored);
    virtual int isEnabled();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void replaceRoute(const int &id, const CNavRoute &route, const CHBString &title);
    virtual void replaceAll(const CNavNumberedRoutes &routes);
};

class CGNavAppETC {
public:
    virtual void processEvent(int event);
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void setLanguage(int language, int speaker, unsigned char speakerId);
    virtual void setStartPosition(const CNavLocation &location);
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual const CNavRouteOption &getDefaultRouteOptions();
};

class CGNavAppRG {
public:
    virtual void processEvent(int event);
    virtual void startGuidance(const CNavRoute &route, int addToRecentRoutes);
    virtual void startWaypointGuidance(const CNavRoute &route, int addToRecentRoutes);
    virtual void startCalculatedGuidance(const CNavRoute &route, int routeHandle, int addToRecentRoutes);
    virtual void restartGuidance(int applyRouteOptions);
    virtual void slot5();
    virtual int isGuidanceActive();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual const CNavRoute &getCurrentRoute();
    virtual void slot13();
    virtual void slot14();
    virtual void suspendGuidance();
};

class CGNavAppRI {
public:
    virtual void processEvent(int event);
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void setLocation(const CNavLocationDetails &location, const int &isDefaultRouteOptionsSet);
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void addRoute(const CNavRoute &route);
    virtual void alterRouteOptions(const CNavRouteOption &options);
    virtual void slot13();
    virtual void calculateRoute(const CNavRoute &route);
    virtual void slot15();
    virtual void removeRoute(int index);
    virtual void slot17();
    virtual void cleanUp();
};

class CGNavAppLI {
public:
    virtual void processEvent(int event);
    virtual void slot1();
    virtual void restoreState(const CNavLocation &state);
    virtual void setCurrentLD(const CNavLocation &location, const int &updateValidDestination, const int &updateSelectionCriteria);
    virtual void startSpeller(const int &criterion, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled);
    virtual void startMultiCriteriaSpeller(const int &criterion1, const int &criterion2, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled, const int &mode);
    virtual void addCharacter(const CHBString &character);
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void setInput(const CHBString &input, int autoSelectInput);
    virtual void requestValueList(const CHBString &anchor, int nextPage, int jumpToTopOfList);
};

class CGNavAppPOI {
public:
    virtual void processEvent(int event);
    virtual void slot1();
    virtual void enterByGeoIndex(const int &position, const CNavGeoPos &coordinates, const CNavLocation &location, const CNavLocation &category);
    virtual void enterByLD(const CNavLocation &location, const CNavLocation &category);
    virtual void enterByName(const CNavLocation &location, const CNavLocation &category);
    virtual void slot5();
    virtual void enterByRoute(const int &length, const int &corridor, const CNavLocation &category, const int &isGeoIndexEnabled);
    virtual void enterBySurrounding(const CNavGeoPos &coordinates, const int &position, const int &radius, const CNavLocation &category);
    virtual void slot8();
    virtual void slot9();
    virtual void restoreState(const CNavLocation &state);
    virtual void addCharacter(const CHBString &character);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void selectListItem(int index, int refine);
    virtual void setInput(const CHBString &input, int autoSelectInput, int refine);
    virtual void requestValueList(const CHBString &anchor, int nextPage, int jumpToTopOfList);
    virtual void requestValueListByIndex(int index, int nextPage, int jumpToTopOfList);
    virtual void setSortOrder(int sortOrder);
};

class CGNavAppSO {
public:
    virtual void processEvent(int event);
    virtual void slot1();
    virtual void updateVicinityDescription(const int &update, const int &interval, const int &requestSignpost, const int &optionFlags);
};

class CNavCtrlEvent;

class CGNavAppEventClient {
public:
    virtual void processEvent(int event);
};

class CGNavAppEventClientList {
public:
    int count() const { return m_count; }
    CGNavAppEventClient *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
    int m_4[3];
};

class CGNavAppInterface {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void processEvent(const CNavCtrlEvent &event);
    virtual int slot3();
    virtual void updateOptions(int changed);
    virtual void requestADR_Abort();
    virtual void requestADR_Repeat();
    virtual void requestADR_SetMode();
    virtual void setADR_Mode();
    virtual void requestDBG_SetETC_IsOperable();
    virtual void requestDBG_SetStartPosition(const int &index);
    virtual void requestDM_LastDestinations_Add(const CNavLocationDetails &location, const CHBString &title);
    virtual void requestDM_LastDestinations_Delete();
    virtual void requestDM_LastDestinations_DeleteAll();
    virtual void requestDM_LastDestinations_Get();
    virtual void requestDM_LastDestinations_GetAll();
    virtual void sendDM_LastDestinations_GetResult(const int &resultCode, const CNavLocationDetails &location);
    virtual void requestDM_LastDestinations_Replace(const int &id, const CNavLocationDetails &location, const CHBString &title);
    virtual void requestDM_LastDestinations_ReplaceAll(const CNavNumberedDestinations &destinations);
    virtual void sendDM_LastDestinations_GetAllResult(const int &resultCode, const CNavNumberedDestinations &destinations);
    virtual void setDM_LastDestinations_List(const CGNavAppTitleList &list);
    virtual void requestDM_RecentRoutes_Add(const CNavRoute &route, const CHBString &title);
    virtual void requestDM_RecentRoutes_Delete();
    virtual void requestDM_RecentRoutes_DeleteAll();
    virtual void requestDM_RecentRoutes_Get();
    virtual void requestDM_RecentRoutes_GetAll();
    virtual void sendDM_RecentRoutes_GetAllResult(const int &resultCode, const CNavNumberedRoutes &routes);
    virtual void sendDM_RecentRoutes_GetResult(const int &resultCode, const CNavRoute &route);
    virtual void requestDM_RecentRoutes_Replace(const int &id, const CNavRoute &route, const CHBString &title);
    virtual void requestDM_RecentRoutes_ReplaceAll();
    virtual void setDM_RecentRoutes_List(const CGNavAppTitleList &list);
    virtual void sendDM_Result(const int &requestId, const int &resultCode, const int &id);
    virtual void requestETC_CreateMemoryPoint();
    virtual void requestETC_SetDefaultRouteOptions();
    virtual void requestETC_SetDemoMode();
    virtual void requestETC_SendACLineCommand(const CHBString &command);
    virtual void sendETC_CreateMemoryPointResult(const int &resultCode, const CNavLocationDetails &location);
    virtual void sendETC_SendACLineCommandResult(const CHBString &answer);
    virtual void requestETC_SetLanguage(const int &language, const int &speaker, const unsigned char &speakerId);
    virtual void requestETC_MetricSystem();
    virtual void requestETC_SetStartPosition(const CNavLocation &location);
    virtual void requestETC_SetListOptions(const int &listType, const int &enable, const int &minSegments, const int &maxSegments, const int &minDistance, const int &maxDistance, const int &shrinkList);
    virtual void setETC_DefaultRouteOptions(const CNavRouteOption &options);
    virtual void setETC_MetricSystem();
    virtual void setETC_Language();
    virtual void setETC_Language_LoadStatus();
    virtual void requestLI_GetState();
    virtual void sendLI_GetStateResult();
    virtual void requestLI_RestoreState(const CNavLocation &state);
    virtual void requestLI_SetCurrentLD(const CNavLocation &location, const int &updateValidDestination, const int &updateSelectionCriteria);
    virtual void requestLI_StartSpeller(const int &criterion, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled);
    virtual void requestLI_SP_AddCharacter(const CHBString &character);
    virtual void requestLI_SP_CancelSpeller();
    virtual void requestLI_SP_DeleteAllCharacters();
    virtual void requestLI_SP_UndoCharacter();
    virtual void requestLI_SP_SelectInput();
    virtual void requestLI_SP_SelectListItem();
    virtual void requestLI_SP_SetInput(const CHBString &input, const int &autoSelectInput);
    virtual void requestLI_SP_RequestValueList(const CHBString &anchor, const int &nextPage, const int &jumpToTopOfList);
    virtual void requestLI_StartMultiCriteriaSpeller(const int &criterion1, const int &criterion2, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled);
    virtual void slot60();
    virtual void setLI_AvailableSelectionCriteria(const CGNavAppCriterionList &list);
    virtual void setLI_IsBusy();
    virtual void setLI_CurrentLD();
    virtual void setLI_IsStreetNameFirstAvailable();
    virtual void setLI_IsStreetNameInCityAvailable();
    virtual void setLI_IsValidDestination();
    virtual void setLI_IsZipCodeStreetListAvailable();
    virtual void setLI_IsZipCodeTownListAvailable();
    virtual void setLI_IsRefinementRequired();
    virtual void setLI_SP_IsActive();
    virtual void setLI_SP_CurrentInput();
    virtual void setLI_SP_CurrentSelectioCriterion();
    virtual void setLI_SP_IsFullMatch();
    virtual void setLI_SP_HouseNumberRange();
    virtual void setLI_SP_MultiCriteria_Criterion1();
    virtual void setLI_SP_MultiCriteria_Criterion2();
    virtual void setLI_SP_MultiCriteria_IsActive();
    virtual void setLI_SP_MultiCriteria_IsAmbiguous();
    virtual void setLI_SP_IsUndoAvailable();
    virtual void setLI_SP_ValueList(const CGNavAppValueList &list);
    virtual void setLI_SP_ValidCharacters();
    virtual void setLI_SP_ValueListCount();
    virtual void requestOnOff_ConfirmDisclaimer();
    virtual void requestOnOff_ResumeGuidance();
    virtual void setOnOff_PendingRoute();
    virtual void requestPOI_AddCharacter(const CHBString &character);
    virtual void requestPOI_Enter();
    virtual void requestPOI_EnterByLD(const CNavLocation &location, const CNavLocation &category);
    virtual void requestPOI_EnterByGeoIndex(const int &position, const CNavGeoPos &coordinates, const CNavLocation &location, const CNavLocation &category);
    virtual void requestPOI_EnterByName(const CNavLocation &location, const CNavLocation &category);
    virtual void requestPOI_EnterByPhonenumber();
    virtual void requestPOI_EnterByRoute(const int &length, const int &corridor, const CNavLocation &category, const int &isGeoIndexEnabled);
    virtual void requestPOI_EnterBySurrounding(const int &position, const CNavGeoPos &coordinates, const int &radius, const CNavLocation &category);
    virtual void requestPOI_SelectInput();
    virtual void requestPOI_SelectListItem(const int &index, const int &refine);
    virtual void requestPOI_SetInput(const CHBString &input, const int &autoSelectInput, const int &refine);
    virtual void requestPOI_SetSortOrder(const int &sortOrder);
    virtual void requestPOI_DeleteAllCharacters();
    virtual void requestPOI_UndoCharacter();
    virtual void requestPOI_RequestValueList(const CHBString &anchor, const int &nextPage, const int &jumpToTopOfList);
    virtual void requestPOI_RequestValueListByIndex(const int &index, const int &nextPage, const int &jumpToTopOfList);
    virtual void requestPOI_GetState();
    virtual void sendPOI_GetStateResult();
    virtual void requestPOI_RestoreState(const CNavLocation &state);
    virtual void requestPOI_GetDetails();
    virtual void sendPOI_GetDetailsResult(const int &resultCode, const CNavLocationDetails &location);
    virtual void sendPOI_Result(const int &requestId, const int &resultCode);
    virtual void setPOI_IsBusy(int isBusy);
    virtual void setPOI_CurrentInput(const CHBString &input);
    virtual void setPOI_CurrentLD();
    virtual void setPOI_CurrentSelectioCriterion(const int &criterion);
    virtual void setPOI_DetailLD();
    virtual void setPOI_IsActive();
    virtual void setPOI_IsFullMatch(int isFullMatch);
    virtual void setPOI_IsSpellable(int isSpellable);
    virtual void setPOI_IsUndoAvailable(int isUndoAvailable);
    virtual void setPOI_IsValidDestination(int isValidDestination);
    virtual void setPOI_Location();
    virtual void setPOI_Mode();
    virtual void setPOI_ValidCharacters(const CHBString &characters);
    virtual void setPOI_ValueList(const CGNavAppValueList &list);
    virtual void setPOI_ValueListCount(int count);
    virtual void requestRG_Detour_Set();
    virtual void requestRG_Detour_Remove();
    virtual void requestRG_SetRouteOptions();
    virtual void requestRG_Start(const CNavRoute &route);
    virtual void requestRG_Stop();
    virtual void requestRG_Restart();
    virtual void requestRG_WP_Start(const CNavRoute &route);
    virtual void setRG_CurrentRoute(const CNavRoute &route);
    virtual void setRG_CurrentStreet(const CHBString &street);
    virtual void setRG_CurrentStreetSignPost(const CNavSignpost &signpost);
    virtual void setRG_IntersectionList(const CGNavAppRouteEventList &list);
    virtual void setRG_EstimatedTravelTimeOfNextAnnouncement(const CNavAnnouncementTime &value);
    virtual void setRG_LaneRecommendation(const CGNavAppLaneList &list);
    virtual void setRG_MajorRoadList(const CGNavAppRouteEventList &list);
    virtual void setRG_ManeuverList(const CGNavAppManeuverList &list);
    virtual void setRG_MotorwayExitList(const CGNavAppRouteEventList &list);
    virtual void setRG_NextManeuver_Distance(const CNavManeuverDistance &value);
    virtual void setRG_NextManeuver_Descriptor(const CNavManeuverDescriptor &value);
    virtual void setRG_NextManeuver_DescriptorEx(const CNavManeuverDescriptorEx &value);
    virtual void setRG_POIOnRouteList(const CGNavAppPoiSegmentList &segments);
    virtual void setRG_RemainingRoute(const CNavRoute &route);
    virtual void setRG_RoadnameList(const CGNavAppRouteEventList &list);
    virtual void setRG_SignpostDescription(const CNavSignpost &value);
    virtual void setRG_TurnToStreet(const CHBString &value);
    virtual void setRG_UnfulfilledRouteOptions(const CNavRouteOption &value);
    virtual void setRG_WP_Directon(const unsigned char &value);
    virtual void setRG_WP_DistanceToBaseline(const int &value);
    virtual void requestRI_AddStopover();
    virtual void requestRI_ReplaceStopover();
    virtual void requestRI_RemoveStopover();
    virtual void requestRI_SetLocation(const CNavLocationDetails &location, const int &isDefaultRouteOptionsSet);
    virtual void requestRI_SetRouteOptions();
    virtual void requestRI_StartGuidance();
    virtual void sendRI_Result(const int &requestId, const int &resultCode);
    virtual void setRI_Location(const CNavLocationDetails &location);
    virtual void setRI_RouteOptions(const CNavRouteOption &options);
    virtual void setRIC_Status(const int &status);
    virtual void setRIC_Routes(const CGNavAppRouteList &routes);
    virtual void requestRIC_Abort();
    virtual void requestRIC_AddAlternativeRoute();
    virtual void requestRIC_AddRoute(const CNavRoute &route);
    virtual void requestRIC_AlterRouteOptions(const CNavRouteOption &options);
    virtual void requestRIC_Calculate();
    virtual void requestRIC_CalculateRoute(const CNavRoute &route);
    virtual void requestRIC_CalculateStopover();
    virtual void requestRIC_StartGuidance();
    virtual void requestRIC_RemoveRoute(const int &index);
    virtual void sendRIC_Result(const int &requestId, const int &resultCode, const int &routeIndex, const int &routeHandle);
    virtual void setSO_PosPostion(const CNavPosition &position);
    virtual void setSO_PosPostionAttributes(const CNavPositionAttributes &attributes);
    virtual void setSO_PosPostionDescription(const CNavLocation &description);
    virtual void setSO_VicinityDescription(const CGNavAppVicinity &vicinity);

private:
    int m_4[4];
};

class CGNavAppDMSM;
class CGNavAppRG;
class CGNavAppETC;
class CGNavAppRRSM;
class CGNavAppRI;
class CGNavAppPersistence;
class CGNavAppImpl : public CGNavAppInterface {
public:
    CSGNavAppProxy *getNav() const __asm__("FUN_08135edc");
    CGNavAppDMSM *getLastDestinations() const __asm__("FUN_0813acec");
    CGNavAppRG *getRouteGuidance() const __asm__("FUN_0813ad00");
    CGNavAppETC *getETC() const __asm__("FUN_0813ad14");
    int isRouteCalculationAvailable() const __asm__("FUN_08129334");
    void setRIC_ActiveLeg(const int &leg) __asm__("FUN_0812f00c");
    void setRIC_CurrentRouteIndex(const int &index) __asm__("FUN_0812f074");
    void setRG_NumberOfReachedDestinations(const unsigned &count) __asm__("FUN_0812e624");
    void setRG_IsActive(const int &isActive) __asm__("FUN_0812e18c");
    const CGNavAppStub &getStub() const { return m_stub; }
    CGNavAppStub &getStub() { return m_stub; }
    CGNavAppRRSM *getRecentRoutes() const __asm__("FUN_081370d4");
    CGNavAppRI *getRouteInfo() const __asm__("FUN_081370e8");
    void setRG_AirDistanceToNextDestination(const int &value) __asm__("FUN_0812e25c");
    void setRG_DirectionToNextDestination(const unsigned char &value) __asm__("FUN_0812e2c4");
    void setRG_DistanceToNextDestination(const int &value) __asm__("FUN_0812e330");
    void setRG_TimeToNextDestination(const int &value) __asm__("FUN_0812e398");
    void setRG_TimeToNextDestinationEx(const int &value) __asm__("FUN_0812e400");
    void setPOI_SortOrder(const int &sortOrder) __asm__("FUN_0812dae8");
    void setRG_WP_IsActive(const int &isActive) __asm__("FUN_0812e954");
    void setRG_IsStopped(const int &isStopped) __asm__("FUN_0812e1f4");
    CGNavAppPersistence *getPersistence() const __asm__("FUN_081370c0");

    CGNavAppStub m_stub;
};

struct CSGNavAppEventListenerBase {
    int m_0[4];
};

struct CGNavAppListOptions {
    int m_listType;
    int m_enable;
    int m_minSegments;
    int m_maxSegments;
    int m_minDistance;
    int m_maxDistance;
    int m_shrinkList;
};

const char *getCalculationStateName(int state) __asm__("FUN_08335c9c");
const char *getLanguageName(int language) __asm__("FUN_08339a64");
const char *getPositionTypeName(int type) __asm__("FUN_0833a310");
const char *locationElementTypeText(int type) __asm__("FUN_08342ef0");

class CGNavAppCtrl : public CGNavAppImpl {
public:
    void setRG_POIOnRouteList(const CGNavAppPoiSegmentList &segments) __asm__("FUN_0812fcd0");
    virtual void processEvent(const CNavCtrlEvent &event) __asm__("FUN_0812936c");
    virtual void updateOptions(int changed) __asm__("FUN_08132e70");
    void requestDM_LastDestinations_Add(const CNavLocationDetails &location, const CHBString &title) __asm__("FUN_08129844");
    void requestDM_LastDestinations_Replace(const int &id, const CNavLocationDetails &location, const CHBString &title) __asm__("FUN_08129cb4");
    void sendDM_LastDestinations_GetResult(const int &resultCode, const CNavLocationDetails &location) __asm__("FUN_08129c14");
    void sendDM_Result(const int &requestId, const int &resultCode, const int &id) __asm__("FUN_0812a098");
    void requestETC_SendACLineCommand(const CHBString &command) __asm__("FUN_0812a36c");
    void sendETC_CreateMemoryPointResult(const int &resultCode, const CNavLocationDetails &location) __asm__("FUN_0812a3ec");
    void requestETC_SetLanguage(const int &language, const int &speaker, const unsigned char &speakerId) __asm__("FUN_0812a504");
    void requestETC_SetStartPosition(const CNavLocation &location) __asm__("FUN_0812a624");
    void requestETC_SetListOptions(const int &listType, const int &enable, const int &minSegments, const int &maxSegments, const int &minDistance, const int &maxDistance, const int &shrinkList) __asm__("FUN_0812a6b8");
    void requestDBG_SetStartPosition(const int &index) __asm__("FUN_0812fe6c");
    void requestLI_RestoreState(const CNavLocation &state) __asm__("FUN_0812ac6c");
    void requestLI_SetCurrentLD(const CNavLocation &location, const int &updateValidDestination, const int &updateSelectionCriteria) __asm__("FUN_0812ad1c");
    void requestLI_StartSpeller(const int &criterion, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled) __asm__("FUN_0812ae2c");
    void requestLI_SP_AddCharacter(const CHBString &character) __asm__("FUN_0812af54");
    void requestLI_SP_SetInput(const CHBString &input, const int &autoSelectInput) __asm__("FUN_0812b380");
    void requestLI_SP_RequestValueList(const CHBString &anchor, const int &nextPage, const int &jumpToTopOfList) __asm__("FUN_0812b444");
    void requestLI_StartMultiCriteriaSpeller(const int &criterion1, const int &criterion2, const CHBString &initialInput, const int &removeZip, const int &removeTown, const int &removeStreet, const int &isAmbiguousListEnabled) __asm__("FUN_0812b520");
    void requestPOI_RestoreState(const CNavLocation &state) __asm__("FUN_0812c38c");
    void sendPOI_GetDetailsResult(const int &resultCode, const CNavLocationDetails &location) __asm__("FUN_0812c4f0");
    void requestPOI_AddCharacter(const CHBString &character) __asm__("FUN_0812c590");
    void requestPOI_SelectListItem(const int &index, const int &refine) __asm__("FUN_0812c860");
    void requestPOI_SetInput(const CHBString &input, const int &autoSelectInput, const int &refine) __asm__("FUN_0812c924");
    void requestPOI_SetSortOrder(const int &sortOrder) __asm__("FUN_0812ca04");
    void requestPOI_RequestValueList(const CHBString &anchor, const int &nextPage, const int &jumpToTopOfList) __asm__("FUN_0812cac0");
    void requestPOI_RequestValueListByIndex(const int &index, const int &nextPage, const int &jumpToTopOfList) __asm__("FUN_0812cba0");
    void requestPOI_EnterByLD(const CNavLocation &location, const CNavLocation &category) __asm__("FUN_0812cd64");
    void requestPOI_EnterByGeoIndex(const int &position, const CNavGeoPos &coordinates, const CNavLocation &location, const CNavLocation &category) __asm__("FUN_0812ce8c");
    void requestPOI_EnterByName(const CNavLocation &location, const CNavLocation &category) __asm__("FUN_0812d008");
    void requestPOI_EnterByRoute(const int &length, const int &corridor, const CNavLocation &category, const int &isGeoIndexEnabled) __asm__("FUN_0812d218");
    void requestPOI_EnterBySurrounding(const int &position, const CNavGeoPos &coordinates, const int &radius, const CNavLocation &category) __asm__("FUN_0812d320");
    void requestRG_Restart() __asm__("FUN_0812de60");
    void requestRI_SetLocation(const CNavLocationDetails &location, const int &isDefaultRouteOptionsSet) __asm__("FUN_0812ebe4");
    void requestRIC_AddRoute(const CNavRoute &route) __asm__("FUN_0812f2cc");
    void requestRIC_AlterRouteOptions(const CNavRouteOption &options) __asm__("FUN_0812f3a0");
    void requestRIC_CalculateRoute(const CNavRoute &route) __asm__("FUN_0812f524");
    void requestRIC_RemoveRoute(const int &index) __asm__("FUN_0812f724");
    void sendRIC_Result(const int &requestId, const int &resultCode, const int &routeIndex, const int &routeHandle) __asm__("FUN_0812f79c");
    void requestSO_UpdateVicinityDescription(const int &update, const int &interval, const int &requestSignpost, const int &optionFlags) __asm__("FUN_0812fb98");
    void setSO_VicinityDescription(const CGNavAppVicinity &vicinity) __asm__("FUN_0812f9f8");
    void setDM_RecentRoutes_List(const CGNavAppTitleList &list) __asm__("FUN_081311f0");
    void setDM_LastDestinations_List(const CGNavAppTitleList &list) __asm__("FUN_081312b4");
    void setLI_AvailableSelectionCriteria(const CGNavAppCriterionList &list) __asm__("FUN_0813228c");
    void setPOI_ValueList(const CGNavAppValueList &list) __asm__("FUN_08132394");
    void setLI_SP_ValueList(const CGNavAppValueList &list) __asm__("FUN_08132474");
    void setRG_RoadnameList(const CGNavAppRouteEventList &list) __asm__("FUN_08132590");
    void setRG_MotorwayExitList(const CGNavAppRouteEventList &list) __asm__("FUN_0813266c");
    void setRG_MajorRoadList(const CGNavAppRouteEventList &list) __asm__("FUN_08132748");
    void setRG_IntersectionList(const CGNavAppRouteEventList &list) __asm__("FUN_08132824");
    void setRG_ManeuverList(const CGNavAppManeuverList &list) __asm__("FUN_08132a14");
    void setRG_LaneRecommendation(const CGNavAppLaneList &list) __asm__("FUN_08132900");
    void sendDM_LastDestinations_GetAllResult(const int &resultCode, const CNavNumberedDestinations &destinations) __asm__("FUN_081313b0");
    void requestDM_LastDestinations_ReplaceAll(const CNavNumberedDestinations &destinations) __asm__("FUN_081314ac");
    void requestRG_WP_Start(const CNavRoute &route) __asm__("FUN_081317a0");
    void requestRG_Start(const CNavRoute &route) __asm__("FUN_081318c0");
    void requestDM_RecentRoutes_Replace(const int &id, const CNavRoute &route, const CHBString &title) __asm__("FUN_08131b04");
    void requestDM_RecentRoutes_Add(const CNavRoute &route, const CHBString &title) __asm__("FUN_08131d88");
    void sendDM_RecentRoutes_GetResult(const int &resultCode, const CNavRoute &route) __asm__("FUN_08131c80");
    void sendDM_RecentRoutes_GetAllResult(const int &resultCode, const CNavNumberedRoutes &routes) __asm__("FUN_08131f68");
    void requestDM_RecentRoutes_ReplaceAll(const CNavNumberedRoutes &routes) __asm__("FUN_081320e0");
    void setRIC_Routes(const CGNavAppRouteList &routes) __asm__("FUN_08132b60");

private:
    CSGNavAppEventListenerBase m_listener;
    CSGNavAppProxy *m_nav;
    CGNavAppOnOffSM *m_device;
    int m_isRT2;
    CGNavAppEventClient *m_persistence;
    CGNavAppETC *m_etc;
    CGNavAppRRSM *m_recentRoutes;
    CGNavAppRG *m_routeGuidance;
    CGNavAppRI *m_routeInfo;
    CGNavAppLI *m_locationInput;
    CGNavAppPOI *m_poiInput;
    CGNavAppSO *m_speechOutput;
    CGNavAppEventClient *m_client;
    CGNavAppDMSM *m_lastDestinations;
    CGNavAppEventClientList m_clients;
    CGNavAppOnOffSM *m_onOff;
    CGNavAppListOptions m_listOptions;
};

#endif
