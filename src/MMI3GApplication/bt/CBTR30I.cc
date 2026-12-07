/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiR30 {
public:
    int bthsId() const __asm__("FUN_08825314");
};

class CBthsR30I {
public:
    int f08837624(int a, int u1, int u2, int s0) __asm__("FUN_08837624");
    int f08838c90() __asm__("FUN_08838c90");
    int f08834cec(int a, int u1, int u2, int s0) __asm__("FUN_08834cec");
    int f08836db8(int a) __asm__("FUN_08836db8");
    int f08838e7c(int a) __asm__("FUN_08838e7c");
    int f0883d15c(int a) __asm__("FUN_0883d15c");

private:
    char m_0[56];
    char m_38[0x13c - 56];
    int m_13c[10];
    char m_164[0x300 - 0x13c - 40];
    CBthsHmiR30 *m_hmi;
};

extern const CHBTraceInfo trace08837624 __asm__("d_09cfd6a0");
extern const char msg08837624[] __asm__("s_09663558");
int sub08837624a(char *o, int *p, int s) __asm__("FUN_088364b4");
int sub08837624b(char *o, int *p, int s) __asm__("FUN_08836640");

int CBthsR30I::f08837624(int a, int u1, int u2, int s0)
{
    CHBTrace trace(&trace08837624);
    if (trace.isEnabled(64))
        trace.debug(msg08837624, m_hmi->bthsId());
    m_13c[4] = a;
    m_13c[5] = s0;
    m_13c[10] = 1;
    int x1, x2;
    if (m_hmi->bthsId() == 1) {
        x1 = 1;
        sub08837624a((char *)this + 56, &x1, s0);
    } else {
        x2 = 1;
        sub08837624b((char *)this + 56, &x2, s0);
    }
    return 1;
}

extern const CHBTraceInfo trace08838c90 __asm__("d_09cfd4fc");
extern const char msgA08838c90[] __asm__("s_09663dfc");
extern const char msgB08838c90[] __asm__("s_09663e2c");
int sub08838c90(char *o) __asm__("FUN_08836808");

int CBthsR30I::f08838c90()
{
    CHBTrace trace(&trace08838c90);
    if (trace.isEnabled(64))
        trace.debug(msgA08838c90, m_hmi->bthsId());
    int *b = m_13c;
    b[10] = 7;
    if (b[3] == 0) {
        if (trace.isEnabled(64))
            trace.debug(msgB08838c90, m_hmi->bthsId());
        b[3] = 1;
        sub08838c90((char *)this + 112);
    }
    return 1;
}

extern const CHBTraceInfo trace08834cec __asm__("d_09cfd1a8");
extern const char msg08834cec[] __asm__("s_09661d7c");
void sub08834cecA(char *o, int *p) __asm__("FUN_0806bec8");
int sub08834cecB(char *o, int a) __asm__("FUN_08832168");

int CBthsR30I::f08834cec(int a, int u1, int u2, int s0)
{
    CHBTrace trace(&trace08834cec);
    if (trace.isEnabled(64))
        trace.debug(msg08834cec, (*(CBthsHmiR30 **)((char *)this + 64 + 12))->bthsId());
    *(int *)((char *)this + 124 + 16) = a;
    int x = a;
    sub08834cecA((char *)this + 108, &x);
    sub08834cecB((char *)this + 20, a);
    char *hmi = *(char **)((char *)this + 64 + 12);
    register int k __asm__("r1") = 0x134;
    __asm__("" : "+r"(k));
    char *proxy = *(char **)(hmi + k);
    if (proxy) {
        register char *vt __asm__("r0") = *(char **)proxy;
        k += 60;
        ((int (*)(char *, int, int))*(int *)(vt + k))(proxy, 1, s0);
    }
    return 1;
}

extern const CHBTraceInfo trace08836db8 __asm__("d_09cfd6e8");
extern const char msg08836db8[] __asm__("s_096632f0");
extern const char data08836db8[24] __asm__("s_09663314");
void *copy08836db8(void *d, const void *s, unsigned n) __asm__("FUN_08049910");

int CBthsR30I::f08836db8(int a)
{
    CHBTrace trace(&trace08836db8);
    if (trace.isEnabled(64))
        trace.debug(msg08836db8, m_hmi->bthsId());
    char buf[24];
    copy08836db8(buf, data08836db8, 24);
    char *hmi = (char *)m_hmi;
    register int k __asm__("r1") = 0x134;
    char *proxy = *(char **)(hmi + k);
    if (proxy) {
        register char *vt __asm__("r0");
        k += 112;
        ((int (*)(char *, char *, int, int, int))*(int *)((vt = *(char **)proxy) + k))(proxy, buf, 6, 1, a);
    }
    return 1;
}

extern const CHBTraceInfo trace08838e7c __asm__("d_09cfd4a8");
extern const char msgA08838e7c[] __asm__("s_09663ee0");
extern const char msgB08838e7c[] __asm__("s_09663f10");
int sub08838e7c(char *o) __asm__("FUN_088367cc");

int CBthsR30I::f08838e7c(int a)
{
    CHBTrace trace(&trace08838e7c);
    if (trace.isEnabled(64))
        trace.debug(msgA08838e7c, m_hmi->bthsId());
    if (a == 0) {
        sub08838e7c((char *)this + 84);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgB08838e7c, m_hmi->bthsId());
        char *b = (char *)this + 0x2fc;
        char *hmi = *(char **)(b + 4);
        register int g1 __asm__("r1") = 0x134;
        register char *h1 __asm__("r0") = hmi;
        char *proxy = *(char **)(h1 + g1);
        if (proxy)
            ((int (*)(char *, int, int))*(int *)(*(char **)proxy + 0x268))(proxy, 4, *(int *)(hmi + 0x588));
        int *g = (int *)(*(char **)(b + 4) + 0x57c);
        g[3] = 0;
        g[4] = -1;
    }
    return 1;
}

extern const CHBTraceInfo trace0883d15c __asm__("d_09cfd688");
extern const char msgA0883d15c[] __asm__("s_096649c8");
extern const char msgB0883d15c[] __asm__("s_096649f4");
void sub0883d15cA(char *o, int z, int *p) __asm__("FUN_0814b1e0");
void sub0883d15cB(char *o, int *p) __asm__("FUN_0806bec8");
void sub0883d15cC(CBthsR30I *o) __asm__("FUN_0883c318");

int CBthsR30I::f0883d15c(int a)
{
    CHBTrace trace(&trace0883d15c);
    if (trace.isEnabled(64))
        trace.debug(msgA0883d15c, m_hmi->bthsId());
    int *b = m_13c;
    int ok = 1;
    int st = b[10];
    if (st == 0) {
        int tmp = st;
        sub0883d15cA((char *)this + 0x168, 0, &tmp);
        b[15] = st;
        sub0883d15cB((char *)this + 0x168, &a);
        if (trace.isEnabled(64))
            trace.debug(msgB0883d15c, m_hmi->bthsId(), a);
        b[10] = 3;
        sub0883d15cC(this);
    } else {
        ok = 0;
    }
    return ok;
}
