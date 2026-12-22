#ifndef CENGINEERINGACCESSPRESCTRLTMC_H
#define CENGINEERINGACCESSPRESCTRLTMC_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"
#include "CSPHTmcEngineeringClientBase.h"

class CEngineeringAccessPresCtrlTmc : public CEngineeringAccessPresCtrlBase,
    public CSPHTmcListener,
    public CSPHTmcEngineeringClientBase,
    public CSGTmcCmdCtrlListener,
    public CSNCTMCTunerListener {
public:
    CEngineeringAccessPresCtrlTmc(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlTmc();
    virtual void unregisterNotifications() __asm__("FUN_0893ca50");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_0893cd40");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_0893ce0c");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_0893d044");
    virtual void registerNotifications() __asm__("FUN_0893c898");
    virtual void processEvent(const CSPHTmcNotificationEvent &event) __asm__("FUN_0893cf84");
    virtual void processEvent(const CSGTmcCmdCtrlNotificationEvent &event) __asm__("FUN_0893cfc0");
    virtual void processEvent(const CSNCTMCTunerNotificationEvent &event) __asm__("FUN_0893cffc");

private:
    CSPHTmcProxy *mSPHTmcProxyPtr;
    CSGTmcCmdCtrlProxy *mSGTmcCmdCtrlProxyPtr;
    CSNCTMCTunerProxy *mSNCTMCTunerProxyPtr;
};

#endif
