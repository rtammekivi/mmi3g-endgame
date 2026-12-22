#ifndef CENGINEERINGACCESSPRESCTRLTV_H
#define CENGINEERINGACCESSPRESCTRLTV_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlTv : public CEngineeringAccessPresCtrlBase,
    public CSPHTVTunerListener {
public:
    CEngineeringAccessPresCtrlTv(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlTv();
    virtual void unregisterNotifications() __asm__("FUN_08945270");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_08945354");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_0894548c");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_08945b68");
    virtual void registerNotifications() __asm__("FUN_08945148");
    virtual void processEvent(const CSPHTVTunerNotificationEvent &event) __asm__("FUN_08945b04");

private:
    CSPHTVTunerProxy *mSPHTVTunerProxyPtr;
};

#endif
