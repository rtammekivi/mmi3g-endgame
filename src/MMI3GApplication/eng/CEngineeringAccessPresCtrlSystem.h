#ifndef CENGINEERINGACCESSPRESCTRLSYSTEM_H
#define CENGINEERINGACCESSPRESCTRLSYSTEM_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"
#include "CMUSparePartNumber.h"

enum {
    UPTIME_HOURS,
    UPTIME_MINUTES
};

class CEngineeringAccessPresCtrlSystem : public CEngineeringAccessPresCtrlBase,
    public CSGOnOffListener,
    public CSPHOnOffListener,
    public CSPHAMEngineeringListener,
    public CSPHWavePlayerListener,
    public CSPSwdlDevCtrlListener,
    public CSGDTCPParamLoaderListener,
    public CSPHSelfDiagnosisTriggerListener,
    public CSPHSplashscreenCtrlListener {
public:
    CEngineeringAccessPresCtrlSystem(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlSystem();
    virtual void unregisterNotifications() __asm__("FUN_08942c00");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_08944840");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_089437ac");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_089444c8");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_08944048");
    virtual void registerNotifications() __asm__("FUN_0894279c");
    virtual void processEvent(const CSGOnOffNotificationEvent &event) __asm__("FUN_08943274");
    virtual void processEvent(const CSPHOnOffNotificationEvent &event) __asm__("FUN_08943390");
    virtual void processEvent(const CSPHAMEngineeringNotificationEvent &event) __asm__("FUN_08943218");
    virtual void processEvent(const CSPHWavePlayerNotificationEvent &event) __asm__("FUN_08943238");
    virtual void processEvent(const CSPSwdlDevCtrlNotificationEvent &event) __asm__("FUN_089435b4");
    virtual void processEvent(const CSGDTCPParamLoaderNotificationEvent &event) __asm__("FUN_08943258");
    virtual void processEvent(const CSPHSelfDiagnosisTriggerNotificationEvent &event) __asm__("FUN_08943654");
    virtual void processEvent(const CSPHSplashscreenCtrlNotificationEvent &event) __asm__("FUN_08944ca0");

    int lsdConstellation() __asm__("FUN_08943664");

private:
    CSPHAMEngineeringProxy *mSPHAMEngineeringProxyPtr;
    CSPHWavePlayerProxy *mSPHWavePlayerProxyPtr;
    CSGOnOffProxy *mSGOnOffProxyPtr;
    CSPHOnOffProxy *mSPHOnOffProxyPtr;
    CSPSwdlDevCtrlProxy *mSPSwdlDevCtrlProxyPtr;
    CSGDTCPParamLoaderProxy *mSGDTCPParamLoaderProxyPtr;
    CSPHSelfDiagnosisTriggerProxy *mSPHSelfDiagnosisTriggerProxyPtr;
    CSPHDtcCollectorProxy *mSPHDtcCollectorProxyPtr;
    CSPHSplashscreenCtrlProxy *mSPHSplashscreenCtrlProxyPtr;
    CMUSparePartNumber *m_returnObject;
    unsigned char m_268;
    int m_272;
    unsigned char m_uptimeRequests;
    int m_280;
    int m_284;
};

#endif
