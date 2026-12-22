/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGNavDevRGSMC2ERK9CHBStringP12CGNavDevCtrl=0x08d74638 _ZN20CGNavDevRouteHandlesC1Ev=0x08099b5c _ZN22CGNavDevRGAlternativSMC1EP12CGNavDevCtrl=0x08d71e44 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CNavRouteC1Ev=0x0833eed4 _ZTV22CGNavDevRGAlternativSM=0x0983eb40 */
#include "CGNavDevRGAlternativSM.h"

extern const char s_cGNavDevRGAlternativSM[] __asm__("s_0983f11c");

CGNavDevRGAlternativSM::CGNavDevRGAlternativSM(CGNavDevCtrl *controller)
    : CGNavDevRGSM(s_cGNavDevRGAlternativSM, controller), m_isCalculation(0), m_calculatedRouteHandle(0), m_isExclusive(1), m_isStartByHandle(0), m_options(0), m_isKillingRoute(0)
{
}
