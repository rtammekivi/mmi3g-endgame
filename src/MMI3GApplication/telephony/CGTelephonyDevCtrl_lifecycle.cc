/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZTV18CGTelephonyDevCtrl=0x0950bbb4 _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN20CTelephonyStubAccessC2Ev=0x0846c488 _ZN20CTelephonyStubAccessD2Ev=0x0846c37c _ZN16CMostEventClientC2Ev=0x080b44a4 _ZN16CMostEventClientD2Ev=0x080b43a4 _ZN18CGTelephonyDevCtrlC1EP17CTelephonyFactory=0x08419684 _ZN18CGTelephonyDevCtrlD0Ev=0x08419468 _ZN18CGTelephonyDevCtrlD1Ev=0x08419534 _ZN18CGTelephonyDevCtrlD2Ev=0x084195dc */
#include "CGTelephonyDevCtrl.h"

extern int telephonyDevCtrlVersion __asm__("d_09cdb534");
extern CGTelephonyDevCtrl *telephonyDevCtrl __asm__("d_09a3778c");

CGTelephonyDevCtrl::CGTelephonyDevCtrl(CTelephonyFactory *factory) : m_fsm(0), m_factory(factory)
{
    telephonyDevCtrlVersion = 42;
    telephonyDevCtrl = this;
    CMostDispatcher::instance()->add(telephonyEventId(), this);
}
