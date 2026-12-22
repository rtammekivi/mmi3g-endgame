/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 _ZN15CAmFmStationIdsC1Ev=0x0907505e _ZN21CSPHAMFMTunerListenerC2Ev=0x0912c7d8 _ZN21CSPHAMFMTunerListenerD2Ev=0x0912c7fc _ZN32CSPHAMFMTunerEngineeringListenerC2Ev=0x0912fff4 _ZN32CSPHAMFMTunerEngineeringListenerD2Ev=0x09130018 _ZTV35CEngineeringAccessPresCtrlAmFmRadio=0x096e4b48 _ZN35CEngineeringAccessPresCtrlAmFmRadioC1EP26CEngineeringAccessListener=0x0894cc18 _ZN35CEngineeringAccessPresCtrlAmFmRadioD1Ev=0x0894ce48 _ZN35CEngineeringAccessPresCtrlAmFmRadioD0Ev=0x0894cd90 */
#include "CEngineeringAccessPresCtrlAmFmRadio.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d04d20");
extern const char sMSPHAmFmTunerProxyPtr[] __asm__("s_096e4c40");
extern const char sMSPHAmFmTunerEngineeringProxyPtr[] __asm__("s_096e4c64");

extern const char *const sAmFmPresCtrl __asm__("d_09a50404");
extern const char *const sAmFmClassName __asm__("d_09a5040c");
extern const char *const sAmFmIsNull __asm__("d_09a50408");

CEngineeringAccessPresCtrlAmFmRadio::CEngineeringAccessPresCtrlAmFmRadio(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHAMFMTunerProxyPtr(CSPHAMFMTunerProxy::createProxy(sAmFmPresCtrl)),
      mSPHAMFMTunerEngineeringProxyPtr(CSPHAMFMTunerEngineeringProxy::createProxy(sAmFmPresCtrl)),
      m_pendingKey(0),
      m_pendingValue(0),
      m_frequency(0),
      m_stationSlot(true)
{
    CHBTrace trace(&traceCtor);
    if (mSPHAMFMTunerProxyPtr == 0)
        trace.error(sMSPHAmFmTunerProxyPtr, sAmFmClassName, sAmFmIsNull);
    if (mSPHAMFMTunerEngineeringProxyPtr == 0)
        trace.error(sMSPHAmFmTunerEngineeringProxyPtr, sAmFmClassName, sAmFmIsNull);
    m_station.m_ids[0] = -1;
    m_station.m_ids[1] = -1;
    m_station.m_ids[2] = -1;
    m_station.m_ids[3] = -1;
    registerNotifications();
}

CEngineeringAccessPresCtrlAmFmRadio::~CEngineeringAccessPresCtrlAmFmRadio()
{
    unregisterNotifications();
    if (mSPHAMFMTunerProxyPtr)
        CSPHAMFMTunerProxy::releaseProxy(sAmFmPresCtrl);
    if (mSPHAMFMTunerEngineeringProxyPtr)
        CSPHAMFMTunerEngineeringProxy::releaseProxy(sAmFmPresCtrl);
}
