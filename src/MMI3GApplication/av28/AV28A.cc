/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M090fec18C1Ev=0x090fdd8c _ZN9M090fec18D1Ev=0x090fddb8 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090fec18 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090fec18 __asm__("d_09d7f9ec");
extern const char file090fec18[] __asm__("s_099c1f68");
extern const char msg090fec18[] __asm__("s_099c2594");

struct M090fec18 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_c;
    M090fec18();
    ~M090fec18();
    void send() __asm__("FUN_090febf8");
};

struct P090fec18 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_08703df4");
};

struct S090fec18 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090fec18 *p) __asm__("FUN_090fec18");
};

int S090fec18::f(P090fec18 *p)
{
    CHBTrace trace(&trace090fec18);
    if (!p)
        hbAssertFailed(449, file090fec18);
    short v = p->m_36;
    M090fec18 m;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_8);
        if (lockStatus(&lock090fec18) != -1)
            return 0;
        goto ok;
    }
    if (v == 1001) {
        p->get0(&m.m_c);
        if (lockStatus(&lock090fec18) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090fec18, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}
