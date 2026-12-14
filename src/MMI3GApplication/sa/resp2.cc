/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock0905da7c __asm__("d_09cf5e04");
extern const CHBTraceInfo trace0905da7c __asm__("d_09d7df2c");
extern const char file0905da7c[] __asm__("s_0998a850");
extern const char msg0905da7c[] __asm__("s_0998adec");

struct M0905da7c {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    void send() __asm__("FUN_0905da5c");
};

struct P0905da7c {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
};

struct S0905da7c {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P0905da7c *p) __asm__("FUN_0905da7c");
};

int S0905da7c::f(P0905da7c *p)
{
    CHBTrace trace(&trace0905da7c);
    if (!p)
        hbAssertFailed(422, file0905da7c);
    short v = p->m_36;
    M0905da7c m;
    M0905da7c *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_8);
        if (lockStatus(&lock0905da7c) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg0905da7c, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock091210b0 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace091210b0 __asm__("d_09d8016c");
extern const char file091210b0[] __asm__("s_099d0d34");
extern const char msg091210b0[] __asm__("s_099d1428");

struct M091210b0 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    void send() __asm__("FUN_09121090");
};

struct P091210b0 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf04");
    void get1(int *x) __asm__("FUN_086fcf34");
};

struct S091210b0 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P091210b0 *p) __asm__("FUN_091210b0");
};

int S091210b0::f(P091210b0 *p)
{
    CHBTrace trace(&trace091210b0);
    if (!p)
        hbAssertFailed(457, file091210b0);
    short v = p->m_36;
    M091210b0 m;
    M091210b0 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_8);
        if (lockStatus(&lock091210b0) != -1)
            return 0;
        goto ok;
    }
    if (v == 1001) {
        p->get1(&m.m_20);
        if (lockStatus(&lock091210b0) != -1)
            return 0;
        m.m_12 = m.m_20;
        goto ok;
    }
    if (v == 1002) {
        p->get1(&m.m_24);
        if (lockStatus(&lock091210b0) != -1)
            return 0;
        m.m_16 = m.m_24;
        goto ok;
    }
    trace.error(msg091210b0, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

