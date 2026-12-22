#ifndef CNAVDEVICEPOSITIONINGCTRL_H
#define CNAVDEVICEPOSITIONINGCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavPositioningClient {
public:
    CSNCNavPositioningClient();
    virtual ~CSNCNavPositioningClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CSNCNavPositioningProxy {
public:
    void registerUpdate(unsigned id, CSNCNavPositioningClient *client) __asm__("FUN_081d6330");
    void unregister(CSNCNavPositioningClient *client) __asm__("FUN_081d6344");
    void release() __asm__("FUN_081d62e8");
};

CSNCNavPositioningProxy *getCSNCNavPositioningProxy(const char *name) __asm__("FUN_081d62bc");

class CNavPosition {
public:
    CNavPosition();
    virtual ~CNavPosition();

private:
    int m_4[5];
};

class CNavExDevicePositioning {
public:
    CNavExDevicePositioning(int instance);
    ~CNavExDevicePositioning();
    void responsePositionInfo(const CNavPosition &position) __asm__("FUN_08e24328");

private:
    int m_0;
};

class CNavDevicePositioningCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavPositioningClient {
public:
    CNavDevicePositioningCtrl(int instance);
    virtual ~CNavDevicePositioningCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavPositioningProxy *m_proxy;
    CNavExDevicePositioning m_device;
};

#endif
