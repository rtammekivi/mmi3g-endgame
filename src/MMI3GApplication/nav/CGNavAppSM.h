#ifndef CGNAVAPPSM_H
#define CGNAVAPPSM_H

#pragma interface

#include "CHBTrace.h"
#include "CHBList.h"
#include "CSGNavProxies.h"
#include "CSGNavEvents.h"
#include "CSPHNavTraceCtrl.h"

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

#define NAV_CHECK_RESULT(event, nop, invalid, dataInvalid, requestError, requestBusy) \
    switch ((event).m_resultType) { \
    case RESULT_NOP: \
        trace.warning(nop); \
        break; \
    case RESULT_INVALID: \
        trace.warning(invalid); \
        break; \
    case RESULT_DATA_INVALID: \
        trace.warning(dataInvalid); \
        break; \
    case RESULT_REQUEST_ERROR: \
        trace.warning(requestError); \
        break; \
    case RESULT_REQUEST_BUSY: \
        trace.warning(requestBusy); \
        break; \
    }

#define NAV_CHECK_STATE(state, text) \
    if ((state) != NAV_STATE_VALID) \
        trace.warning(text);

enum {
    RESULT_NOP = 0,
    RESULT_INVALID = 513,
    RESULT_DATA_INVALID = 515,
    RESULT_REQUEST_ERROR = 516,
    RESULT_REQUEST_BUSY = 517
};

enum CNavBootstrapEvent { EVENT_BOOTSTRAP_WAITONDISCLAIMER = 0, EVENT_BOOTSTRAP_DONE = 1 };

class IPNavPersistenceCtrlClient {
public:
    virtual void processEvent(const CHBString &name, int event) = 0;
};

class IPNavPersistenceCtrl {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void addClient(IPNavPersistenceCtrlClient *client);
    virtual void p6();
    virtual void store();
    virtual int isLoaded();
};

class CGNavGuidanceCtrl {
public:
    virtual void g0();
    virtual void g1();
    virtual void g2();
    virtual void g3();
    virtual void restart(int resume);
    virtual void g5();
    virtual int isActive();
};

class CGNavPositionCtrl {
public:
    virtual void c0();
    virtual void getPosition(CNavGeoPos &position);
};

class CNavLastDestination {
public:
    CNavLastDestination();
    CNavLastDestination(const unsigned &id, const CNavLocationDetails &details);
    ~CNavLastDestination();
    CNavLastDestination &operator=(const CNavLastDestination &other) __asm__("FUN_08132f40");
    const unsigned &getId() const { return m_id; }
    const CNavLocationDetails &getDetails() const { return m_details; }

private:
    unsigned m_id;
    CNavLocationDetails m_details;
};

class CNavLastDestinationItem {
public:
    CNavLastDestinationItem();
    ~CNavLastDestinationItem();

    unsigned m_id;
    int m_4;
    CHBString m_title;
};

class CGNavAppBase {
public:
    virtual ~CGNavAppBase();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void onAdrModeChanged(const int &mode);
    virtual void e9();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void onDestination(const int &result, const CNavLocationDetails &location);
    virtual void e17();
    virtual void e18();
    virtual void onAllDestinations(const int &result, const CHBList<CNavLastDestination> &destinations);
    virtual void onDestinationListChanged(const CHBList<CNavLastDestinationItem> &items);
    virtual void e21();
    virtual void e22();
    virtual void e23();
    virtual void e24();
    virtual void e25();
    virtual void e26();
    virtual void e27();
    virtual void e28();
    virtual void e29();
    virtual void e30();
    virtual void onDestinationResult(const int &operation, const int &result, const unsigned &id);
    virtual void e32();
    virtual void e33();
    virtual void e34();
    virtual void e35();
    virtual void onMemoryPointCreated(const unsigned &result, const CNavLocationDetails &location);
    virtual void e37();
    virtual void e38();
    virtual void e39();
    virtual void e40();
    virtual void e41();
    virtual void onRouteOptionsChanged(const CNavRouteOption &options);
    virtual void onMetricSystemChanged(const int &metricSystem);
    virtual void onLanguageChanged(const int &language);
    virtual void onLanguageLoadStatus(const int &status);

    CSGNavAppProxy *navDevCtrl() const __asm__("FUN_08135edc");
    void setSpeaking(const int &isSpeaking) __asm__("FUN_08129674");
    IPNavPersistenceCtrl *persistenceCtrl() const __asm__("FUN_081370c0");
    CGNavGuidanceCtrl *guidanceCtrl() const __asm__("FUN_0813ad00");
    CGNavPositionCtrl *positionCtrl() const __asm__("FUN_0813ed34");
    int demoSpeed() const __asm__("FUN_08129348");
    void setDemoMode(const int &demoMode) __asm__("FUN_0812a87c");
    void setLanguageLoadProgress(const unsigned &progress) __asm__("FUN_0812a9e4");
    void setSpeakerId(const signed char &speakerId) __asm__("FUN_0812aacc");
    void setDatabaseAccess(const int &access) __asm__("FUN_081297d0");
    static CNavLocationDetails combineDetails(const CNavLocation &description, const CNavLocation &location, const CNavLocation &details, int isTransformed) __asm__("FUN_08135be4");
};

class CGNavAppSM {
public:
    CGNavAppSM(CGNavAppBase *app);
    virtual ~CGNavAppSM();

protected:
    CGNavAppBase *m_app;
};

#endif
