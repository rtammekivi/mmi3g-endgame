/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090f4260 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090f4260 __asm__("d_09d7f80c");
extern const char file090f4260[] __asm__("s_099bd760");
extern const char msg090f4260[] __asm__("s_099be224");

struct M090f4260 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    char m_12;
    char m_pad13[3];
    int m_16;
    void send() __asm__("FUN_090f4240");
};

struct P090f4260 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(short *x) __asm__("FUN_086fcf04");
};

struct S090f4260 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090f4260 *p) __asm__("FUN_090f4260");
};

int S090f4260::f(P090f4260 *p)
{
    CHBTrace trace(&trace090f4260);
    if (!p)
        hbAssertFailed(1132, file090f4260);
    short v = p->m_36;
    M090f4260 m;
    M090f4260 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        int x28;
        short x24;
        p->get0(&x28);
        if (lockStatus(&lock090f4260) != -1)
            return 0;
        m.m_8 = x28;
        p->get1(&x24);
        if (lockStatus(&lock090f4260) != -1)
            return 0;
        m.m_12 = x24;
        goto ok;
    }
    if (v == 1001) {
        int x32;
        p->get0(&x32);
        if (lockStatus(&lock090f4260) != -1)
            return 0;
        m.m_16 = x32;
        goto ok;
    }
    trace.error(msg090f4260, name(), v);
    return 0;
ok:
    pm->send();
    return 1;
}
