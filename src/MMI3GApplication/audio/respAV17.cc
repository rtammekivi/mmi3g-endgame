/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090b9a14 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090b9a14 __asm__("d_09d7ed6c");
extern const char file090b9a14[] __asm__("s_099a407c");
extern const char msg090b9a14[] __asm__("s_099a5168");

struct M090b9a14 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    void send() __asm__("FUN_090b99f4");
};

struct P090b9a14 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_09052b3c");
};

struct S090b9a14 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090b9a14 *p) __asm__("FUN_090b9a14");
};

int S090b9a14::f(P090b9a14 *p)
{
    CHBTrace trace(&trace090b9a14);
    if (!p)
        hbAssertFailed(1207, file090b9a14);
    short v = p->m_36;
    M090b9a14 m;
    M090b9a14 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        p->get0(&pm->m_8);
        if (lockStatus(&lock090b9a14) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090b9a14, name(), v);
    return 0;
ok:
    pm->send();
    return 1;
}

extern char lock090cc360 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090cc360 __asm__("d_09d7f1cc");
extern const char file090cc360[] __asm__("s_099ad404");
extern const char msg090cc360[] __asm__("s_099ad8f4");

struct M090cc360 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    void send() __asm__("FUN_090cc340");
};

struct P090cc360 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_09052b3c");
};

struct S090cc360 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090cc360 *p) __asm__("FUN_090cc360");
};

int S090cc360::f(P090cc360 *p)
{
    CHBTrace trace(&trace090cc360);
    if (!p)
        hbAssertFailed(520, file090cc360);
    short v = p->m_36;
    M090cc360 m;
    M090cc360 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        int x0;
        int x1;
        p->get0(&x0);
        if (lockStatus(&lock090cc360) != -1)
            return 0;
        pm->m_8 = x0;
        p->get0(&x1);
        if (lockStatus(&lock090cc360) != -1)
            return 0;
        pm->m_12 = x1;
        p->get1(&pm->m_16);
        if (lockStatus(&lock090cc360) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090cc360, name(), v);
    return 0;
ok:
    pm->send();
    return 1;
}

extern char lock09100be8 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace09100be8 __asm__("d_09d7fa8c");
extern const char file09100be8[] __asm__("s_099c2944");
extern const char msg09100be8[] __asm__("s_099c345c");

struct M09100be8 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    void send() __asm__("FUN_09100bc8");
};

struct P09100be8 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
};

struct S09100be8 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P09100be8 *p) __asm__("FUN_09100be8");
};

int S09100be8::f(P09100be8 *p)
{
    CHBTrace trace(&trace09100be8);
    if (!p)
        hbAssertFailed(519, file09100be8);
    short v = p->m_36;
    M09100be8 m;
    M09100be8 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        int x0;
        int x1;
        p->get0(&x0);
        if (lockStatus(&lock09100be8) != -1)
            return 0;
        pm->m_8 = x0;
        p->get0(&x1);
        if (lockStatus(&lock09100be8) != -1)
            return 0;
        pm->m_12 = x1;
        goto ok;
    }
    trace.error(msg09100be8, name(), v);
    return 0;
ok:
    pm->send();
    return 1;
}

