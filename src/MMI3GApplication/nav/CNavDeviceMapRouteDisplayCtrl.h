#ifndef CNAVDEVICEMAPROUTEDISPLAYCTRL_H
#define CNAVDEVICEMAPROUTEDISPLAYCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavMapRouteDisplayClient {
public:
    CSNCNavMapRouteDisplayClient();
    virtual ~CSNCNavMapRouteDisplayClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CSNCNavMapRouteDisplayProxy {
public:
    void registerUpdate(unsigned id, CSNCNavMapRouteDisplayClient *client) __asm__("FUN_081da6dc");
    void unregister(CSNCNavMapRouteDisplayClient *client) __asm__("FUN_081da6f0");
    void release() __asm__("FUN_081da694");
};

CSNCNavMapRouteDisplayProxy *getCSNCNavMapRouteDisplayProxy(const char *name) __asm__("FUN_081da668");

class CHBLogdevStream {
public:
    CHBLogdevStream(int capacity);
    ~CHBLogdevStream();
    void append(int value) __asm__("FUN_08df0550");

private:
    int m_0[9];
};

class CNavExDeviceMapRouteDisplay {
public:
    CNavExDeviceMapRouteDisplay(int instance);
    ~CNavExDeviceMapRouteDisplay();
    void responseMRD_SegmentChanged(const CHBLogdevStream &segments) __asm__("FUN_08e24874");

private:
    int m_0;
};

class CNavDeviceMapRouteDisplayCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavMapRouteDisplayClient {
public:
    CNavDeviceMapRouteDisplayCtrl(int instance);
    virtual ~CNavDeviceMapRouteDisplayCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavMapRouteDisplayProxy *m_proxy;
    CNavExDeviceMapRouteDisplay m_device;
};

#endif
