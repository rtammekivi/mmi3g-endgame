#ifndef CGNAVAPPETCSM_H
#define CGNAVAPPETCSM_H

#pragma interface

#include "CGNavAppSM.h"

const char *navLanguageName(int language) __asm__("FUN_08339a64");
const char *navMetricSystemName(int metricSystem) __asm__("FUN_083398b4");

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

class CGNavPersistentInt {
public:
    CGNavPersistentInt(const int &value, CHBString name, IPNavPersistenceCtrl *ctrl, int isEnabled);
    virtual void serialize();
    void setValue(const int &value) __asm__("FUN_081374d8");

private:
    int m_value;
    CHBString m_name;
    IPNavPersistenceCtrl *m_ctrl;
    int m_isEnabled;
};

class CGNavPersistentRouteOption {
public:
    CGNavPersistentRouteOption(const CNavRouteOption &value, CHBString name, IPNavPersistenceCtrl *ctrl, int isEnabled);
    virtual void serialize();
    void setValue(const CNavRouteOption &value) __asm__("FUN_081509b8");
    const CNavRouteOption &getValue() const __asm__("FUN_0814f0d0");

private:
    CNavRouteOption m_value;
    CHBString m_name;
    IPNavPersistenceCtrl *m_ctrl;
    int m_isEnabled;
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

class CGNavAppETCBase : public CGNavAppBase {
public:
    virtual void e9();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void e16();
    virtual void e17();
    virtual void e18();
    virtual void e19();
    virtual void e20();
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
    virtual void e31();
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

class CGNavAppETCInterface {
public:
    CGNavAppETCInterface();
    virtual void onBootstrapEvent(int event) = 0;
    virtual void createCurrentMemoryPoint() = 0;
    virtual void createMemoryPoint(const CNavLocation &location) = 0;
    virtual void setDemoMode(int isOn) = 0;
    virtual void setMetricSystem(int metricSystem) = 0;
    virtual int getMetricSystem() const = 0;
    virtual void setSpeaker(int language, int type, signed char speakerId) = 0;
    virtual void i7() = 0;
    virtual void i8() = 0;
    virtual void i9() = 0;
    virtual void i10() = 0;
    virtual void setRouteOptions(const CNavRouteOption &options) = 0;
    virtual const CNavRouteOption &getRouteOptions() const = 0;
};

class CGNavAppETCSM : public CGNavAppSM, public CGNavAppETCInterface, public CSGNavAppEventListener, public IPNavPersistenceCtrlClient {
public:
    CGNavAppETCSM(CGNavAppBase *app, int defaultDemoMode, int defaultLanguage, int defaultMetricSystem, const CNavRouteOption &defaultRouteOptions);
    virtual ~CGNavAppETCSM();
    virtual void createCurrentMemoryPoint() __asm__("FUN_0814f160");
    virtual void createMemoryPoint(const CNavLocation &location) __asm__("FUN_08150788");
    virtual void setDemoMode(int isOn) __asm__("FUN_0814f1a0");
    virtual void setRouteOptions(const CNavRouteOption &options) __asm__("FUN_08150a20");
    virtual const CNavRouteOption &getRouteOptions() const __asm__("FUN_0814f0f0");
    virtual void setMetricSystem(int metricSystem) __asm__("FUN_0814f260");
    virtual int getMetricSystem() const __asm__("FUN_0814f2a8");
    virtual void setSpeaker(int language, int type, signed char speakerId) __asm__("FUN_0814f2c8");
    virtual void i7() __asm__("FUN_0814f398");
    virtual void i8() __asm__("FUN_0814f450");
    virtual void i9() __asm__("FUN_0814f470");
    virtual void i10() __asm__("FUN_0814f490");
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_0814f7d4");
    virtual void onBootstrapEvent(int event) __asm__("FUN_0814f4b0");
    virtual void processEvent(const CHBString &name, int event) __asm__("FUN_0814f694");
    virtual void onPersistentDataRead();

private:
    CGNavAppETCBase *app() const { return static_cast<CGNavAppETCBase *>(m_app); }

    CGNavPersistentInt m_persistentDemoMode;
    CGNavPersistentRouteOption m_routeOptions;
    int m_language;
    int m_speakerType;
    signed char m_speakerId;
    int m_metricSystem;
    int m_isOperable;
    int m_restartGuidanceAfterLanguageLoad;
    CNavLocationDetails m_location;
    int m_isTransformed;
    int m_demoMode;
    int m_isDemoModeStored;
};

#endif
