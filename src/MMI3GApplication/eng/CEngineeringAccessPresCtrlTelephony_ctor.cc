/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 _ZN24CSCradleDiagnoseListenerC2Ev=0x0919ad04 _ZN24CSCradleDiagnoseListenerD2Ev=0x0919ad28 _ZN20CSGBluetoothListenerC2Ev=0x08fb3d80 _ZN20CSGBluetoothListenerD2Ev=0x08fb3da4 _ZN20CSGTelephonyListenerC2Ev=0x084709d4 _ZN20CSGTelephonyListenerD2Ev=0x084709f8 _ZN31CSGTelephonyDevicePhoneListenerC2Ev=0x084d9348 _ZN31CSGTelephonyDevicePhoneListenerD2Ev=0x084d936c _ZN28CSGVersionInfoClientListenerC2Ev=0x08fba4c4 _ZN28CSGVersionInfoClientListenerD2Ev=0x08fba4e8 _ZN21CSPHBluetoothListenerC2Ev=0x09136e8c _ZN21CSPHBluetoothListenerD2Ev=0x09136eb0 _ZN35CSPHBluetoothPrioManagementListenerC2Ev=0x0913c34c _ZN35CSPHBluetoothPrioManagementListenerD2Ev=0x0913c370 _ZN22CSPHBtPresCtrlListenerC2Ev=0x0913a1e8 _ZN22CSPHBtPresCtrlListenerD2Ev=0x0913a20c _ZN23CSPHBthsHmiCtrlListenerC2Ev=0x09140dfc _ZN23CSPHBthsHmiCtrlListenerD2Ev=0x09140e20 _ZN21CSPHTelephonyListenerC2Ev=0x08733d9c _ZN21CSPHTelephonyListenerD2Ev=0x08733dc0 _ZTV35CEngineeringAccessPresCtrlTelephony=0x096ddb74 _ZN35CEngineeringAccessPresCtrlTelephonyC1EP26CEngineeringAccessListener=0x0893e36c _ZN35CEngineeringAccessPresCtrlTelephonyD1Ev=0x0893e9ec _ZN35CEngineeringAccessPresCtrlTelephonyD0Ev=0x0893e774 */
#include "CEngineeringAccessPresCtrlTelephony.h"

extern const char sTelephonyPresCtrl[] __asm__("s_096ddd04");
extern const char sNADPhone[] __asm__("s_096ddd18");
extern const char sBluetoothPresCtrl[] __asm__("s_096ddd24");
extern const char sNADTelephonyDevCtrl[] __asm__("s_096ddd38");
extern const char sBths1[] __asm__("s_096ddd4c");
extern const char sBths2[] __asm__("s_096ddd54");
extern const char sBluetoothDevCtrl[] __asm__("s_096ddd5c");
extern const char sCpp[] __asm__("s_096ddcdc");

CEngineeringAccessPresCtrlTelephony::CEngineeringAccessPresCtrlTelephony(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHTelephonyProxyPtr(CSPHTelephonyProxy::createProxy(sTelephonyPresCtrl)),
      mSGVersionInfoClientProxyPtr(CSGVersionInfoClientProxy::createProxy(sNADPhone)),
      mSPHBluetoothProxyPtr(CSPHBluetoothProxy::createProxy(sBluetoothPresCtrl)),
      mSGTelephonyProxyPtr(CSGTelephonyProxy::createProxy(sNADTelephonyDevCtrl)),
      mSPHBluetoothPrioManagementProxyPtr(CSPHBluetoothPrioManagementProxy::createProxy(sBluetoothPresCtrl)),
      mSGTelephonyDevicePhoneProxyPtr(CSGTelephonyDevicePhoneProxy::createProxy(sNADPhone)),
      mSPHBthsHmiCtrlProxy1Ptr(CSPHBthsHmiCtrlProxy::createProxy(sBths1)),
      mSPHBthsHmiCtrlProxy2Ptr(CSPHBthsHmiCtrlProxy::createProxy(sBths2)),
      mSPHBtPresCtrlProxyPtr(CSPHBtPresCtrlProxy::createProxy(sBluetoothPresCtrl)),
      mSCradleDiagnoseProxyPtr(CSCradleDiagnoseProxy::createProxy(sTelephonyPresCtrl)),
      mSGBluetoothProxyPtr(CSGBluetoothProxy::createProxy(sBluetoothDevCtrl)),
      m_304(0),
      m_signalStrengthRequests(0),
      m_signalStrength(0)
{
    if (mSPHTelephonyProxyPtr == 0)
        hbAssertFailed(77, sCpp);
    if (mSGVersionInfoClientProxyPtr == 0)
        hbAssertFailed(78, sCpp);
    if (mSPHBluetoothProxyPtr == 0)
        hbAssertFailed(79, sCpp);
    if (mSGTelephonyProxyPtr == 0)
        hbAssertFailed(80, sCpp);
    if (mSPHBluetoothPrioManagementProxyPtr == 0)
        hbAssertFailed(81, sCpp);
    if (mSGTelephonyDevicePhoneProxyPtr == 0)
        hbAssertFailed(82, sCpp);
    if (mSPHBthsHmiCtrlProxy1Ptr == 0)
        hbAssertFailed(83, sCpp);
    if (mSPHBthsHmiCtrlProxy2Ptr == 0)
        hbAssertFailed(84, sCpp);
    if (mSPHBtPresCtrlProxyPtr == 0)
        hbAssertFailed(85, sCpp);
    if (mSCradleDiagnoseProxyPtr == 0)
        hbAssertFailed(86, sCpp);
    if (mSGBluetoothProxyPtr == 0)
        hbAssertFailed(87, sCpp);
    registerNotifications();
}

CEngineeringAccessPresCtrlTelephony::~CEngineeringAccessPresCtrlTelephony()
{
    unregisterNotifications();
    CSPHTelephonyProxy::releaseProxy(sTelephonyPresCtrl);
    CSGTelephonyDevicePhoneProxy::releaseProxy(sNADPhone);
    CSGVersionInfoClientProxy::releaseProxy(sNADPhone);
    CSPHBluetoothProxy::releaseProxy(sBluetoothPresCtrl);
    CSGTelephonyProxy::releaseProxy(sNADTelephonyDevCtrl);
    CSPHBluetoothPrioManagementProxy::releaseProxy(sBluetoothPresCtrl);
    CSPHBthsHmiCtrlProxy::releaseProxy(sBths1);
    CSPHBthsHmiCtrlProxy::releaseProxy(sBths2);
    CSPHBtPresCtrlProxy::releaseProxy(sBluetoothPresCtrl);
    CSCradleDiagnoseProxy::releaseProxy(sTelephonyPresCtrl);
    CSGBluetoothProxy::releaseProxy(sBluetoothDevCtrl);
}
