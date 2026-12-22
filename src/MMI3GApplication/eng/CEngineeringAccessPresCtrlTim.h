#ifndef CENGINEERINGACCESSPRESCTRLTIM_H
#define CENGINEERINGACCESSPRESCTRLTIM_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlTim : public CEngineeringAccessPresCtrlBase,
    public CSPHTIMTunerListener,
    public CSPHTIMTunerEngineeringListener {
public:
    CEngineeringAccessPresCtrlTim(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlTim();
    virtual void unregisterNotifications() __asm__("FUN_0893d598");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_0893d74c");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_0893dd7c");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_0893d8d0");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_0893da50");
    virtual void registerNotifications() __asm__("FUN_0893d428");
    virtual void processEvent(const CSPHTIMTunerNotificationEvent &event) __asm__("FUN_0893dc8c");
    virtual void processEvent(const CSPHTIMTunerEngineeringNotificationEvent &event) __asm__("FUN_0893dca8");

private:
    CSPHTIMTunerProxy *mSPHTIMTunerProxyPtr;
    CSPHTIMTunerEngineeringProxy *mSPHTIMTunerEngineeringProxyPtr;
};

#endif
