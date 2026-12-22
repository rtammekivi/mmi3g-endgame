#ifndef CENGINEERINGACCESSPRESCTRLBLUETOOTH_H
#define CENGINEERINGACCESSPRESCTRLBLUETOOTH_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

union CPendingBluetoothRequests {
    int m_all;
    struct {
        bool m_onOffActual : 1;
        bool m_onOffStored : 1;
    } m_bits;
};

class CEngineeringAccessPresCtrlBluetooth : public CEngineeringAccessPresCtrlBase,
    public CSPHBtPresCtrlListener,
    public CSPHBluetoothListener,
    public CSGBluetoothListener {
public:
    CEngineeringAccessPresCtrlBluetooth(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlBluetooth();
    virtual void unregisterNotifications() __asm__("FUN_0892f734");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_0892f914");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_0893057c");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_08930be8");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_0892fe98");
    virtual void registerNotifications() __asm__("FUN_0892f56c");
    virtual void processEvent(const CSPHBtPresCtrlNotificationEvent &event) __asm__("FUN_08930040");
    virtual void processEvent(const CSPHBluetoothNotificationEvent &event) __asm__("FUN_089302f4");
    virtual void processEvent(const CSGBluetoothNotificationEvent &event) __asm__("FUN_0893175c");

private:
    CHBString bondedProfileName(const int &profile) __asm__("FUN_0892fc38");

    CSPHBtPresCtrlProxy *mSPHBtPresCtrlProxyPtr;
    CSPHBluetoothProxy *mSPHBluetoothProxyPtr;
    CSGBluetoothProxy *mSGBluetoothProxyPtr;
    int m_connectedHandsets;
    CPendingBluetoothRequests m_pendingRequests;
};

#endif
