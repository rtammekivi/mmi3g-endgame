/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M09105210C1Ev=0x09103e74 _ZN9M09105210D1Ev=0x09103e8c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock09105210 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace09105210 __asm__("d_09d7fbcc");
extern const char file09105210[] __asm__("s_099c4dd0");
extern const char msg09105210[] __asm__("s_099c56bc");

struct M09105210 {
    short m_0;
    short m_2;
    char m_pad4[8];
    int m_c;
    short m_10;
    short m_pad12;
    short m_14;
    short m_pad16;
    int m_18;
    int m_1c;
    M09105210();
    ~M09105210();
    void send() __asm__("FUN_091051f0");
};

struct P09105210 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_08703df4");
    void get1(int *x) __asm__("FUN_086fcf34");
};

struct S09105210 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P09105210 *p) __asm__("FUN_09105210");
};

int S09105210::f(P09105210 *p)
{
    CHBTrace trace(&trace09105210);
    if (!p)
        hbAssertFailed(503, file09105210);
    short v = p->m_36;
    M09105210 m;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000)
        goto ok;
    if (v == 1001) {
        p->get0(&m.m_c);
        if (lockStatus(&lock09105210) != -1)
            return 0;
        goto ok;
    }
    if (v == 1002) {
        p->get1(&m.m_18);
        if (lockStatus(&lock09105210) != -1)
            return 0;
        m.m_10 = m.m_18;
        goto ok;
    }
    if (v == 1003)
        goto ok;
    if (v == 1004)
        goto ok;
    if (v == 1005) {
        p->get1(&m.m_1c);
        if (lockStatus(&lock09105210) != -1)
            return 0;
        m.m_14 = m.m_1c;
        goto ok;
    }
    trace.error(msg09105210, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}
