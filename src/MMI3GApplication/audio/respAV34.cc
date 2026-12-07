/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090b3a20 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090b3a20 __asm__("d_09d7ec2c");
extern const char file090b3a20[] __asm__("s_099a0f9c");
extern const char msg090b3a20[] __asm__("s_099a2374");

struct M090b3a20 {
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
    void send() __asm__("FUN_090b3a00");
};

struct P090b3a20 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_09052b3c");
};

struct S090b3a20 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090b3a20 *p) __asm__("FUN_090b3a20");
};

int S090b3a20::f(P090b3a20 *p)
{
    CHBTrace trace(&trace090b3a20);
    if (!p)
        hbAssertFailed(884, file090b3a20);
    short v = p->m_36;
    M090b3a20 m;
    M090b3a20 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    int x68;
    int x72;
    if (v == 1000) {
        p->get0(&m.m_8);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1001) {
        p->get1(&m.m_12);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1002) {
        p->get0(&x68);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        m.m_16 = x68;
        goto ok;
    }
    if (v == 1003) {
        p->get1(&m.m_20);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1004) {
        p->get1(&m.m_24);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1005) {
        p->get1(&m.m_28);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1006) {
        p->get0(&x72);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        m.m_32 = x72;
        goto ok;
    }
    if (v == 1007) {
        p->get0(&m.m_36);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1008) {
        p->get0(&m.m_40);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1009) {
        p->get0(&m.m_44);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1010) {
        p->get0(&m.m_48);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1011) {
        p->get0(&m.m_52);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1012) {
        p->get0(&m.m_56);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    if (v == 1013) {
        p->get0(&m.m_60);
        if (lockStatus(&lock090b3a20) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090b3a20, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock090bc9ac __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090bc9ac __asm__("d_09d7ee0c");
extern const char file090bc9ac[] __asm__("s_099a5588");
extern const char msg090bc9ac[] __asm__("s_099a6e48");

struct M090bc9ac {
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
    void send() __asm__("FUN_090bc98c");
};

struct P090bc9ac {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_09052b3c");
};

struct S090bc9ac {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090bc9ac *p) __asm__("FUN_090bc9ac");
};

int S090bc9ac::f(P090bc9ac *p)
{
    CHBTrace trace(&trace090bc9ac);
    if (!p)
        hbAssertFailed(1048, file090bc9ac);
    short v = p->m_36;
    M090bc9ac m;
    M090bc9ac *pm = &m;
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
    if (v == 1000) {
        p->get0(&x72);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_8 = x72;
        goto ok;
    }
    if (v == 1001) {
        p->get0(&x76);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_12 = x76;
        goto ok;
    }
    if (v == 1002) {
        p->get0(&x80);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_16 = x80;
        goto ok;
    }
    if (v == 1003) {
        p->get0(&x84);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_20 = x84;
        goto ok;
    }
    if (v == 1004) {
        p->get0(&x88);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_24 = x88;
        goto ok;
    }
    if (v == 1005) {
        p->get0(&x92);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_28 = x92;
        goto ok;
    }
    if (v == 1006) {
        p->get0(&x96);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_32 = x96;
        goto ok;
    }
    if (v == 1007) {
        p->get0(&x100);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_36 = x100;
        goto ok;
    }
    if (v == 1008) {
        p->get0(&x104);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_40 = x104;
        goto ok;
    }
    if (v == 1009) {
        p->get0(&x108);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_44 = x108;
        goto ok;
    }
    if (v == 1010) {
        p->get0(&x112);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_48 = x112;
        goto ok;
    }
    if (v == 1011) {
        p->get0(&x116);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        m.m_52 = x116;
        goto ok;
    }
    if (v == 1012) {
        p->get1(&m.m_56);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        goto ok;
    }
    if (v == 1013) {
        p->get1(&m.m_60);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        goto ok;
    }
    if (v == 1014) {
        p->get1(&m.m_64);
        if (lockStatus(&lock090bc9ac) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090bc9ac, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock09094718 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace09094718 __asm__("d_09d7e72c");
extern const char file09094718[] __asm__("s_09992d0c");
extern const char msg09094718[] __asm__("s_09993864");

struct M09094718 {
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
    void send() __asm__("FUN_090946f8");
};

struct P09094718 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
};

struct S09094718 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P09094718 *p) __asm__("FUN_09094718");
};

int S09094718::f(P09094718 *p)
{
    CHBTrace trace(&trace09094718);
    if (!p)
        hbAssertFailed(533, file09094718);
    short v = p->m_36;
    M09094718 m;
    M09094718 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_32);
        if (lockStatus(&lock09094718) != -1)
            return 0;
        m.m_8 = m.m_32;
        goto ok;
    }
    if (v == 1001) {
        p->get0(&m.m_36);
        if (lockStatus(&lock09094718) != -1)
            return 0;
        m.m_12 = m.m_36;
        goto ok;
    }
    if (v == 1002) {
        p->get0(&m.m_40);
        if (lockStatus(&lock09094718) != -1)
            return 0;
        m.m_16 = m.m_40;
        goto ok;
    }
    if (v == 1003) {
        p->get0(&m.m_44);
        if (lockStatus(&lock09094718) != -1)
            return 0;
        m.m_20 = m.m_44;
        goto ok;
    }
    if (v == 1004) {
        p->get0(&m.m_48);
        if (lockStatus(&lock09094718) != -1)
            return 0;
        m.m_24 = m.m_48;
        goto ok;
    }
    if (v == 1005) {
        p->get0(&m.m_52);
        if (lockStatus(&lock09094718) != -1)
            return 0;
        m.m_28 = m.m_52;
        goto ok;
    }
    trace.error(msg09094718, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

