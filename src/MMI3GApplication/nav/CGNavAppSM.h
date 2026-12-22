#ifndef CGNAVAPPSM_H
#define CGNAVAPPSM_H

#pragma interface

#include "CHBTrace.h"
#include "CHBList.h"
#include "CSGNavProxies.h"
#include "CSGNavEvents.h"
#include "CSPHNavTraceCtrl.h"
#include "CNavStringList.h"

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

const char *navLanguageName(int language) __asm__("FUN_08339a64");
const char *navMetricSystemName(int metricSystem) __asm__("FUN_083398b4");

class IPNavPersistenceCtrl;

void logStartup(const CHBString &text) __asm__("FUN_081358f4");

class IPNavPersistenceCtrlClient {
public:
    virtual void processEvent(IPNavPersistenceCtrl *ctrl, int event) = 0;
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
    virtual void p9();
    virtual CHBString getName();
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
    virtual void g7();
    virtual void g8();
    virtual void g9();
    virtual void restartAborted();
    virtual void discardRoute();
    virtual int getState();
    virtual void g13();
    virtual int getRouteHandle();
};

class CGNavPositionCtrl {
public:
    virtual void c0();
    virtual void getPosition(CNavGeoPos &position);
};

class CGNavRRDCtrl {
public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual void r3();
    virtual void r4();
    virtual void r5();
    virtual void r6();
    virtual void r7();
    virtual int isActive();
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

class CGNavAppETCInterface {
public:
    CGNavAppETCInterface();
    virtual void onBootstrapEvent(int event) = 0;
    virtual int getDemoMode() const = 0;
    virtual void createMemoryPoint(const CNavLocation &location) = 0;
    virtual void setDemoMode(int isOn) = 0;
    virtual void setMetricSystem(int metricSystem) = 0;
    virtual int getMetricSystem() const = 0;
    virtual void setSpeaker(int language, int type, unsigned char speakerId) = 0;
    virtual void setGuidanceLocation(const CNavLocation &location) = 0;
    virtual int getLanguage() const = 0;
    virtual int getSpeakerType() const = 0;
    virtual unsigned char getSpeakerId() const = 0;
    virtual void setRouteOptions(const CNavRouteOption &options) = 0;
    virtual const CNavRouteOption &getRouteOptions() const = 0;
};

inline int isReadFailure(int event) { return event == 0 || event == 2; }

class CGNavAppADRInterface {
public:
    CGNavAppADRInterface();
    virtual void onBootstrapEvent(int event) = 0;
    virtual void demute() = 0;
    virtual void repeat(int isDemuted) = 0;
    virtual void setMode(const int &mode) = 0;
    virtual int mode() const = 0;
};

class CGNavAppBase {
public:
    virtual ~CGNavAppBase();
    virtual void b1();
    virtual void b2();
    virtual void setOperable(int isOperable);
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
    virtual void e46();
    virtual void e47();
    virtual void e48();
    virtual void e49();
    virtual void e50();
    virtual void e51();
    virtual void e52();
    virtual void e53();
    virtual void e54();
    virtual void e55();
    virtual void e56();
    virtual void e57();
    virtual void e58();
    virtual void e59();
    virtual void e60();
    virtual void e61();
    virtual void e62();
    virtual void e63();
    virtual void e64();
    virtual void e65();
    virtual void e66();
    virtual void e67();
    virtual void e68();
    virtual void e69();
    virtual void e70();
    virtual void e71();
    virtual void e72();
    virtual void e73();
    virtual void e74();
    virtual void e75();
    virtual void e76();
    virtual void e77();
    virtual void e78();
    virtual void e79();
    virtual void e80();
    virtual void e81();
    virtual void e82();
    virtual void e83();
    virtual void e84();
    virtual void onGuidanceState(int state);

    CSGNavAppProxy *navDevCtrl() const __asm__("FUN_08135edc");
    void setSpeaking(const int &isSpeaking) __asm__("FUN_08129674");
    IPNavPersistenceCtrl *persistenceCtrl() const __asm__("FUN_081370c0");
    CGNavRRDCtrl *rrdCtrl() const __asm__("FUN_081370e8");
    CGNavAppETCInterface *settings() const __asm__("FUN_0813ad14");
    CGNavAppADRInterface *audioCtrl() const __asm__("FUN_08144d94");
    void setNavOperable(const int &isOperable) __asm__("FUN_0812a814");
    void setStarting(const int &isStarting) __asm__("FUN_0812c120");
    void setDisclaimerPending(const int &isPending) __asm__("FUN_0812c1f0");
    void setGuidancePending(const int &isPending) __asm__("FUN_0812c188");
    CGNavGuidanceCtrl *guidanceCtrl() const __asm__("FUN_0813ad00");
    CGNavPositionCtrl *positionCtrl() const __asm__("FUN_0813ed34");
    int demoSpeed() const __asm__("FUN_08129348");
    void setDemoMode(const int &demoMode) __asm__("FUN_0812a87c");
    void setLanguageLoadProgress(const unsigned &progress) __asm__("FUN_0812a9e4");
    void setSpeakerId(const unsigned char &speakerId) __asm__("FUN_0812aacc");
    void setDatabaseAccess(const int &access) __asm__("FUN_081297d0");
    static CNavLocationDetails combineDetails(const CNavLocation &description, const CNavLocation &location, const CNavLocation &details, int isTransformed) __asm__("FUN_08135be4");
    const CNavRoute &currentRoute() const { return m_currentRoute; }
    const CNavRoute &remainingRoute() const { return m_remainingRoute; }

private:
    char m_pad4[888];
    CNavRoute m_currentRoute;
    char m_pad1028[1808];
    CNavRoute m_remainingRoute;
};

class CGNavAppSM {
public:
    CGNavAppSM(CGNavAppBase *app);
    virtual ~CGNavAppSM();

protected:
    CGNavAppBase *m_app;
};

#endif
