/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/telephony */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZTV12CTTSPresCtrl=0x0970f720 _ZN12CTTSPresCtrlC1Ev=0x089a801c _ZN12CTTSPresCtrlD1Ev=0x089a7e5c _ZN12CTTSPresCtrlD0Ev=0x089a7c44 _ZN16CTTSPresCtrlBaseC2Ev=0x091bc044 _ZN16CTTSPresCtrlBaseD2Ev=0x091bbfe4 _ZN19CTTSRequestListenerC2Ev=0x08075388 _ZN19CTTSRequestListenerD2Ev=0x080753b4 _ZN19CSwdlDeviceConsumerC2Ev=0x086c3d20 _ZN19CSwdlDeviceConsumerD2Ev=0x086c3d44 _ZN15CHddMgrConsumerC2Ev=0x0852ce94 _ZN15CHddMgrConsumerD2Ev=0x0852ceb8 _ZN18CTTSDeviceConsumerC2Ev=0x087386a8 _ZN18CTTSDeviceConsumerD2Ev=0x087386cc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN7CTTSJobC1Ev=0x089a7588 _ZN7CTTSJobD1Ev=0x089a759c _ZN8CTelListI7CTTSJobEC1Ev=0x089a75b4 _ZN8CTelListI7CTTSJobED1Ev=0x089a7b9c _ZN8CHBMutexD1Ev=0x080847ec _ZN8CHBTimerD1Ev=0x08094ab4 _ZN24CTTSNotificationConsumerD1Ev=0x089abf40 _ZN19CTTSPersistenceDataD1Ev=0x089ab8b8 _ZN16CTTSAudioHandlerD1Ev=0x089abc38 _ZN8CHBMutexC1Eii=0x080847d8 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN24CTTSNotificationConsumerC1EP12CTTSPresCtrl=0x089abea0 _ZN19CTTSPersistenceDataC1EP12CTTSPresCtrl=0x089ab990 _ZN16CTTSAudioHandlerC1EP12CTTSPresCtrl=0x089abbc0 */

#include "CTTSPresCtrl.h"

extern const CHBTraceInfo d_09d07e78 __asm__("d_09d07e78");
extern const char s_0970fba4[] __asm__("s_0970fba4");
extern const char s_0970fbc0[] __asm__("s_0970fbc0");
extern const char s_0970fbd0[] __asm__("s_0970fbd0");
extern const char s_0970fbdc[] __asm__("s_0970fbdc");
extern const char s_0970fbe8[] __asm__("s_0970fbe8");

CTTSPresCtrl::CTTSPresCtrl()
    : m_consumer(this), m_persistence(this), m_audioHandler(this), m_swdlDevice(CSwdlDevice::attach(s_0970fba4)),
      m_speechIoDevice(CSpeechIoDevice::attach(s_0970fbc0)), m_hddMgr(CHddMgr::attach(s_0970fbd0)),
      m_ttsDevice(CTTSDeviceCtrl::attach(s_0970fbdc)), m_state(TTSSTATE_IDLE), m_role(ROLENAME_TTS1), m_roleSet(0),
      m_currentParameter(TTSPAR_NONE), m_requestId(UPD_ID_NOP), m_initializing(1), m_repeat(0), m_hddAttached(0),
      m_jobMutex(1, 0), m_jobTimer(this)
{
    CHBTrace trace(&d_09d07e78);
    trace.info(s_0970fbe8);
    s_instance = this;
    m_hddMgr->subscribe(HDD_NOTIFY_STATE, this);
    m_swdlDevice->subscribe(SWDL_NOTIFY_STATE, this);
    m_ttsDevice->subscribe(TTS_NOTIFY_LANGUAGES, this);
    CSpeechIoDevice::start(s_0970fbc0);
}

CTTSPresCtrl::~CTTSPresCtrl()
{
    m_swdlDevice->unsubscribe(this);
    m_swdlDevice->detach();
    m_ttsDevice->unsubscribe(this);
    m_ttsDevice->detach();
    m_speechIoDevice->detach();
    s_instance = 0;
}
