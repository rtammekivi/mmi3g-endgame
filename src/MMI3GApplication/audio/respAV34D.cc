/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090d7094 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090d7094 __asm__("d_09d7f3ac");
extern const char file090d7094[] __asm__("s_099b1720");
extern const char msg090d7094[] __asm__("s_099b1edc");

struct M090d7094 {
    short m_0;
    short m_2;
    char m_pad4[4];
    char m_8;
    char m_pad9[3];
    int m_12;
    short m_16;
    char m_18;
    char m_pad19;
    short m_20;
    short m_22;
    int m_24;
    int m_28;
    void send() __asm__("FUN_090d7074");
};

struct P090d7094 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(short *x) __asm__("FUN_086fcf04");
};

struct S090d7094 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090d7094 *p) __asm__("FUN_090d7094");
};

int S090d7094::f(P090d7094 *p)
{
    CHBTrace trace(&trace090d7094);
    if (!p)
        hbAssertFailed(542, file090d7094);
    short v = p->m_36;
    M090d7094 m;
    M090d7094 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        p->get1(&m.m_20);
        if (lockStatus(&lock090d7094) != -1)
            return 0;
        m.m_8 = m.m_20;
        p->get0(&m.m_24);
        if (lockStatus(&lock090d7094) != -1)
            return 0;
        m.m_12 = m.m_24;
        goto ok;
    }
    if (v == 1001) {
        p->get0(&m.m_28);
        if (lockStatus(&lock090d7094) != -1)
            return 0;
        m.m_16 = m.m_28;
        goto ok;
    }
    if (v == 1002) {
        p->get1(&m.m_22);
        if (lockStatus(&lock090d7094) != -1)
            return 0;
        m.m_18 = m.m_22;
        goto ok;
    }
    trace.error(msg090d7094, name(), v);
    return 0;
ok:
    pm->send();
    return 1;
}
