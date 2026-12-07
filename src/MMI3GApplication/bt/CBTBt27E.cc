/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrl27E {
public:
    int bthsId() const __asm__("FUN_08825314");
};

class CBthsPhonebook27E {
public:
    int f08837ab8(unsigned a, unsigned b) __asm__("FUN_08837ab8");
    void g08837ab8() __asm__("FUN_088377e0");
    void f08836990() __asm__("FUN_08836990");
    void f08833a34(const int *a) __asm__("FUN_08833a34");

private:
    char m_0[0x300];
    CBthsHmiCtrl27E *m_hmi;
};

extern const CHBTraceInfo trace08837ab8 __asm__("d_09cfd58c");
extern const char m1_08837ab8[] __asm__("s_09663798");
extern const char m2_08837ab8[] __asm__("s_096637c0");

int CBthsPhonebook27E::f08837ab8(unsigned a, unsigned b)
{
    CHBTrace trace(&trace08837ab8);
    if (trace.isEnabled(64))
        trace.debug(m1_08837ab8, m_hmi->bthsId(), a, b);
    unsigned *c = (unsigned *)(0xfc + (int)this);
    int ok = 1;
    if (c[5] == 2) {
        unsigned v = c[8];
        c[9] = a;
        c[7] = b - a + 1;
        if (a == v)
            c[5] = 5;
        else if (a > v)
            c[5] = 4;
        else
            c[5] = 3;
        g08837ab8();
    } else {
        ok = 0;
        if (trace.isEnabled(64))
            trace.debug(m2_08837ab8, m_hmi->bthsId());
    }
    return ok;
}

extern const CHBTraceInfo trace08836990 __asm__("d_09cfd70c");
extern const char m1_08836990[] __asm__("s_0966315c");
extern const char m2_08836990[] __asm__("s_09663184");

void CBthsPhonebook27E::f08836990()
{
    CHBTrace trace(&trace08836990);
    if (trace.isEnabled(64))
        trace.debug(m1_08836990, m_hmi->bthsId());
    char *b = (char *)this + 84;
    __asm__("" : "+r"(b));
    char *s = *(char **)(b + 20);
    int *u = (int *)(s + 124);
    int w = u[13];
    char *k = s + 100;
    if (u[13] == 2) {
        if (w == 2) {
            unsigned *c = (unsigned *)(0xfc + (int)this);
            if (c[14] != 0x1869f) {
                if (trace.isEnabled(64))
                    trace.debug(m2_08836990, m_hmi->bthsId(), *(int *)k);
                register char *vt __asm__("r0") = *(char **)this;
                c[14] = 0x1869f;
                (*(void (**)(CBthsPhonebook27E *, char *, int *))(vt + 0xf4))(this, k, &w);
            }
        }
    }
}

struct Host27E {
    char m_0[64];
    int m_64[3];
    CBthsHmiCtrl27E *m_hmi;
    int m_80[3];
    int m_92;
    int m_96;
};

extern const CHBTraceInfo trace08833a34 __asm__("d_09cfd214");
extern const char m1_08833a34[] __asm__("s_09661850");
extern const char m2_08833a34[] __asm__("s_096617bc");

void CBthsPhonebook27E::f08833a34(const int *a)
{
    CHBTrace trace(&trace08833a34);
    int *p = (int *)((char *)this + 64);
    if (trace.isEnabled(64))
        trace.debug(m1_08833a34, ((CBthsHmiCtrl27E *)p[3])->bthsId());
    int x = *a;
    if (x != 0) {
        if (trace.isEnabled(64))
            trace.debug(m2_08833a34, ((CBthsHmiCtrl27E *)p[3])->bthsId(), *a);
        char *h = (char *)p[3];
        char *proxy = *(char **)(h + 0x134);
        if (proxy)
            (*(void (**)(char *, int, int, int))(*(char **)proxy + 0x134 + 24))(proxy, 0, 4, *(int *)(h + 0x588));
        int *g = (int *)(p[3] + 0x57c);
        g[3] = 0;
        g[4] = -1;
    } else {
        if (p[7] != 0) {
            char *h = (char *)p[3];
            char *proxy = *(char **)(h + 0x134);
            if (proxy)
                (*(void (**)(char *, int, int, int))(*(char **)proxy + 0x134 + 24))(proxy, 0, 1, *(int *)(h + 0x588));
            int *g = (int *)(p[3] + 0x57c);
            g[3] = x;
            g[4] = -1;
            p[7] = x;
        }
        p[8] = 1;
    }
}
