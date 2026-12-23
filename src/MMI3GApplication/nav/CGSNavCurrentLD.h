#ifndef CGSNAVCURRENTLD_H
#define CGSNAVCURRENTLD_H

#pragma interface
#include "CGSNavEntryData.h"
#include "CGSNavLocationFilters.h"

class CSGNavLiPoiEventListener;

class CGSNavTownDetailLocation : public CNavLocation {
public:
    CGSNavTownDetailLocation(const CNavLocation &location);
};

class CGSNavPhonemeLocation : public CNavLocation {
public:
    CGSNavPhonemeLocation(const CNavLocation &location);
};

class CGSNavFilteredLocation : public CNavLocation {
public:
    CGSNavFilteredLocation();
    CGSNavFilteredLocation(const CNavLocation &location);
    CGSNavFilteredLocation &operator=(const CNavLocation &location) __asm__("FUN_08dc5fa4");
    CGSNavFilteredLocation &operator=(const CGSNavFilteredLocation &location) __asm__("FUN_08dc63e8");
    CGSNavFilteredLocation &operator+=(const CNavLocation &location) __asm__("FUN_08dc6230");
    void removeUnsupportedEntries(CNavLocation &location) __asm__("FUN_08db83cc");
};

class CGSNavSatellitePosition : public CNavGeoPos {
public:
    CGSNavSatellitePosition(const CNavPosition &position);
    const CNavGeoPos &getCoordinates() const __asm__("FUN_080f905e");

private:
    int m_8[3];
};

class CGSNavGeoPosition : public CNavGeoPos {
public:
    CGSNavGeoPosition(const CNavGeoPos &position);
};

class CGSNavLocationValueAttribute : public CGSNavTrigger {
public:
    void set(const CNavLocation &location) __asm__("FUN_08dc6280");

private:
    CNavLocation *m_value;
};

class CGSNavCurrentLDProxyReference {
public:
    CSGNavAppProxy *&proxy() __asm__("FUN_08dc0a24");

private:
    CSGNavAppProxy **m_proxy;
};

class CGSNavCurrentLDData {
public:
    CGSNavCurrentLDData();
    ~CGSNavCurrentLDData();

protected:
    CGSNavMuteAttribute m_isAppLDComplete;
    CGSNavMuteAttribute m_isCarPositionComplete;
    CGSNavMuteAttribute m_isAppLDUpdated;
    CGSNavLocationAttribute m_locationAttribute;
    CGSNavTrigger m_available;
    CGSNavPathAttribute m_phoneme;
    CGSNavLocationValueAttribute m_locationValue;
    CGSNavProxyReference m_proxyReference;
    CGSNavCurrentLDProxyReference m_appProxyReference;
};

class CGSNavCommandGroup;

class CGSNavCommandGroupBase {
public:
    explicit CGSNavCommandGroupBase(int id);
    ~CGSNavCommandGroupBase();

private:
    int m_0[8];
};

class CGSNavCommandOwner {
private:
    void *m_vtable;
};

class CGSNavCommandGroup : public CGSNavCommandGroupBase, public CGSNavCommandOwner {
public:
    CGSNavCommandGroup();
    ~CGSNavCommandGroup();
    void clear() __asm__("FUN_08dc87b8");
    void setStep(int step) __asm__("FUN_08dc7b5c");
    void resetStep() __asm__("FUN_08dc626c");

private:
    int m_36[11];
};

class CGSNavCurrentLD;
typedef void (CGSNavCurrentLD::*GSNavCurrentLDCallback)();

class CGSNavCurrentLDFinishCommand : public CNavCommand {
public:
    explicit CGSNavCurrentLDFinishCommand(CGSNavCommandOwner *owner);
    virtual ~CGSNavCurrentLDFinishCommand();
    void finish() __asm__("FUN_08db73c8");

private:
    int m_16[5];
};

class CGSNavCurrentLDCommand : public CNavCommand {
public:
    explicit CGSNavCurrentLDCommand(CGSNavCommandOwner *owner);
    virtual ~CGSNavCurrentLDCommand();
    void connect(CGSNavCurrentLD *target, GSNavCurrentLDCallback callback, CNavCommand *next, int reserved) __asm__("FUN_08dc5f74");
    void start() __asm__("FUN_08dad97e");
    void setRequest(int request) __asm__("FUN_08daee0c");

private:
    int m_16[5];
};

class CGSNavCurrentLDStepCommand : public CNavCommand {
public:
    explicit CGSNavCurrentLDStepCommand(CGSNavCommandOwner *owner);
    virtual ~CGSNavCurrentLDStepCommand();
    void connect(CGSNavCurrentLD *target, GSNavCurrentLDCallback callback, CNavCommand *next, int reserved) __asm__("FUN_08dad53e");
    void start() __asm__("FUN_08dc5f90");
    void setRequest(int request) __asm__("FUN_08daee0c");

private:
    int m_16[5];
};

class CGSNavCommandTrigger : public CGSNavTrigger {
public:
    CGSNavCommandTrigger();
    ~CGSNavCommandTrigger();
    void setCommand(CNavCommand *command) __asm__("FUN_08dad374");
};

class CGSNavCurrentLDAppEvents {
public:
    explicit CGSNavCurrentLDAppEvents(CGSNavCurrentLD *target);
    ~CGSNavCurrentLDAppEvents();
    void connect(unsigned id, GSNavCurrentLDCallback callback) __asm__("FUN_08dc825c");
    void disconnect(unsigned id) __asm__("FUN_08dc7da4");
    CSGNavAppEventListener *listener(unsigned id) __asm__("FUN_08dc78f8");

private:
    int m_0[12];
};

class CGSNavCurrentLDEvents {
public:
    explicit CGSNavCurrentLDEvents(CGSNavCurrentLD *target);
    ~CGSNavCurrentLDEvents();
    void connect(unsigned id, GSNavCurrentLDCallback callback) __asm__("FUN_08dc801c");
    CSGNavLiPoiEventListener *listener(unsigned id) __asm__("FUN_08dc7370");

private:
    int m_0[12];
};

class CGSNavCurrentLD : public CGSNavCurrentLDData {
public:
    explicit CGSNavCurrentLD(CGSNavCommandOwner *owner);
    ~CGSNavCurrentLD();
    void onCurrentCarPosGet() __asm__("FUN_08dc5fd4");
    void onCurrentAppLDGet() __asm__("FUN_08dc603c");
    void getLocation(int isDetail) __asm__("FUN_08dc60a4");
    void onCurrentAppLDUpdate() __asm__("FUN_08dc6124");
    void responseRG_CurrentRoute() __asm__("FUN_08dc62ac");
    void responsePOI_CurrentLD() __asm__("FUN_08dc6434");
    void responseLI_CurrentLD() __asm__("FUN_08dc65ec");
    void responseRI_LocationDetails() __asm__("FUN_08dc67a4");
    void responseLI_GetDetails() __asm__("FUN_08dc6ae8");
    void responseSO_Position() __asm__("FUN_08dc73c8");
    void onLI_CurrentLDUpdated() __asm__("FUN_08dc7524");
    void attach() __asm__("FUN_08dc760c");
    void distributeLD() __asm__("FUN_08dc76c0");
    void denotifyRG_CurrentRoute() __asm__("FUN_08dc7768");
    void denotifySO_PosPosition() __asm__("FUN_08dc77e0");
    void checkIfNavigable() __asm__("FUN_08dc7950");
    void checkCountry() __asm__("FUN_08dc79e0");
    void responseTransformation() __asm__("FUN_08dc7b74");
    void responsePhoneme() __asm__("FUN_08dc829c");
    void getPhoneme(int criterion) __asm__("FUN_08dc83ec");
    void clearLocation() __asm__("FUN_08dc87e8");
    void updateLocation(const CNavLocation *location) __asm__("FUN_08dc8930");
    void getCurrentCarPosLD() __asm__("FUN_08dc8a38");
    void getCurrentRouteLD(int mode, int index) __asm__("FUN_08dc8b30");

private:
    CGSNavCommandGroup m_group;
    CGSNavCommandTrigger m_locationChanged;
    CGSNavCurrentLDFinishCommand m_finishCommand;
    CGSNavCurrentLDCommand m_attachCommand;
    CGSNavCurrentLDCommand m_notifyCommand;
    CGSNavCurrentLDStepCommand m_countryCommand;
    CGSNavCurrentLDStepCommand m_navigableCommand;
    CGSNavCurrentLDStepCommand m_distributeCommand;
    CGSNavCurrentLDCommand m_command;
    CSGNavLiPoiProxy *m_proxy;
    CSGNavAppProxy *m_appProxy;
    CGSNavFilteredLocation m_location;
    CGSNavFilteredLocation m_detailLocation;
    int m_isComplete;
    int m_index;
    CGSNavCurrentLDAppEvents m_appEvents;
    CGSNavCurrentLDEvents m_events;
};

#endif
