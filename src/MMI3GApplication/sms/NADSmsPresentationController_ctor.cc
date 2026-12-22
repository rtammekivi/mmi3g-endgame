/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN28NADSmsPresentationControllerC1Ev=0x0895f1fc _ZTV28NADSmsPresentationController=0x096eabfc _ZN17CSPHSMSClientBaseC2EPv=0x091a6264 _ZN23CSPSmsForBthsClientBaseC2EPv=0x0895d1e4 _ZN23CSPHBluetoothClientBaseC2EPv=0x0913334c _ZN14CConsoleClientC2Ev=0x08075388 _ZN25CBluetoothServiceAcceptorC1Ev=0x09132ff4 */
#include "NADSmsPresentationController.h"

extern const CHBTraceInfo traceCtor __asm__("d_09d0560c");
extern const char sNADSmsPresentationController[] __asm__("s_096eae34");
extern const char sBluetoothPresCtrl[] __asm__("s_096eae54");
extern const char sInitTraceClientCallbackServer[] __asm__("s_096eae68");

extern NADSmsPresentationController *sInstance __asm__("d_09a50440");

NADSmsPresentationController::NADSmsPresentationController()
    : CSPHSMSClientBase((void *)sNADSmsPresentationController),
      CSPSmsForBthsClientBase((void *)sNADSmsPresentationController),
      CSPHBluetoothClientBase((void *)sBluetoothPresCtrl)
{
    CHBTrace trace(&traceCtor);
    trace.info(sInitTraceClientCallbackServer);
    sInstance = this;
    CSPHSMSClientBase::request(0xc0000000, true);
    CSPHSMSClientBase::request(0xc0000003, true);
    CSPHSMSClientBase::request(0xc0000002, true);
    CSPHSMSClientBase::request(0xc0000004, true);
    CSPSmsForBthsClientBase::request(0xc0000000, true);
    CSPSmsForBthsClientBase::request(0x80000003, true);
    CSPHSMSClientBase::request(0xc0000005, true);
    CSPHSMSClientBase::request(0xc0000001, true);
    CSPHSMSClientBase::request(0xc0000006, true);
    CSPHBluetoothClientBase::request(0xc0000009, true);
}
