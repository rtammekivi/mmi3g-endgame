/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN5O606CC1EPv=0x0807d454 _ZN5O606CD1Ev=0x0807d524 _ZN5L606CC1Eii=0x08084d62 _ZN5L606CD1Ev=0x08084da2 */
#include "CHBString.h"
#include "CHBTrace.h"

struct O606C {
    O606C(void *r);
    ~O606C();
    CHBString get() __asm__("FUN_0807d790");
    char m_d[24];
};
struct L606C {
    L606C(int a, int b);
    ~L606C();
    char m_d[8];
};
struct R606C {
    char m_pad[16];
    unsigned m_16;
    int m_20;
};

extern const CHBTraceInfo ti08606c90 __asm__("d_09ce3098");
extern const char e08606c90[] __asm__("s_095a43a8");
extern const char w08606c90[] __asm__("s_095a474c");
extern const char d1_08606c90[] __asm__("s_095a43e4");
extern const char d2_08606c90[] __asm__("s_095a4424");
extern const char d3_08606c90[] __asm__("s_095a4464");
extern const char d4_08606c90[] __asm__("s_095a44a8");
extern const char d5_08606c90[] __asm__("s_095a44e4");
extern const char d6_08606c90[] __asm__("s_095a4520");
extern const char d7_08606c90[] __asm__("s_095a455c");
extern const char d8_08606c90[] __asm__("s_095a4598");
extern const char d9_08606c90[] __asm__("s_095a45d4");
extern const char d10_08606c90[] __asm__("s_095a4610");
extern const char d11_08606c90[] __asm__("s_095a464c");
extern const char d12_08606c90[] __asm__("s_095a4688");
extern const char d13_08606c90[] __asm__("s_095a46c4");
extern const char d14_08606c90[] __asm__("s_095a4704");
int chk08606c90(int a, L606C &l) __asm__("FUN_0836a704");
void req08606c90(char *c, int k, CHBString *s) __asm__("FUN_08605950");
void done08606c90(R606C *r) __asm__("FUN_08605e08");
void f08606c90(char *self, const unsigned char *kind, int a, R606C *r) __asm__("FUN_08606c90");

void f08606c90(char *self, const unsigned char *kind, int a, R606C *r)
{
    CHBTrace trace(&ti08606c90);
    O606C o(r);
    CHBString s = o.get();
    int bad;
    {
        L606C l(1, 0);
        bad = chk08606c90(a, l);
        bad ^= 1;
    }
    if (bad) {
        trace.error(e08606c90);
        goto out;
    }
    r->m_20 = bad;
    int ret;
    if (*kind == 1) {
        if (trace.isEnabled(64))
            trace.debug(d1_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 1, &s);
        ret = 0;
    }     else if (*kind == 2) {
        if (trace.isEnabled(64))
            trace.debug(d2_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 2, &s);
        ret = 0;
    }     else if (*kind == 3) {
        if (trace.isEnabled(64))
            trace.debug(d3_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 3, &s);
        ret = 0;
    }     else if (*kind == 4) {
        if (trace.isEnabled(64))
            trace.debug(d4_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 5) {
        if (trace.isEnabled(64))
            trace.debug(d5_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 6) {
        if (trace.isEnabled(64))
            trace.debug(d6_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 7) {
        if (trace.isEnabled(64))
            trace.debug(d7_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 8) {
        if (trace.isEnabled(64))
            trace.debug(d8_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 9) {
        if (trace.isEnabled(64))
            trace.debug(d9_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 10) {
        if (trace.isEnabled(64))
            trace.debug(d10_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 11) {
        if (trace.isEnabled(64))
            trace.debug(d11_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 12) {
        if (trace.isEnabled(64))
            trace.debug(d12_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 13) {
        if (trace.isEnabled(64))
            trace.debug(d13_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 4, &s);
        ret = 0;
    }     else if (*kind == 14) {
        if (trace.isEnabled(64))
            trace.debug(d14_08606c90, r->m_16 > (unsigned)r->m_20 ? r->m_16 - r->m_20 : 0);
        req08606c90(self + 0x80, 5, &s);
        ret = 0;
    } else {
        trace.warning(w08606c90);
        ret = 0;
    }
    r->m_20 = ret;
    done08606c90(r);
out:
    ;
}
