/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M090e8a40C1Ev=0x090e7e8c _ZN9X090e8a40D1Ev=0x090e7e60 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e8a40 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090e8a40 __asm__("d_09d7f4ec");
extern const char file090e8a40[] __asm__("s_099b8af0");
extern const char msg090e8a40[] __asm__("s_099b9088");

struct X090e8a40 {
    int m_v;
    ~X090e8a40();
};

struct M090e8a40 {
    short m_0;
    short m_2;
    char m_pad4[4];
    X090e8a40 m_8;
    int m_c;
    int m_10;
    M090e8a40();
    void send() __asm__("FUN_090e8a20");
};

struct P090e8a40 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_08703df4");
};

struct S090e8a40 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090e8a40 *p) __asm__("FUN_090e8a40");
};

int S090e8a40::f(P090e8a40 *p)
{
    CHBTrace trace(&trace090e8a40);
    if (!p)
        hbAssertFailed(401, file090e8a40);
    short v = p->m_36;
    M090e8a40 m;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_8.m_v);
        if (lockStatus(&lock090e8a40) != -1)
            return 0;
        p->get0(&m.m_c);
        if (lockStatus(&lock090e8a40) != -1)
            return 0;
        p->get0(&m.m_10);
        if (lockStatus(&lock090e8a40) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090e8a40, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}
