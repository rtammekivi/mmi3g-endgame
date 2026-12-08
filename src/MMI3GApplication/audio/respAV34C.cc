/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0909d548 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace0909d548 __asm__("d_09d7e90c");
extern const char file0909d548[] __asm__("s_09996ca4");
extern const char msg0909d548[] __asm__("s_0999769c");

struct M0909d548 {
    short m_0;
    short m_2;
    char m_pad4[8];
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    char m_pad40[4];
    void send() __asm__("FUN_0909d528");
};

struct P0909d548 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_09052ae4");
    void get2(int *x) __asm__("FUN_09052b3c");
};

struct S0909d548 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P0909d548 *p) __asm__("FUN_0909d548");
};

int S0909d548::f(P0909d548 *p)
{
    CHBTrace trace(&trace0909d548);
    if (!p)
        hbAssertFailed(687, file0909d548);
    short v = p->m_36;
    M0909d548 m;
    M0909d548 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000)
        goto ok;
    if (v == 1001) {
        p->get0(&m.m_28);
        if (lockStatus(&lock0909d548) != -1)
            return 0;
        m.m_12 = m.m_28;
        goto ok;
    }
    if (v == 1002) {
        p->get0(&m.m_32);
        if (lockStatus(&lock0909d548) != -1)
            return 0;
        m.m_16 = m.m_32;
        p->get1(&m.m_36);
        if (lockStatus(&lock0909d548) != -1)
            return 0;
        m.m_20 = m.m_36;
        goto ok;
    }
    if (v == 1003) {
        p->get2(&m.m_24);
        if (lockStatus(&lock0909d548) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg0909d548, name(), v);
    return 0;
ok:
    pm->send();
    return 1;
}
