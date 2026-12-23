#ifndef CGNAVAPPSTATEMACHINES_H
#define CGNAVAPPSTATEMACHINES_H

#pragma interface
#include "CGNavAppCtrl.h"
#include "CHBTimer.h"
#include "CSGNavProxies.h"

class CGNavAppPersistenceClient;

CNavLocationDetails mergeLocations(const CNavLocation &description, const CNavLocation &location, const CNavLocation &details, int mode) __asm__("FUN_08135be4");
CNavRoute trimRoute(const CNavRoute &route) __asm__("FUN_08135a44");
void logText(const CHBString &text) __asm__("FUN_081358f4");
CNavStringList &indentLines(CNavStringList &lines, const CHBString &firstIndent, const CHBString &indent, int mode) __asm__("FUN_08339ba0");
void removeReachedPoints(CNavRoute &route) __asm__("FUN_081359a8");

class CGNavAppPersistence {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void addClient(CGNavAppPersistenceClient *client);
    virtual void slot6();
    virtual void store();
    virtual int isLoaded();
};

class CGNavAppPersistentFlag {
public:
    CGNavAppPersistentFlag(const int &value, const CHBString &name, CGNavAppPersistence *store, int isRestored);
    ~CGNavAppPersistentFlag();
    const int &get() const __asm__("FUN_0813709c");
    void set(const int &value) __asm__("FUN_081374d8");

private:
    int m_0[5];
};

class CGNavAppPersistentCount {
public:
    CGNavAppPersistentCount(const unsigned &value, const CHBString &name, CGNavAppPersistence *store, int isRestored);
    ~CGNavAppPersistentCount();
    const unsigned &get() const __asm__("FUN_08137550");
    void set(const unsigned &value) __asm__("FUN_081373dc");

private:
    int m_0[5];
};

class CGNavAppPersistentRoute {
public:
    CGNavAppPersistentRoute(const CNavRoute &value, const CHBString &name, CGNavAppPersistence *store, int isRestored);
    ~CGNavAppPersistentRoute();
    const CNavRoute &get() const __asm__("FUN_081370ae");
    void set(const CNavRoute &value) __asm__("FUN_08137380");

private:
    int m_0[38];
};

class CGNavAppPersistentHandle {
public:
    CGNavAppPersistentHandle(const int &value, const CHBString &name, CGNavAppPersistence *store, int isRestored);
    ~CGNavAppPersistentHandle();
    const int &get() const __asm__("FUN_0813721c");
    void set(const int &value) __asm__("FUN_08137514");

private:
    int m_0[5];
};

class CGNavAppStateMachine {
public:
    explicit CGNavAppStateMachine(CGNavAppImpl *ctrl);
    virtual ~CGNavAppStateMachine();

protected:
    CGNavAppImpl *m_ctrl;
};

class CSGNavAppEventListener {
public:
    CSGNavAppEventListener();
    ~CSGNavAppEventListener();
    virtual void listenerSlot0();
    virtual void listenerSlot1();
    virtual void listenerSlot2();

private:
    int m_4[3];
};

class CGNavAppPersistenceClient {
public:
    virtual void persistenceSlot0();
};

class CGNavAppRRDummySM : public CGNavAppStateMachine {
public:
    explicit CGNavAppRRDummySM(CGNavAppImpl *ctrl);
    void getRoute(int id) __asm__("FUN_08136cec");
    void getAll() __asm__("FUN_08136f4c");
    void deleteAll() __asm__("FUN_08136dd0");
    void addRoute(const CNavRoute &route, const CHBString &title, int isStored) __asm__("FUN_08136eb4");
    void replaceRoute(const int &id, const CNavRoute &route, const CHBString &title) __asm__("FUN_08136e40");
    void replaceAll(const CNavNumberedRoutes &routes) __asm__("FUN_08136c7c");
};

class CGNavAppRIInterface {
public:
    CGNavAppRIInterface();
    virtual void interfaceSlot0();
    virtual void interfaceSlot1();
    virtual void interfaceSlot2();
    virtual void interfaceSlot3();
    virtual void interfaceSlot4();
    virtual void interfaceSlot5();
    virtual void interfaceSlot6();
    virtual void interfaceSlot7();
    virtual void interfaceSlot8();
    virtual void interfaceSlot9();
    virtual void interfaceSlot10();
    virtual void interfaceSlot11();
    virtual void interfaceSlot12();
    virtual void interfaceSlot13();
    virtual void interfaceSlot14();
    virtual void interfaceSlot15();
    virtual void interfaceSlot16();
    virtual void interfaceSlot17();
    virtual void interfaceSlot18();
};

class CGNavAppRGInterface {
public:
    CGNavAppRGInterface();
    virtual void interfaceSlot0();
    virtual void interfaceSlot1();
    virtual void interfaceSlot2();
    virtual void interfaceSlot3();
    virtual void interfaceSlot4();
    virtual void interfaceSlot5();
    virtual void interfaceSlot6();
    virtual void interfaceSlot7();
    virtual void interfaceSlot8();
    virtual void interfaceSlot9();
    virtual void interfaceSlot10();
    virtual void interfaceSlot11();
    virtual void interfaceSlot12();
    virtual void interfaceSlot13();
    virtual void interfaceSlot14();
    virtual void interfaceSlot15();
};

enum {
    NAVAPP_EVENT_BOOTSTRAP_DONE = 1
};

class CGNavAppRGSM : public CGNavAppStateMachine, public CGNavAppRGInterface, public CSGNavAppEventListener, public CGNavAppPersistenceClient {
public:
    explicit CGNavAppRGSM(CGNavAppImpl *ctrl);
    virtual ~CGNavAppRGSM();
    virtual void processEvent(int event) __asm__("FUN_0813746c");
    virtual void startGuidance(const CNavRoute &route, int addToRecentRoutes) __asm__("FUN_08137cac");
    virtual void startWaypointGuidance(const CNavRoute &route, int addToRecentRoutes) __asm__("FUN_08137b40");
    virtual void startCalculatedGuidance(const CNavRoute &route, int routeHandle, int addToRecentRoutes) __asm__("FUN_081379a8");
    virtual void restartGuidance(int applyRouteOptions) __asm__("FUN_08137730");
    virtual void slot7();
    virtual void setRouteOptions(const CNavRouteOption &options) __asm__("FUN_0813723c");
    virtual int isGuidanceActive();
    virtual void slot10();
    virtual void slot11();
    virtual void saveRemainingRoute() __asm__("FUN_08137424");
    virtual void reset() __asm__("FUN_08137570");
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void invalidateRouteHandle() __asm__("FUN_081376b8");
    virtual void processNavEvent(const CNavCtrlEvent &event) __asm__("FUN_081389e4");
    virtual void processPersistenceEvent(int id, unsigned event) __asm__("FUN_0813a840");
    virtual void processDestinationIndex(int index) __asm__("FUN_0813a558");
    virtual void requestCurrentStreetSignPost() __asm__("FUN_081380c0");
    virtual void doStartGuidance(const CNavRoute &route, int useRouteHandle, int routeHandle) __asm__("FUN_0813a25c");

private:
    int m_isBootstrapped;
    CNavRouteOption m_routeOptions;
    CGNavAppPersistentFlag m_isGuidanceActive;
    CGNavAppPersistentCount m_reachedDestinations;
    CGNavAppPersistentRoute m_currentRoute;
    CGNavAppPersistentHandle m_routeHandle;
    CNavRoute m_remainingRoute;
    CNavLocation m_position;
    int m_signPostState;
    int m_prepareState;
    int m_preparedRouteHandle;
    int m_ignoreRouteUpdate;
};

class CGNavAppRISM : public CGNavAppStateMachine, public CGNavAppRIInterface, public CSGNavAppEventListener, public CGNavAppPersistenceClient {
public:
    explicit CGNavAppRISM(CGNavAppImpl *ctrl);
    virtual ~CGNavAppRISM();
    virtual void slot2();
    virtual void addStopover(int index) __asm__("FUN_0813d464");
    virtual void removeStopover(int index) __asm__("FUN_0813cdf4");
    virtual void replaceStopover(int index) __asm__("FUN_0813b37c");
    virtual void setRouteOptions(const CNavRouteOption &options) __asm__("FUN_0813ad4c");
    virtual void setLocation(const CNavLocationDetails &location, const int &isDefaultRouteOptionsSet) __asm__("FUN_0813b7bc");
    virtual void startGuidance() __asm__("FUN_0813add0");
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void ricAbort(int restartGuidance) __asm__("FUN_0813cb70");
    virtual void ricAddAlternativeRoute() __asm__("FUN_0813c0d8");
    virtual void ricAddRoute(const CNavRoute &route) __asm__("FUN_0813aef4");
    virtual void ricAlterRouteOptions(const CNavRouteOption &options) __asm__("FUN_0813c350");
    virtual void ricCalculate() __asm__("FUN_0813b5c8");
    virtual void ricCalculateRoute(const CNavRoute &route) __asm__("FUN_0813b06c");
    virtual void ricCalculateStopover(int index) __asm__("FUN_0813d160");
    virtual void ricRemoveRoute(int index) __asm__("FUN_0813e9b8");
    virtual void ricStartGuidance(int index) __asm__("FUN_0813c7c8");
    virtual void ricCleanUp() __asm__("FUN_0813c674");
    virtual void calculateFirstRoute(const CNavRoute &route, int requestId) __asm__("FUN_0813e7cc");
    virtual void appendRoute(const CNavRoute &route) __asm__("FUN_0813e6c4");
    virtual void updateRoute(int routeHandle, int leg, int state, const CGNavAppRouteEvent &info) __asm__("FUN_0813da04");
    virtual void updateRouteInList(CGNavAppRouteList &routes, int routeHandle, int leg, int state, const CGNavAppRouteEvent &info) __asm__("FUN_0813bf54");
    virtual void setPendingRouteState(int state) __asm__("FUN_0813d934");
    virtual int calculateNextRoute() __asm__("FUN_0813bfe8");
    virtual int isRouteCalculated(int routeHandle) __asm__("FUN_0813bec8");
    virtual int hasRouteFailed(int routeHandle) __asm__("FUN_0813be40");
    virtual void processCalculationState() __asm__("FUN_0813c4e4");
    virtual void stopCalculation() __asm__("FUN_0813b15c");
    virtual void processPersistenceEvent(int id, unsigned event) __asm__("FUN_0813b1f8");
    virtual void processNavEvent(const CNavCtrlEvent &event) __asm__("FUN_0813dacc");
    virtual void setState(int state) __asm__("FUN_0813b30c");

private:
    CNavLocationDetails mergeWithDescription(const CNavLocation &location, const CNavLocation &details) const;
    CSGNavAppListener *responseListener() { return (CSGNavAppListener *)static_cast<CSGNavAppEventListener *>(this); }

    int m_hasLocation;
    int m_isBusy;
    int m_isTransformed;
    CNavLocationDetails m_location;
    CNavRouteOption m_routeOptions;
    int m_useLocation;
    int m_state;
    int m_164[2];
    CGNavAppPersistentFlag m_resumeGuidance;
    CGNavAppPersistentRoute m_previousRoute;
};

class CGNavAppSOInterface {
public:
    CGNavAppSOInterface();
    virtual void interfaceSlot0();
    virtual void interfaceSlot1();
    virtual void interfaceSlot2();
};

class CHBTimerListener {
public:
    CHBTimerListener();
    ~CHBTimerListener();
    virtual void timerSlot0();

private:
    int m_4[3];
};

class CGNavAppSOSM : public CGNavAppStateMachine, public CGNavAppSOInterface, public CSGNavAppEventListener, public CHBTimerListener {
public:
    explicit CGNavAppSOSM(CGNavAppImpl *ctrl);
    virtual ~CGNavAppSOSM();
    virtual void slot2();
    virtual void updateVicinityDescription(const int &update, const int &interval, const int &requestSignpost, const int &optionFlags) __asm__("FUN_08136924");
    virtual void slot4();
    virtual void processTimerEvent(const CNavTimerEvent &event) __asm__("FUN_0813685c");
    virtual void processNavEvent(const CNavCtrlEvent &event) __asm__("FUN_08135f48");

private:
    CNavPosition m_position;
    CHBTimer m_timer;
    int m_interval;
    int m_updateId;
    int m_requestSignpost;
    int m_optionFlags;
};

#endif
