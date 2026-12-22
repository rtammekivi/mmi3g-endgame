#ifndef CSPHNAVPRESCTRL_H
#define CSPHNAVPRESCTRL_H

#pragma interface
#include "CHBList.h"
#include "CNavRoute.h"

class CSGNavLiPoiProxy;
class CSGNavAppProxy;
class CHmiLocationDetails;
class CHmiRouteInfos;
class CHmiTraceInfo;
class CHmiTrailMemoryUtilization;
class CSGNavListener;
class CSGNavAppListener;

class CNavVehiclePosition {
public:
    void getPosition(CNavPosition &position) const __asm__("FUN_085cce28");

    int m_longitude;
    int m_latitude;
    int m_heading;
    int m_speed;
    int m_reliability;
};

class CSPHNavPresCtrl {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5();
    virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void updateCurrentStreet(const CHBString &street);
    virtual void slot19(); virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
    virtual void slot30();
    virtual void updateSoPosPosition(const CNavVehiclePosition &position);
    virtual void updateSoLocationDetails(const CHmiLocationDetails &details);
    virtual void updateSdsCallStatus(const int &status);
    virtual void slot34();
    virtual void updateRrdDistances(const CHBList<long> &distances);
    virtual void updateGpsHeight(int height);
    virtual void slot37();
    virtual void slot38(); virtual void slot39(); virtual void slot40();
    virtual void updateRmPersistentRoute(const CNavRouteRecord &record);
    virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45(); virtual void slot46();
    virtual void updateSoCountryAbbreviation(const CHBString &country);
    virtual void updateTrTrailMemoryUtilization(const CHmiTrailMemoryUtilization &utilization);
    virtual void updateTrTrailOperatingMode(const int &mode);
    virtual void updateTrTraceInfos(const CHBList<CHmiTraceInfo> &infos);
    virtual void updateRmRouteInfos(const CHBList<CHmiRouteInfos> &infos);
    virtual void slot52(); virtual void slot53();
    virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
    virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64(); virtual void slot65();
    virtual void slot66(); virtual void slot67(); virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
    virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75(); virtual void slot76(); virtual void slot77();
    virtual void slot78(); virtual void slot79(); virtual void slot80(); virtual void slot81(); virtual void slot82(); virtual void slot83();
    virtual void slot84();
    virtual void updateRrdAnchor(const CHBString &anchor, const int &valid);
    virtual void slot86(); virtual void slot87(); virtual void slot88(); virtual void slot89(); virtual void slot90(); virtual void slot91();
    virtual void slot92(); virtual void slot93(); virtual void slot94(); virtual void slot95(); virtual void slot96(); virtual void slot97();
    virtual void slot98(); virtual void slot99(); virtual void slot100(); virtual void slot101(); virtual void slot102(); virtual void slot103();
    virtual void slot104(); virtual void slot105(); virtual void slot106(); virtual void slot107(); virtual void slot108(); virtual void slot109();
    virtual void slot110(); virtual void slot111(); virtual void slot112(); virtual void slot113(); virtual void slot114(); virtual void slot115();
    virtual void slot116(); virtual void slot117(); virtual void slot118(); virtual void slot119(); virtual void slot120(); virtual void slot121();
    virtual void slot122(); virtual void slot123(); virtual void slot124(); virtual void slot125(); virtual void slot126(); virtual void slot127();
    virtual void slot128(); virtual void slot129(); virtual void slot130(); virtual void slot131(); virtual void slot132(); virtual void slot133();
    virtual void slot134(); virtual void slot135(); virtual void slot136(); virtual void slot137(); virtual void slot138(); virtual void slot139();
    virtual void slot140(); virtual void slot141(); virtual void slot142(); virtual void slot143(); virtual void slot144(); virtual void slot145();
    virtual void slot146(); virtual void slot147(); virtual void slot148(); virtual void slot149(); virtual void slot150(); virtual void slot151();
    virtual void slot152(); virtual void slot153(); virtual void slot154(); virtual void slot155(); virtual void slot156(); virtual void slot157();
    virtual void responseLiResult(const int &returnCode);
    virtual void slot159(); virtual void slot160(); virtual void slot161();
    virtual void responsePoiGetDetailsResult(const CHmiLocationDetails &result);
    virtual void slot163();
    virtual void responseSdsFileFromDBIDGetResult(const CHBString &fileName, const int &fileSize);
    virtual void responseSdsFileInfoResult(const CHBList<CHBString> &fileTypes, const CHBList<CHBString> &languages, const int &fileSize);
    virtual void responseSdsFileStatusResult(const CHBString &fileName, const int &fileStatus, const int &fileType, const int &sortOrder);
    virtual void responseSdsSetPoiModeResult();
    virtual void responseSdsSetDestinationResult(const CHBString &fileName, const int &destinationSet, const int &fileSize);
    virtual void responseSdsSetPoiAttributeResult(const int &itemCheck);
    virtual void updateGpsSatellites(const int &visible, const int &used);
    virtual void responseLiTransformResult(const CHmiLocationDetails &result);
    virtual void responseRmMakeRoutePersistentResult(const int &result);
    virtual void slot173(); virtual void slot174();
    virtual void responseSdsPoiShortcutSetResult(const int &result, const int &count);
    virtual void slot176(); virtual void slot177(); virtual void slot178();
    virtual void slot179(); virtual void slot180(); virtual void slot181(); virtual void slot182(); virtual void slot183(); virtual void slot184();
    virtual void slot185();
    virtual void responseRmRouteGetResult(const int &resultCode, const CNavRouteRecord &record);
    virtual void slot187();
    virtual void responseSdsNaviDestinationDataTypeGetResult(const int &type);
    virtual void slot189(); virtual void slot190(); virtual void slot191(); virtual void slot192(); virtual void slot193();
    virtual void responseSdsSpeakableContentResult(const int &result, const CHBString &fileName);
    virtual void responseSdsGetDestinationResult(const int &result, const int &status, const CHBString &type, const CHBString &value);

    CSGNavListener *navListener() { return (CSGNavListener *)m_navListener; }
    CSGNavLiPoiProxy *liPoiProxy() { return m_liPoiProxy; }
    CSGNavAppListener *navAppListener() { return (CSGNavAppListener *)m_navAppListener; }
    void updateUsedSatellites(int used, int previous) __asm__("FUN_0856fbd4");
    const CHBString &getCurrentStreet() const __asm__("FUN_08593674");
    void setPoiSearchState(int state, int active, int level, int valid, int final) __asm__("FUN_08578dec");
    void setPoiListActive(int active) __asm__("FUN_08578ae0");
    void resetPoiValueList() __asm__("FUN_085753ac");
    void responseLiPoiResult(int result, int final, const CHBString &name, int valid, const CNavLocation &origin,
                             const CNavLocation &detail, const CNavLocation &additional) __asm__("FUN_08577400");

private:
    char m_pad4[868];

public:
    CNavRouteRecord m_persistentRoute;

private:
    char m_pad1012[888];
    char m_navListener[16];
    char m_navAppListener[408];

public:
    CSGNavLiPoiProxy *m_liPoiProxy;
    CSGNavAppProxy *m_navAppProxy;
    CNavVehiclePosition m_vehiclePosition;
};

#endif
