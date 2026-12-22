#ifndef CGNAVAPPETCSM_H
#define CGNAVAPPETCSM_H

#pragma interface

#include "CGNavAppSM.h"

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

class CGNavAppETCSM : public CGNavAppSM, public CGNavAppETCInterface, public CSGNavAppEventListener, public IPNavPersistenceCtrlClient {
public:
    CGNavAppETCSM(CGNavAppBase *app, int defaultDemoMode, int defaultLanguage, int defaultMetricSystem, const CNavRouteOption &defaultRouteOptions);
    virtual ~CGNavAppETCSM();
    virtual int getDemoMode() const __asm__("FUN_0814f160");
    virtual void createMemoryPoint(const CNavLocation &location) __asm__("FUN_08150788");
    virtual void setDemoMode(int isOn) __asm__("FUN_0814f1a0");
    virtual void setRouteOptions(const CNavRouteOption &options) __asm__("FUN_08150a20");
    virtual const CNavRouteOption &getRouteOptions() const __asm__("FUN_0814f0f0");
    virtual void setMetricSystem(int metricSystem) __asm__("FUN_0814f260");
    virtual int getMetricSystem() const __asm__("FUN_0814f2a8");
    virtual void setSpeaker(int language, int type, unsigned char speakerId) __asm__("FUN_0814f2c8");
    virtual void setGuidanceLocation(const CNavLocation &location) __asm__("FUN_0814f398");
    virtual int getLanguage() const __asm__("FUN_0814f450");
    virtual int getSpeakerType() const __asm__("FUN_0814f470");
    virtual unsigned char getSpeakerId() const __asm__("FUN_0814f490");
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_0814f7d4");
    virtual void onBootstrapEvent(int event) __asm__("FUN_0814f4b0");
    virtual void processEvent(IPNavPersistenceCtrl *ctrl, int event) __asm__("FUN_0814f694");
    virtual void onPersistentDataRead();

private:
    CGNavPersistentInt m_persistentDemoMode;
    CGNavPersistentRouteOption m_routeOptions;
    int m_language;
    int m_speakerType;
    unsigned char m_speakerId;
    int m_metricSystem;
    int m_isOperable;
    int m_restartGuidanceAfterLanguageLoad;
    CNavLocationDetails m_location;
    int m_isTransformed;
    int m_demoMode;
    int m_isDemoModeStored;
};

#endif
