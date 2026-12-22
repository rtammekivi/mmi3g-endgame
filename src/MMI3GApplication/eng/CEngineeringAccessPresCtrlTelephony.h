#ifndef CENGINEERINGACCESSPRESCTRLTELEPHONY_H
#define CENGINEERINGACCESSPRESCTRLTELEPHONY_H

#pragma interface

#include "CEngineeringAccessPresCtrl.h"
#include "CEngineeringAccessProxies.h"

class CEngineeringAccessPresCtrlTelephony : public CEngineeringAccessPresCtrlBase,
    public CSPHTelephonyListener,
    public CSGVersionInfoClientListener,
    public CSPHBluetoothListener,
    public CSGTelephonyListener,
    public CSPHBluetoothPrioManagementListener,
    public CSGTelephonyDevicePhoneListener,
    public CSPHBthsHmiCtrlListener,
    public CSPHBtPresCtrlListener,
    public CSCradleDiagnoseListener,
    public CSGBluetoothListener {
public:
    CEngineeringAccessPresCtrlTelephony(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlTelephony();
    virtual void unregisterNotifications() __asm__("FUN_0893e618");
    virtual void requestWriteInt(const EngKey &key, const int &value) __asm__("FUN_0893ebc4");
    virtual void requestReadInt(const EngKey &key) __asm__("FUN_08940428");
    virtual void requestReadBuffer(const EngKey &key) __asm__("FUN_08941320");
    virtual void requestWriteString(const EngKey &key, const CHBString &value) __asm__("FUN_0893edd0");
    virtual void requestReadString(const EngKey &key) __asm__("FUN_0893f09c");
    virtual void registerNotifications() __asm__("FUN_0893e1d8");
    virtual void processEvent(const CSPHTelephonyNotificationEvent &event) __asm__("FUN_08940030");
    virtual void processEvent(const CSGVersionInfoClientNotificationEvent &event) __asm__("FUN_08942064");
    virtual void processEvent(const CSPHBluetoothNotificationEvent &event) __asm__("FUN_08940134");
    virtual void processEvent(const CSGTelephonyNotificationEvent &event) __asm__("FUN_08940154");
    virtual void processEvent(const CSPHBluetoothPrioManagementNotificationEvent &event) __asm__("FUN_08940174");
    virtual void processEvent(const CSGTelephonyDevicePhoneNotificationEvent &event) __asm__("FUN_08940194");
    virtual void processEvent(const CSPHBthsHmiCtrlNotificationEvent &event) __asm__("FUN_089401b4");
    virtual void processEvent(const CSPHBtPresCtrlNotificationEvent &event) __asm__("FUN_089401d4");
    virtual void processEvent(const CSCradleDiagnoseNotificationEvent &event) __asm__("FUN_08940378");
    virtual void processEvent(const CSGBluetoothNotificationEvent &event) __asm__("FUN_08942248");

private:
    CSPHTelephonyProxy *mSPHTelephonyProxyPtr;
    CSGVersionInfoClientProxy *mSGVersionInfoClientProxyPtr;
    CSPHBluetoothProxy *mSPHBluetoothProxyPtr;
    CSGTelephonyProxy *mSGTelephonyProxyPtr;
    CSPHBluetoothPrioManagementProxy *mSPHBluetoothPrioManagementProxyPtr;
    CSGTelephonyDevicePhoneProxy *mSGTelephonyDevicePhoneProxyPtr;
    CSPHBthsHmiCtrlProxy *mSPHBthsHmiCtrlProxy1Ptr;
    CSPHBthsHmiCtrlProxy *mSPHBthsHmiCtrlProxy2Ptr;
    CSPHBtPresCtrlProxy *mSPHBtPresCtrlProxyPtr;
    CSCradleDiagnoseProxy *mSCradleDiagnoseProxyPtr;
    CSGBluetoothProxy *mSGBluetoothProxyPtr;
    int m_304;
    unsigned m_signalStrengthRequests;
    int m_signalStrength;
};

#endif
