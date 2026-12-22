#ifndef CENGINEERINGACCESSPRESCTRLRADIOUNIT_H
#define CENGINEERINGACCESSPRESCTRLRADIOUNIT_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"
#include "CHBLogDevRemoteAccess.h"

class CEngineeringAccessPresCtrlRadioUnit : public CEngineeringAccessPresCtrlBase,
    public CHBLogDevRemoteAccessListener,
    public CHBMOSTServiceBrokerListener {
public:
    CEngineeringAccessPresCtrlRadioUnit(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlRadioUnit();
    virtual void unregisterNotifications() __asm__("FUN_08949b38");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_08949cac");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_0894c458");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_0894c0d8");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_0894bf18");
    virtual void registerNotifications() __asm__("FUN_08949b14");
    virtual void processEvent(const CHBLogDevRemoteAccessNotificationEvent &event) __asm__("FUN_0894bba8");
    virtual void processEvent(const CHBMOSTServiceBrokerNotificationEvent &event) __asm__("FUN_08949f70");

    void findRemoteAccess() __asm__("FUN_0894bdf4");
    void connectRemoteAccess() __asm__("FUN_08949f80");
    void sendDeviceInfo(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error) __asm__("FUN_0894a780");
    void sendVersion(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error) __asm__("FUN_0894a564");
    void sendInicVersion(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error) __asm__("FUN_0894a32c");
    void sendDabVersion(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error) __asm__("FUN_0894a110");
    void processResponse(const CHBLogDevRemoteAccessNotificationEvent &event, const int &error) __asm__("FUN_0894a998");
    void processState(const CHBLogDevRemoteAccessNotificationEvent &event) __asm__("FUN_0894bad8");

private:
    static CHBLogDevRemoteAccessListener *listenerOf(CEngineeringAccessPresCtrlRadioUnit *self) { return self; }

    CHBLogDevRemoteAccess *m_remoteAccess;
    CHBMOSTServiceBrokerProxy *mHBMOSTServiceBrokerProxyPtr;
    int m_connected;
};

#endif
