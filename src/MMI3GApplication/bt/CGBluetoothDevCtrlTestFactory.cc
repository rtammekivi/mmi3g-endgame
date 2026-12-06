/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CBTCfgBasenwEj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CBTCfgAC1Ev=0x08f8e240 _ZN7CBTCfgBC1Eii=0x08f8e4c8 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCfgA __asm__("d_09d771ec");
extern const CHBTraceInfo traceCfgB __asm__("d_09d771e0");
extern const char msgCfgMissing[] __asm__("s_0993e124");

struct CBTCfgBase {
    static void *operator new(unsigned) throw();
};

struct CBTCfgA : CBTCfgBase {
    CBTCfgA();
    int m_0;
};

struct CBTCfgB : CBTCfgBase {
    CBTCfgB(int a, int b);
    int m_0[3];
};

CBTCfgA *createCfgA(void *self) __asm__("FUN_08f8e258");
CBTCfgA *createCfgA(void *self)
{
    CHBTrace trace(&traceCfgA);
    trace.warning(msgCfgMissing);
    return new CBTCfgA;
}

CBTCfgB *createCfgB(void *self, int a, int b) __asm__("FUN_08f8e300");
CBTCfgB *createCfgB(void *self, int a, int b)
{
    CHBTrace trace(&traceCfgB);
    trace.warning(msgCfgMissing);
    return new CBTCfgB(a, b);
}
