#ifndef CENGINEERINGACCESSPRESCTRLADDRESSBOOK_H
#define CENGINEERINGACCESSPRESCTRLADDRESSBOOK_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlAddressbook : public CEngineeringAccessPresCtrlBase,
    public CSPProfMgrEngineeringListener {
public:
    CEngineeringAccessPresCtrlAddressbook(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlAddressbook();
    virtual void unregisterNotifications() __asm__("FUN_08938358");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_0893843c");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_089385f8");
    virtual void processEvent(const CSPProfMgrEngineeringNotificationEvent &event) __asm__("FUN_08938520");

private:
    CSPProfMgrEngineeringProxy *mSPProfMgrEngineeringProxyPtr;
};

#endif
