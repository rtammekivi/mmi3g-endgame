/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN14CMounterThreadC1EP11CBase1c4BrwPKc=0x0881ea38 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo tr_09cfc4b8 __asm__("d_09cfc4b8");
extern const char str_09652f04[] __asm__("s_09652f04");
extern const char str_096524d0[] __asm__("s_096524d0");
extern const char str_09653090[] __asm__("s_09653090");
extern const char str_096530b8[] __asm__("s_096530b8");
extern const char str_096530e8[] __asm__("s_096530e8");

struct CBase0Brw {
    char pad[0x1c4];
};

struct CBase1c4Brw {
    int m_0;
};

struct CMounterThread {
    char m[28];
    CMounterThread(CBase1c4Brw *, const char *);
};

extern "C" const char *F0881f348(void *) __asm__("FUN_0881f348");
extern "C" void F08811d98(void *) __asm__("FUN_08811d98");
extern "C" void hbAssert(int, const char *) __asm__("FUN_08084cfc");
extern "C" int F08822000(void *) __asm__("FUN_08822000");
extern "C" void F0881e7c4(CMounterThread *, int) __asm__("FUN_0881e7c4");
extern "C" void F0881e4e0(void *, int) __asm__("FUN_0881e4e0");
extern "C" void F08094afc(void *, int, int) __asm__("FUN_08094afc");

struct CBrowserPC : CBase0Brw, CBase1c4Brw {
    char m_1c8[0x3a8 - 0x1c8];
    int m_3a8;
    char pad1[0x3b4 - 0x3ac];
    char m_3b4[0x438 - 0x3b4];
    char m_438[0x4e8 - 0x438];
    char m_4e8[0x4f8 - 0x4e8];
    int m_4f8;
    CMounterThread *m_4fc;
    void f0881456c() __asm__("FUN_0881456c");
};

static inline CMounterThread *mkMounter(CBase1c4Brw *cb) {
    return new CMounterThread(cb, str_09653090);
}

extern "C" void FUN_0881456c(CBrowserPC *self) {
    CHBTrace trace(&tr_09cfc4b8);
    CHBString name(F0881f348(self->m_438));
    if (trace.isEnabled(64))
        trace.debug(str_09652f04, name.c_str());
    F08811d98(self);
    if (self->m_4fc != 0)
        hbAssert(0x532, str_096524d0);
    self->m_4fc = mkMounter(self);
    if (F08822000(self->m_3b4)) {
        trace.info(str_096530b8);
        F0881e7c4(self->m_4fc, 1);
    } else {
        trace.info(str_096530e8);
        if (self->m_3a8 == 0)
            F0881e4e0(self->m_1c8, 8);
        else
            F08094afc(self->m_4e8, self->m_4f8, 1);
    }
}
