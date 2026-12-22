/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 memset=0x0804b7cc _ZN26CSPAudioManagementListenerC2Ev=0x083967d0 _ZN26CSPAudioManagementListenerD2Ev=0x083967f4 _ZN25CSPHAMEngineeringListenerC2Ev=0x09129b30 _ZN25CSPHAMEngineeringListenerD2Ev=0x09129b54 _ZN27CSPHAudioManagementListenerC2Ev=0x091324d0 _ZN27CSPHAudioManagementListenerD2Ev=0x091324f4 _ZN34CSPHMediaRecorderDiagnosisListenerC2Ev=0x09193cf0 _ZN34CSPHMediaRecorderDiagnosisListenerD2Ev=0x09193d14 _ZN17CSPHSoundListenerC2Ev=0x091ae614 _ZN17CSPHSoundListenerD2Ev=0x091ae638 _ZTV41CEngineeringAccessPresCtrlAudioManagement=0x096dac44 _ZN41CEngineeringAccessPresCtrlAudioManagementC1EP26CEngineeringAccessListener=0x0893893c _ZN41CEngineeringAccessPresCtrlAudioManagementD1Ev=0x08938d34 _ZN41CEngineeringAccessPresCtrlAudioManagementD0Ev=0x08938bf0 */
#include "CEngineeringAccessPresCtrlAudioManagement.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d048e8");
extern const char sAudioManagementDevCtrl[] __asm__("s_096dacf4");
extern const char sAudioManagementPresCtrl[] __asm__("s_096dad0c");
extern const char sMediaRecorderPresCtrl[] __asm__("s_096dad24");
extern const char sConstructorMSPAudioManagementProxyPtrIsNull[] __asm__("s_096dad3c");
extern const char sCpp[] __asm__("s_096dada0");
extern const char sConstructorMSPHSoundProxyPtrIsNull[] __asm__("s_096dadd0");
extern const char sConstructorMSPHAMEngineeringProxyPtrIsNull[] __asm__("s_096dae2c");
extern const char sConstructorMSPHAudioManagementProxyPtrIsNull[] __asm__("s_096dae90");
extern const char sConstructorMSPHMediaRecorderDiagnosisProxyPtrIsNull[] __asm__("s_096daef4");

CEngineeringAccessPresCtrlAudioManagement::CEngineeringAccessPresCtrlAudioManagement(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPAudioManagementProxyPtr(CSPAudioManagementProxy::createProxy(sAudioManagementDevCtrl)),
      mSPHSoundProxyPtr(CSPHSoundProxy::createProxy(sAudioManagementPresCtrl)),
      mSPHAMEngineeringProxyPtr(CSPHAMEngineeringProxy::createProxy(sAudioManagementPresCtrl)),
      mSPHAudioManagementProxyPtr(CSPHAudioManagementProxy::createProxy(sAudioManagementPresCtrl)),
      mSPHMediaRecorderDiagnosisProxyPtr(CSPHMediaRecorderDiagnosisProxy::createProxy(sMediaRecorderPresCtrl)),
      m_200(0),
      m_204(0),
      m_208(0),
      m_limits()
{

    CHBTrace trace(&traceCtor);
    if (mSPAudioManagementProxyPtr == 0)
        trace.error(sConstructorMSPAudioManagementProxyPtrIsNull);
    if (mSPAudioManagementProxyPtr == 0)
        hbAssertFailed(86, sCpp);
    if (mSPHSoundProxyPtr == 0)
        trace.error(sConstructorMSPHSoundProxyPtrIsNull);
    if (mSPHSoundProxyPtr == 0)
        hbAssertFailed(91, sCpp);
    if (mSPHAMEngineeringProxyPtr == 0)
        trace.error(sConstructorMSPHAMEngineeringProxyPtrIsNull);
    if (mSPHAMEngineeringProxyPtr == 0)
        hbAssertFailed(96, sCpp);
    if (mSPHAudioManagementProxyPtr == 0)
        trace.error(sConstructorMSPHAudioManagementProxyPtrIsNull);
    if (mSPHAudioManagementProxyPtr == 0)
        hbAssertFailed(101, sCpp);
    if (mSPHMediaRecorderDiagnosisProxyPtr == 0)
        trace.error(sConstructorMSPHMediaRecorderDiagnosisProxyPtrIsNull);
    if (mSPHMediaRecorderDiagnosisProxyPtr == 0)
        hbAssertFailed(107, sCpp);
    registerNotifications();
}

CEngineeringAccessPresCtrlAudioManagement::~CEngineeringAccessPresCtrlAudioManagement()
{
    unregisterNotifications();
    CSPAudioManagementProxy::releaseProxy(sAudioManagementDevCtrl);
    CSPHSoundProxy::releaseProxy(sAudioManagementPresCtrl);
    CSPHAMEngineeringProxy::releaseProxy(sAudioManagementPresCtrl);
    CSPHAudioManagementProxy::releaseProxy(sAudioManagementPresCtrl);
    CSPHMediaRecorderDiagnosisProxy::releaseProxy(sMediaRecorderPresCtrl);
}
