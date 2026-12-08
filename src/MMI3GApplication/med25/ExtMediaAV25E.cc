/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9L084244d0C1Ei=0x08424ad8 _ZN9L084244d0D1Ev=0x08424b08 */
#include "CHBClientBase.h"
#include "CHBTrace.h"

struct L084244d0 {
    int a[3];
    L084244d0(int);
    ~L084244d0();
};

struct F084244d0 {
    void t0(const L084244d0 &) __asm__("FUN_08420028");
    void t1() __asm__("FUN_0842162c");
    void t2() __asm__("FUN_084214ec");
    void t3(const L084244d0 &) __asm__("FUN_0841fedc");
    void t4() __asm__("FUN_08421124");
    void t5() __asm__("FUN_08420ddc");
    void t6() __asm__("FUN_08420f80");
    void t7() __asm__("FUN_08420af4");
    void t8() __asm__("FUN_084209b0");
    void t9() __asm__("FUN_08420c38");
};

struct S084244d0 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    F084244d0 *m_16;
    int m_20;
};

struct M084244d0 {
    char pad[26];
    unsigned short m_26;
};

extern const CHBTraceInfo ti084244d0 __asm__("d_09cdb69c");
extern const char *gname084244d0 __asm__("d_09cdb694");
extern const char file084244d0[] __asm__("s_0950f0d8");
extern const char err084244d0[] __asm__("s_0950f0f4");
extern const char expr084244d0[] __asm__("s_0950f11c");
extern const char i0_084244d0[] __asm__("s_0950f144");
extern const char i1_084244d0[] __asm__("s_0950f154");
extern const char i2_084244d0[] __asm__("s_0950f164");
extern const char i3_084244d0[] __asm__("s_0950f180");
extern const char i4_084244d0[] __asm__("s_0950f19c");
extern const char expr2_084244d0[] __asm__("s_0950f1b0");
int g_084244d0(int) __asm__("FUN_0850a1b4");
int *h_084244d0(int) __asm__("FUN_08c57118");
int g2_084244d0(int) __asm__("FUN_0850a0ac");
int k_084244d0(int) __asm__("FUN_0809d03c");
int eq_084244d0(const char *, const char *) __asm__("FUN_0806d7e8");
void assert_084244d0(int, const char *, const char *) __asm__("FUN_0807eea8");
void dflt_084244d0(S084244d0 *, M084244d0 *) __asm__("FUN_0840af28");

void f084244d0(S084244d0 *self, M084244d0 *m) __asm__("FUN_084244d0");
void f084244d0(S084244d0 *self, M084244d0 *m)
{
    CHBTrace t(&ti084244d0);
    switch (m->m_26) {
    case 0xc20:
        break;
    case 0xf00:
        self->m_16->t0(L084244d0(1));
        if (eq_084244d0(gname084244d0, (const char *)h_084244d0(g_084244d0(self->m_20) + 0x1a8)))
            self->m_16->t1();
        else {
            hbAssertFailed(61, file084244d0);
            t.error(err084244d0, *h_084244d0(g_084244d0(self->m_20) + 0x1a8) + 17);
            self->m_16->t2();
        }
        break;
    case 0xc5d:
        self->m_16->t3(L084244d0(2));
        break;
    case 0xc01:
        assert_084244d0(88, file084244d0, expr084244d0);
        goto def;
    case 0xc00:
        self->m_16->t4();
        switch (k_084244d0(g2_084244d0(self->m_20) + 0x1a8)) {
        case 0:
            t.info(i0_084244d0);
            self->m_16->t5();
            break;
        case 1:
            t.info(i1_084244d0);
            self->m_16->t6();
            break;
        case 2:
            t.info(i2_084244d0);
            self->m_16->t7();
            break;
        case 3:
            t.info(i3_084244d0);
            self->m_16->t8();
            break;
        case 0xff:
            t.info(i4_084244d0);
            self->m_16->t9();
            break;
        default:
            assert_084244d0(118, file084244d0, expr2_084244d0);
        }
        break;
    default:
    def:
        dflt_084244d0(self, m);
    }
}
