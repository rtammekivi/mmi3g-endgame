/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN29CSelfDiagnosisTriggerPresCtrlC1Ev=0x0895cee8 _ZN29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc88 _ZN29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895cae4 _ZTV29CSelfDiagnosisTriggerPresCtrl=0x096ea2a8 _ZN25CSelfDiagnosisTriggerStubC2Ev=0x091a482c _ZN25CSelfDiagnosisTriggerStubD2Ev=0x091a4860 _ZN33CSGTelephonyDevicePhoneClientBaseC2EPv=0x08fe0c70 _ZN33CSGTelephonyDevicePhoneClientBaseD2Ev=0x08fe0cdc _ZN27CSGErrorMemoryAppClientBaseC2EPv=0x09029b84 _ZN27CSGErrorMemoryAppClientBaseD2Ev=0x09029bf0 _ZN20CErrorMemoryListenerC2Ev=0x0902da20 _ZN20CErrorMemoryListenerD2Ev=0x0902da4c _ZN14CConsoleClientC2Ev=0x08075388 _ZN14CConsoleClientD2Ev=0x080753b4 _ZN15CHBTimerHandlerC2Ev=0x0808581c _ZN15CHBTimerHandlerD2Ev=0x080857fc _ZN8CHBTimerC1EP15CHBTimerHandler=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN14CErrorCodeListC1Ev=0x08073e7c _ZN14CErrorCodeListD1Ev=0x0804d504 _ZThn124_N29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc7c _ZThn124_N29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895cad8 _ZThn140_N29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc6c _ZThn140_N29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895cac8 _ZThn152_N29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc5c _ZThn152_N29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895cab8 _ZThn168_N29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc4c _ZThn168_N29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895caa8 _ZThn180_N29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc3c _ZThn180_N29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895ca98 _ZThn288_N29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc2c _ZThn288_N29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895ca88 _ZThn308_N29CSelfDiagnosisTriggerPresCtrlD1Ev=0x0895cc1c _ZThn308_N29CSelfDiagnosisTriggerPresCtrlD0Ev=0x0895ca78 */
#include "CSelfDiagnosisTriggerPresCtrl.h"

extern const char sNADPhone[] __asm__("s_096ea78c");
extern const char sErrorMemory[] __asm__("s_096ea798");
extern const char sSelfDiagnosisTrigger[] __asm__("s_096ea700");

CSelfDiagnosisTriggerPresCtrl::CSelfDiagnosisTriggerPresCtrl()
    : CSGTelephonyDevicePhoneClientBase((void *)sNADPhone),
      CSGErrorMemoryAppClientBase((void *)sErrorMemory),
      m_timer(0),
      m_seconds(0),
      m_pending(0),
      m_firstState(0),
      m_openStatus(2),
      m_shortStatus(2)
{
    CErrorCodeList codes;
    CSelfDiagnosisTriggerStub::updateTriggerMode(1);
    CSelfDiagnosisTriggerStub::updateDiagMode(1);
    codes.append(DTC_ANTENNA_SHORT);
    codes.append(DTC_ANTENNA_OPEN);
    registerTrigger(codes, sSelfDiagnosisTrigger);
    m_timer = new CHBTimer(this);
}

CSelfDiagnosisTriggerPresCtrl::~CSelfDiagnosisTriggerPresCtrl()
{
    unregisterTrigger(sSelfDiagnosisTrigger);
    if (m_timer) {
        m_timer->stop();
        delete m_timer;
        m_timer = 0;
    }
}
