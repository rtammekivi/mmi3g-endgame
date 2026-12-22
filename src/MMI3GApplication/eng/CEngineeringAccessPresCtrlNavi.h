#ifndef CENGINEERINGACCESSPRESCTRLNAVI_H
#define CENGINEERINGACCESSPRESCTRLNAVI_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

template <> CHBList<unsigned char>::CHBList();
template <> CHBList<unsigned char>::~CHBList();

class CEngineeringAccessPresCtrlNavi : public CEngineeringAccessPresCtrlBase,
    public CSPHNavigationListener,
    public CSGNavListener,
    public CSPHNavDiagInfoListener,
    public CSPHMapEngineeringListener,
    public CSPHTmcEngineeringListener {
public:
    CEngineeringAccessPresCtrlNavi(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlNavi();
    virtual void unregisterNotifications() __asm__("FUN_08945fb0");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_08949330");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_08947f50");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_089479e4");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_08946024");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_08947460");
    virtual void processEvent(const CSPHNavigationNotificationEvent &event) __asm__("FUN_089470f8");
    virtual void processEvent(const CSGNavNotificationEvent &event) __asm__("FUN_08946f40");
    virtual void processEvent(const CSPHNavDiagInfoNotificationEvent &event) __asm__("FUN_08946d74");
    virtual void processEvent(const CSPHMapEngineeringNotificationEvent &event) __asm__("FUN_089472b4");
    virtual void processEvent(const CSPHTmcEngineeringNotificationEvent &event) __asm__("FUN_08946a40");

private:
    void processResponseToCSPHNavDiagInfo(const CSPHNavDiagInfoNotificationEvent &event) __asm__("FUN_089465f0");

    CSPHNavigationProxy *mSPHNavigationProxyPtr;
    CSGNavProxy *mSGNavProxyPtr;
    CSPHNavDiagInfoProxy *mSPHNavDiagInfoProxyPtr;
    CSPHMapEngineeringProxy *mSPHMapEngineeringProxyPtr;
    CSPHTmcEngineeringProxy *mSPHTmcEngineeringProxyPtr;
    CHBList<unsigned char> m_200;
};

#endif
