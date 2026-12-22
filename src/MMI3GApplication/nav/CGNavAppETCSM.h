#ifndef CGNAVAPPETCSM_H
#define CGNAVAPPETCSM_H

#pragma interface

#include "CGNavAppSM.h"

const char *navLanguageName(int language) __asm__("FUN_08339a64");
const char *navMetricSystemName(int metricSystem) __asm__("FUN_083398b4");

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
