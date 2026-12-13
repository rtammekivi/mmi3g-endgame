/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090ac75c __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090ac75c __asm__("d_09d7eaec");
extern const char file090ac75c[] __asm__("s_0999d9c8");
extern const char msg090ac75c[] __asm__("s_0999f0e4");

struct M090ac75c {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    void send() __asm__("FUN_090ac73c");
};

struct P090ac75c {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_09052b3c");
};

struct S090ac75c {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090ac75c *p) __asm__("FUN_090ac75c");
};

int S090ac75c::f(P090ac75c *p)
{
    CHBTrace trace(&trace090ac75c);
    if (!p)
        hbAssertFailed(1032, file090ac75c);
    short v = p->m_36;
    M090ac75c m;
    M090ac75c *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    int x72;
    int x76;
    int x80;
    int x84;
    int x88;
    int x92;
    int x96;
    int x100;
    int x104;
    int x108;
    int x112;
    int x116;
    int x120;
    if (v == 1000) {
        p->get0(&x72);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_8 = x72;
        goto ok;
    }
    if (v == 1001) {
        p->get0(&x76);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_12 = x76;
        goto ok;
    }
    if (v == 1002) {
        p->get0(&x80);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_16 = x80;
        goto ok;
    }
    if (v == 1003) {
        p->get1(&m.m_20);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        goto ok;
    }
    if (v == 1004) {
        p->get0(&x84);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_24 = x84;
        goto ok;
    }
    if (v == 1005) {
        p->get0(&x88);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_28 = x88;
        goto ok;
    }
    if (v == 1006) {
        p->get0(&x92);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_32 = x92;
        goto ok;
    }
    if (v == 1007) {
        p->get0(&x96);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_36 = x96;
        goto ok;
    }
    if (v == 1008) {
        p->get0(&x100);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_40 = x100;
        goto ok;
    }
    if (v == 1009) {
        p->get0(&x104);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_44 = x104;
        goto ok;
    }
    if (v == 1010) {
        p->get0(&x108);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_48 = x108;
        goto ok;
    }
    if (v == 1011) {
        p->get0(&x112);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_52 = x112;
        goto ok;
    }
    if (v == 1012) {
        p->get0(&x116);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        m.m_56 = x116;
        goto ok;
    }
    if (v == 1013) {
        p->get0(&x120);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        pm->m_60 = x120;
        goto ok;
    }
    if (v == 1014) {
        p->get1(&m.m_64);
        if (lockStatus(&lock090ac75c) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090ac75c, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

