#ifndef CENGINEERINGACCESSPRESCTRLHDD_H
#define CENGINEERINGACCESSPRESCTRLHDD_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CHddSmartRequest {
public:
    CHddSmartRequest();

    int m_medium;
    int m_state;
    CHBString m_path;
};

class CEngineeringAccessPresCtrlHdd : public CEngineeringAccessPresCtrlBase,
    public CSPDiagHddListener,
    public CHddMgrIntListener {
public:
    CEngineeringAccessPresCtrlHdd(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlHdd();
    virtual void unregisterNotifications() __asm__("FUN_08931e98");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_08932020");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_089322c0");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_089343a4");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_0893334c");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_08932af4");
    virtual void registerNotifications() __asm__("FUN_08931d5c");
    virtual void processEvent(const CSPDiagHddNotificationEvent &event) __asm__("FUN_08932d88");
    virtual void processEvent(const CHddMgrIntNotificationEvent &event) __asm__("FUN_08934518");

private:
    CSPDiagHddProxy *mSPDiagHddProxyPtr;
    CHddMgrIntProxy *mHddMgrIntProxyPtr;
    bool m_140;
    bool m_141;
    char m_142;
    int m_144;
    int m_148;
    int m_152;
    int m_156;
    void *m_160;
    CHddSmartRequest m_smartRequest;
};

#endif
