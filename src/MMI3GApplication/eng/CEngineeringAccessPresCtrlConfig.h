#ifndef CENGINEERINGACCESSPRESCTRLCONFIG_H
#define CENGINEERINGACCESSPRESCTRLCONFIG_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlConfig : public CEngineeringAccessPresCtrlBase,
    public CSPHPersistenceListener {
public:
    CEngineeringAccessPresCtrlConfig(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlConfig();
    virtual void unregisterNotifications() __asm__("FUN_0893bf70");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_0893c054");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_0893c1a8");
    virtual void registerNotifications() __asm__("FUN_0893bea8");
    virtual void processEvent(const CSPHPersistenceNotificationEvent &event) __asm__("FUN_0893c458");

private:
    CSPHPersistenceProxy *mSPHPersistenceProxyPtr;
};

#endif
