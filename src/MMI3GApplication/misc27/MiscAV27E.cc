/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M090e9efcC1Ev=0x090e9404 _ZN9M090e9efcD1Ev=0x090e941c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e9efc __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090e9efc __asm__("d_09d7f58c");
extern const char file090e9efc[] __asm__("s_099b9518");
extern const char msg090e9efc[] __asm__("s_099b99dc");

struct M090e9efc {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    M090e9efc();
    ~M090e9efc();
    void send() __asm__("FUN_090e9edc");
};

struct P090e9efc {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_08703df4");
};

struct S090e9efc {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090e9efc *p) __asm__("FUN_090e9efc");
};

int S090e9efc::f(P090e9efc *p)
{
    CHBTrace trace(&trace090e9efc);
    if (!p)
        hbAssertFailed(393, file090e9efc);
    short v = p->m_36;
    M090e9efc m;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get0(&m.m_8);
        if (lockStatus(&lock090e9efc) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090e9efc, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}
