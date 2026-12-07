/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mme */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 */
#pragma interface
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

extern const CHBTraceInfo t0877e6a4 __asm__("d_09cf83fc");
extern const char m1a0877e6a4[] __asm__("s_095ed914");
extern const char m1b0877e6a4[] __asm__("s_095ed938");
extern const char m2a0877e6a4[] __asm__("s_095ed958");
extern const char m2b0877e6a4[] __asm__("s_095ed984");
extern const char m3a0877e6a4[] __asm__("s_095ed9b0");
extern const char m3b0877e6a4[] __asm__("s_095ed9d4");
extern const char m0877e6a4[] __asm__("s_095ed9f4");

struct Mgr0877e6a4 {
    int apply(void *a, int *mode) __asm__("FUN_087ae1d0");
};

int handle0877e6a4(CPMMEPlayerPresCtrl *p) __asm__("FUN_0877bb30");
Mgr0877e6a4 *mgr0877e6a4(int h) __asm__("FUN_087ae0b0");

int CPMMEPlayerPresCtrl::applyMode()
{
    CHBTrace trace(&t0877e6a4);
    Mgr0877e6a4 *mgr = mgr0877e6a4(handle0877e6a4(this));
    switch (m_8e0) {
    case 1:
        trace.info(m1a0877e6a4);
        if (!mgr->apply((char *)this + 0x3c0, &m_8e0)) {
            trace.info(m1b0877e6a4);
            return 0;
        }
        break;
    case 2:
        trace.info(m2a0877e6a4);
        resetMode();
        if (!mgr->apply((char *)this + 0x3c0, &m_8e0)) {
            trace.info(m2b0877e6a4);
            return 0;
        }
        break;
    case 3:
        trace.info(m3a0877e6a4);
        if (!mgr->apply((char *)this + 0x3c0, &m_8e0)) {
            trace.info(m3b0877e6a4);
            return 0;
        }
        break;
    default:
        trace.info(m0877e6a4, m_8e0);
        break;
    }
    return 1;
}
