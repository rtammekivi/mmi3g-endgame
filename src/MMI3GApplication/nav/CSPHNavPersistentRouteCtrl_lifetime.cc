/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN18CNavDeviceListenerC2Ev=0x08108aec _ZN18CNavDeviceListenerD2Ev=0x08108b10 _ZN15CNavAppListenerC2Ev=0x08178e28 _ZN15CNavAppListenerD2Ev=0x08178e4c _ZN23CNavRouteMemoryListenerC2Ev=0x08dcd274 _ZN23CNavRouteMemoryListenerD2Ev=0x08dcd298 _ZTV26CSPHNavPersistentRouteCtrl=0x0956cf88 _ZN23CCountryTranslationListC1Ev=0x08586264 _ZN23CCountryTranslationListD1Ev=0x085863b0 _ZN20CPersistentRouteDataC1EP19CPersistentRouteFSM=0x085a35c8 _ZN19CPersistentRouteFSMC1EP26CSPHNavPersistentRouteCtrlP15CRoutePresenter=0x0859be08 _ZN26CSPHNavPersistentRouteCtrlC1EP15CRoutePresenter=0x08586540 _ZN26CSPHNavPersistentRouteCtrlD1Ev=0x085864c0 _ZN26CSPHNavPersistentRouteCtrlD0Ev=0x08586420 _ZThn16_N26CSPHNavPersistentRouteCtrlD1Ev=0x085864b4 _ZThn16_N26CSPHNavPersistentRouteCtrlD0Ev=0x08586414 _ZThn32_N26CSPHNavPersistentRouteCtrlD1Ev=0x085864a8 _ZThn32_N26CSPHNavPersistentRouteCtrlD0Ev=0x08586408 */
#include "CSPHNavPersistentRouteCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sNavDevCtrl[] __asm__("s_0956d1ec");
extern const char sNavAppCtrl[] __asm__("s_0956d1f8");
extern const char sNavRMPRCtrl[] __asm__("s_0956d204");
extern const char sCSPHNavPersistentRouteCtrlCpp[] __asm__("s_0956d210");

CSPHNavPersistentRouteCtrl::~CSPHNavPersistentRouteCtrl()
{
    delete m_fsm;
    delete m_data;
}

CSPHNavPersistentRouteCtrl::CSPHNavPersistentRouteCtrl(CRoutePresenter *presenter)
    : m_deviceCtrl(CNavDeviceCtrl::getInstance(sNavDevCtrl)),
      m_appCtrl(CNavAppCtrl::getInstance(sNavAppCtrl)),
      m_routeMemoryCtrl(CNavRouteMemoryCtrl::getInstance(sNavRMPRCtrl)),
      m_presenter(presenter),
      m_fsm(new CPersistentRouteFSM(this, m_presenter)),
      m_data(new CPersistentRouteData(m_fsm)),
      m_isRequestPending(0),
      m_isEtcOperable(0),
      m_navIdIndex(-1),
      m_translationIndex(-1)
{
    if (m_fsm == 0)
        hbAssertFailed(45, sCSPHNavPersistentRouteCtrlCpp);
    if (m_data == 0)
        hbAssertFailed(46, sCSPHNavPersistentRouteCtrlCpp);
    m_data->start();
    m_fsm->setData(m_data);
    m_data->m_isEveryNavIDAvailable = 1;
    m_data->m_isEveryCountryTranslated = 1;
    m_appCtrl->request(0xc0000000, this);
    m_routeMemoryCtrl->request(0xc0000004, this);
    m_routeMemoryCtrl->request(0xc0000001, this);
}
