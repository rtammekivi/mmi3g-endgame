/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN30CEngineeringAccessPresCtrlBaseC2EP26CEngineeringAccessListener=0x08953b10 _ZN30CEngineeringAccessPresCtrlBaseD2Ev=0x08953a78 _ZN26CSGDTCPParamLoaderListenerC2Ev=0x08524e8c _ZN26CSGDTCPParamLoaderListenerD2Ev=0x08524eb0 _ZN16CSGOnOffListenerC2Ev=0x0876c280 _ZN16CSGOnOffListenerD2Ev=0x0876c2a4 _ZN25CSPHAMEngineeringListenerC2Ev=0x09129b30 _ZN25CSPHAMEngineeringListenerD2Ev=0x09129b54 _ZN17CSPHOnOffListenerC2Ev=0x08769010 _ZN17CSPHOnOffListenerD2Ev=0x08769034 _ZN32CSPHSelfDiagnosisTriggerListenerC2Ev=0x091a545c _ZN32CSPHSelfDiagnosisTriggerListenerD2Ev=0x091a5480 _ZN28CSPHSplashscreenCtrlListenerC2Ev=0x088d4204 _ZN28CSPHSplashscreenCtrlListenerD2Ev=0x088d4228 _ZN22CSPHWavePlayerListenerC2Ev=0x091c6ef8 _ZN22CSPHWavePlayerListenerD2Ev=0x091c6f1c _ZN22CSPSwdlDevCtrlListenerC2Ev=0x086c3d20 _ZN22CSPSwdlDevCtrlListenerD2Ev=0x086c3d44 _ZTV32CEngineeringAccessPresCtrlSystem=0x096e008c _ZN32CEngineeringAccessPresCtrlSystemC1EP26CEngineeringAccessListener=0x089428b4 _ZN32CEngineeringAccessPresCtrlSystemD1Ev=0x08942f40 _ZN32CEngineeringAccessPresCtrlSystemD0Ev=0x08942d04 */
#include "CEngineeringAccessPresCtrlSystem.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d04afc");
extern const char sAudioManagementPresCtrl[] __asm__("s_096e021c");
extern const char sSystemTonePresCtrl[] __asm__("s_096e0234");
extern const char sOnOffDevCtrl[] __asm__("s_096e0248");
extern const char sOnOffPresCtrl[] __asm__("s_096e0258");
extern const char sSoftwareDownloadPresCtrl[] __asm__("s_096e0268");
extern const char sDTCPDevCtrl[] __asm__("s_096e0284");
extern const char sSelfDiagnosisTrigger[] __asm__("s_096e0290");
extern const char sDtcCollector[] __asm__("s_096e02a8");
extern const char sDisplayManagementPresCtrl[] __asm__("s_096e02b8");
extern const char sConstructorMSPHAMEngineeringProxyPtrIsNull[] __asm__("s_096e02d4");
extern const char sCpp[] __asm__("s_096e032c");
extern const char sConstructorMSPHWavePlayerProxyPtrIsNull[] __asm__("s_096e0354");
extern const char sConstructorMSGOnOffProxyPtrIsNull[] __asm__("s_096e03ac");
extern const char sConstructorMSPHOnOffProxyPtrIsNull[] __asm__("s_096e03fc");
extern const char sConstructorMSPSwdlDevCtrlProxyPtrIsNull[] __asm__("s_096e044c");
extern const char sConstructorMSGDTCPParamLoaderProxyPtrIsNull[] __asm__("s_096e04a4");
extern const char sConstructorMSPHDtcCollectorProxyPtrIsNull[] __asm__("s_096e0500");
extern const char sConstructorMSPHSelfDiagnosisTriggerProxyPtrIsNull[] __asm__("s_096e0558");
extern const char sConstructorMSplashScreenProxyPtrIsNull[] __asm__("s_096e05b8");

CEngineeringAccessPresCtrlSystem::CEngineeringAccessPresCtrlSystem(CEngineeringAccessListener *listener)
    : CEngineeringAccessPresCtrlBase(listener),
      mSPHAMEngineeringProxyPtr(CSPHAMEngineeringProxy::createProxy(sAudioManagementPresCtrl)),
      mSPHWavePlayerProxyPtr(CSPHWavePlayerProxy::createProxy(sSystemTonePresCtrl)),
      mSGOnOffProxyPtr(CSGOnOffProxy::createProxy(sOnOffDevCtrl)),
      mSPHOnOffProxyPtr(CSPHOnOffProxy::createProxy(sOnOffPresCtrl)),
      mSPSwdlDevCtrlProxyPtr(CSPSwdlDevCtrlProxy::createProxy(sSoftwareDownloadPresCtrl)),
      mSGDTCPParamLoaderProxyPtr(CSGDTCPParamLoaderProxy::createProxy(sDTCPDevCtrl)),
      mSPHSelfDiagnosisTriggerProxyPtr(CSPHSelfDiagnosisTriggerProxy::createProxy(sSelfDiagnosisTrigger)),
      mSPHDtcCollectorProxyPtr(CSPHDtcCollectorProxy::createProxy(sDtcCollector)),
      mSPHSplashscreenCtrlProxyPtr(CSPHSplashscreenCtrlProxy::createProxy(sDisplayManagementPresCtrl)),
      m_returnObject(0),
      m_268(10),
      m_272(0),
      m_uptimeRequests(0),
      m_280(0),
      m_284(0)
{
    CHBTrace trace(&traceCtor);
    if (mSPHAMEngineeringProxyPtr == 0)
        trace.error(sConstructorMSPHAMEngineeringProxyPtrIsNull);
    if (mSPHAMEngineeringProxyPtr == 0)
        hbAssertFailed(124, sCpp);
    if (mSPHWavePlayerProxyPtr == 0)
        trace.error(sConstructorMSPHWavePlayerProxyPtrIsNull);
    if (mSPHWavePlayerProxyPtr == 0)
        hbAssertFailed(130, sCpp);
    if (mSGOnOffProxyPtr == 0)
        trace.error(sConstructorMSGOnOffProxyPtrIsNull);
    if (mSGOnOffProxyPtr == 0)
        hbAssertFailed(136, sCpp);
    if (mSPHOnOffProxyPtr == 0)
        trace.error(sConstructorMSPHOnOffProxyPtrIsNull);
    if (mSPHOnOffProxyPtr == 0)
        hbAssertFailed(142, sCpp);
    if (mSPSwdlDevCtrlProxyPtr == 0)
        trace.error(sConstructorMSPSwdlDevCtrlProxyPtrIsNull);
    if (mSPSwdlDevCtrlProxyPtr == 0)
        hbAssertFailed(147, sCpp);
    if (mSGDTCPParamLoaderProxyPtr == 0)
        trace.error(sConstructorMSGDTCPParamLoaderProxyPtrIsNull);
    if (mSGDTCPParamLoaderProxyPtr == 0)
        hbAssertFailed(152, sCpp);
    if (mSPHDtcCollectorProxyPtr == 0)
        trace.error(sConstructorMSPHDtcCollectorProxyPtrIsNull);
    if (mSPHDtcCollectorProxyPtr == 0)
        hbAssertFailed(158, sCpp);
    if (mSPHSelfDiagnosisTriggerProxyPtr == 0)
        trace.error(sConstructorMSPHSelfDiagnosisTriggerProxyPtrIsNull);
    if (mSPHSelfDiagnosisTriggerProxyPtr == 0)
        hbAssertFailed(164, sCpp);
    if (mSPHSplashscreenCtrlProxyPtr == 0)
        trace.error(sConstructorMSplashScreenProxyPtrIsNull);
    if (mSPHSplashscreenCtrlProxyPtr == 0)
        hbAssertFailed(170, sCpp);
    registerNotifications();
}

CEngineeringAccessPresCtrlSystem::~CEngineeringAccessPresCtrlSystem()
{
    unregisterNotifications();
    CSPHAMEngineeringProxy::releaseProxy(sAudioManagementPresCtrl);
    CSPHWavePlayerProxy::releaseProxy(sSystemTonePresCtrl);
    CSGOnOffProxy::releaseProxy(sOnOffDevCtrl);
    CSPHOnOffProxy::releaseProxy(sOnOffPresCtrl);
    CSPSwdlDevCtrlProxy::releaseProxy(sSoftwareDownloadPresCtrl);
    CSGDTCPParamLoaderProxy::releaseProxy(sDTCPDevCtrl);
    CSPHSelfDiagnosisTriggerProxy::releaseProxy(sSelfDiagnosisTrigger);
    if (mSPHSplashscreenCtrlProxyPtr)
        CSPHSplashscreenCtrlProxy::releaseProxy(sDisplayManagementPresCtrl);
    delete m_returnObject;
    CSPHDtcCollectorProxy::releaseProxy(sDtcCollector);
}
