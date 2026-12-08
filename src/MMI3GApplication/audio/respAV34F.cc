/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock09103428 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace09103428 __asm__("d_09d7fb2c");
extern const char file09103428[] __asm__("s_099c3844");
extern const char msg09103428[] __asm__("s_099c4978");

struct M09103428 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    char m_pad12;
    char m_13;
    char m_pad14[3];
    char m_17;
    char m_pad18[5];
    char m_23;
    char m_pad24[2];
    short m_26;
    char m_pad28[4];
    short m_32;
    short m_34;
    short m_36;
    char m_pad38[2];
    int m_40;
    int m_44;
    void send() __asm__("FUN_09103408");
};

struct P09103428 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(short *x) __asm__("FUN_086fcf04");
};

struct S09103428 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P09103428 *p) __asm__("FUN_09103428");
};

int S09103428::f(P09103428 *p)
{
    CHBTrace trace(&trace09103428);
    if (!p)
        hbAssertFailed(727, file09103428);
    short v = p->m_36;
    M09103428 m;
    M09103428 *pm = &m;
    pm->m_0 = op0();
    pm->m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_40);
        if (lockStatus(&lock09103428) != -1)
            return 0;
        m.m_8 = m.m_40;
        goto ok;
    }
    if (v == 1001)
        goto ok;
    if (v == 1002) {
        p->get1(&m.m_32);
        if (lockStatus(&lock09103428) != -1)
            return 0;
        m.m_13 = m.m_32;
        goto ok;
    }
    if (v == 1003)
        goto ok;
    if (v == 1004)
        goto ok;
    if (v == 1005)
        goto ok;
    if (v == 1006) {
        p->get1(&m.m_34);
        if (lockStatus(&lock09103428) != -1)
            return 0;
        m.m_17 = m.m_34;
        goto ok;
    }
    if (v == 1007)
        goto ok;
    if (v == 1008)
        goto ok;
    if (v == 1009)
        goto ok;
    if (v == 1010)
        goto ok;
    if (v == 1011)
        goto ok;
    if (v == 1012) {
        p->get1(&m.m_36);
        if (lockStatus(&lock09103428) != -1)
            return 0;
        m.m_23 = m.m_36;
        goto ok;
    }
    if (v == 1013)
        goto ok;
    if (v == 1014) {
        p->get0(&m.m_44);
        if (lockStatus(&lock09103428) != -1)
            return 0;
        m.m_26 = m.m_44;
        goto ok;
    }
    if (v == 1015)
        goto ok;
    trace.error(msg09103428, name(), v);
    return 0;
ok:
    pm->send();
    return 1;
}
