#ifndef CGNAVAPPCTRL_H
#define CGNAVAPPCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CNavNumberedLists.h"
#include "CNavRoute.h"
#include "CNavStringList.h"
#include "CSGNavProxies.h"

template <class T> class CGNavAppList {
public:
    const int &count() const { return m_count; }
    const T &at(int index) const;

private:
    int m_count;
};

template <class T> class CGNavAppPagedList {
public:
    const int &count() const { return m_count; }
    const T &at(int index) const;

private:
    int m_count;
    int m_4[19];

public:
    int m_hasNextPage;
    int m_hasPrevPage;
};

class CNavSignpost {
public:
    CHBString toString() const __asm__("FUN_083411ac");

private:
    int m_0[6];
};

class CGNavAppVicinity {
public:
    int m_0;
    CNavLocation m_currentLocation;
    CNavLocation m_previousLocation;
    CNavLocation m_nextLocation;
    CNavSignpost m_currentSignpost;
    CNavSignpost m_previousSignpost;
    CNavSignpost m_nextSignpost;
};

class CNavTitle;
class CNavManeuver;
class CNavLaneRecommendation;
class CNavIntersection;
class CNavCriterion;
class CNavRouteMemory;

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
    void setSO_VicinityDescription(const CGNavAppVicinity &vicinity) __asm__("FUN_08173848");

private:
    int m_0[1173];
};

class CGNavAppOnOffSM {
public:
    virtual void slot0();
    virtual void slot1();
    virtual int isReady();
};

class CGNavAppDMSM {
public:
    virtual void slot0();
    virtual void addLastDestination(const CNavLocationDetails &location, const CHBString &title, int isStored);
    virtual void slot2();
    virtual void slot3();
    virtual CNavLocation getStartPosition(int index);
    virtual void slot5();
    virtual void slot6();
    virtual void replaceLastDestination(const int &id, const CNavLocationDetails &location, const CHBString &title);
};

class CGNavAppRRSM {
public:
    virtual void slot0();
    virtual void addRoute(const CNavRoute &route, const CHBString &title, int isStored);
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void replaceRoute(const int &id, const CNavRoute &route, const CHBString &title);
};

class CGNavAppETC {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void setLanguage(int language, int speaker, unsigned char speakerId);
    virtual void setStartPosition(const CNavLocation &location);
};

class CGNavAppRG {
public:
    virtual void slot0();
    virtual void startGuidance(const CNavRoute &route, int addToRecentRoutes);
    virtual void startWaypointGuidance(const CNavRoute &route, int addToRecentRoutes);
    virtual void slot3();
    virtual void restartGuidance(int applyRouteOptions);
};

class CGNavAppRI {
public:
    virtual void slot0();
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
};

class CGNavAppLI {
public:
    virtual void slot0();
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
    virtual void slot0();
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
    virtual void slot0();
    virtual void slot1();
    virtual void updateVicinityDescription(const int &update, const int &interval, const int &requestSignpost, const int &optionFlags);
};

class CGNavAppBase {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void updateOptions(int changed);

private:
    int m_4[4];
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

const char *getLanguageName(int language) __asm__("FUN_08339a64");
const char *getPositionTypeName(int type) __asm__("FUN_0833a310");
const char *locationElementTypeText(int type) __asm__("FUN_08342ef0");

class CGNavAppCtrl : public CGNavAppBase {
public:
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

private:
    CGNavAppStub m_stub;
    CSGNavAppEventListenerBase m_listener;
    CSGNavAppProxy *m_nav;
    int m_4732[3];
    CGNavAppETC *m_etc;
    CGNavAppRRSM *m_recentRoutes;
    CGNavAppRG *m_routeGuidance;
    CGNavAppRI *m_routeInfo;
    CGNavAppLI *m_locationInput;
    CGNavAppPOI *m_poiInput;
    CGNavAppSO *m_speechOutput;
    int m_4772;
    CGNavAppDMSM *m_lastDestinations;
    int m_4780[4];
    CGNavAppOnOffSM *m_onOff;
    CGNavAppListOptions m_listOptions;
};

#endif
