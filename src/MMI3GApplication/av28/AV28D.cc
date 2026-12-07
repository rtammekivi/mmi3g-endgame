/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M09107318C1Ev=0x09105ce4 _ZN9M09107318D1Ev=0x09105d10 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock09107318 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace09107318 __asm__("d_09d7fc6c");
extern const char file09107318[] __asm__("s_099c5adc");
extern const char msg09107318[] __asm__("s_099c64d4");

struct M09107318 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    M09107318();
    ~M09107318();
    void send() __asm__("FUN_091072f8");
};

struct P09107318 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_08703df4");
    void get1(int *x) __asm__("FUN_086fcf34");
};

struct S09107318 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P09107318 *p) __asm__("FUN_09107318");
};

int S09107318::f(P09107318 *p)
{
    CHBTrace trace(&trace09107318);
    if (!p)
        hbAssertFailed(674, file09107318);
    short v = p->m_36;
    M09107318 m;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_8);
        if (lockStatus(&lock09107318) != -1)
            return 0;
        goto ok;
    }
    if (v == 1001) {
        p->get1(&m.m_18);
        if (lockStatus(&lock09107318) != -1)
            return 0;
        m.m_c = m.m_18;
        p->get0(&m.m_10);
        if (lockStatus(&lock09107318) != -1)
            return 0;
        p->get1(&m.m_1c);
        if (lockStatus(&lock09107318) != -1)
            return 0;
        m.m_14 = m.m_1c;
        goto ok;
    }
    trace.error(msg09107318, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}
