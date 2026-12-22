#ifndef CNAVDEVICEROUTEGUIDANCECTRL_H
#define CNAVDEVICEROUTEGUIDANCECTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavRouteGuidanceClient {
public:
    CSNCNavRouteGuidanceClient();
    virtual ~CSNCNavRouteGuidanceClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CSNCNavRouteGuidanceProxy {
public:
    void registerUpdate(unsigned id, CSNCNavRouteGuidanceClient *client) __asm__("FUN_081d08a8");
    void unregister(CSNCNavRouteGuidanceClient *client) __asm__("FUN_081d08bc");
    void release() __asm__("FUN_081d0860");
};

CSNCNavRouteGuidanceProxy *getCSNCNavRouteGuidanceProxy(const char *name) __asm__("FUN_081d0834");

class CNavExDeviceRouteGuidance {
public:
    CNavExDeviceRouteGuidance(int instance);
    ~CNavExDeviceRouteGuidance();

private:
    int m_0;
};

class CNavDeviceRouteGuidanceCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavRouteGuidanceClient {
public:
    CNavDeviceRouteGuidanceCtrl(int instance);
    virtual ~CNavDeviceRouteGuidanceCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);

    void initA() __asm__("FUN_081bd544");
    void initB() __asm__("FUN_081bd854");
    void initC() __asm__("FUN_081bd9dc");
    void initD() __asm__("FUN_081bdaac");
    void initE() __asm__("FUN_081bd5cc");
    void initF() __asm__("FUN_081bd628");
    void initG() __asm__("FUN_081bd6ec");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavRouteGuidanceProxy *m_proxy;
    CNavExDeviceRouteGuidance m_device;
};

#endif
