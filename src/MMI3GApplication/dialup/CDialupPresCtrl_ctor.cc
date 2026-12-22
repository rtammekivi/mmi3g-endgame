/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN14CSPHDialupStubC2Ev=0x09179008 _ZN14CSPHDialupStubD2Ev=0x09179034 _ZN14CHBDebugClientC2Ev=0x08075388 _ZN14CHBDebugClientD2Ev=0x080753b4 _ZN16CTelephonyClientC2EPKc=0x087307e0 _ZN16CTelephonyClientD2Ev=0x0873084c _ZN13CDialUpClientC2EPKc=0x08fdcd0c _ZN13CDialUpClientD2Ev=0x08fdcd78 _ZTV15CDialupPresCtrl=0x096a0cd0 _ZN15CDialupPresCtrlC1Ev=0x088cb894 _ZN15CDialupPresCtrlD1Ev=0x088cbb9c _ZN15CDialupPresCtrlD0Ev=0x088cbc84 */
#include "CDialupPresCtrl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d01590");
extern const char textStarted[] __asm__("s_096a1014");

CDialupPresCtrl::CDialupPresCtrl() : CTelephonyClient(telephonyName), CDialUpClient(phoneName)
{
    CHBTrace trace(&traceConstructor);
    instance = this;
    trace.info(textStarted);
    CTelephonyClient::request(0xc0000004, 1);
    CTelephonyClient::request(0xc0000000, 1);
}

CDialupPresCtrl::~CDialupPresCtrl()
{
    instance = 0;
}
