/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M090c3294C1Ev=0x090c2f20 _ZN9M090c3294D1Ev=0x090c2fa0 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090c3294 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090c3294 __asm__("d_09d7ef4c");
extern const char file090c3294[] __asm__("s_099a8bb0");
extern const char msg090c3294[] __asm__("s_099a992c");

struct Lst090c3294 {
    char m_b[16];
    void init(int n) __asm__("FUN_081b5dbc");
    void add(char *c) __asm__("FUN_08066ae0");
    int assign(Lst090c3294 *o) __asm__("FUN_08086194");
    void fini() __asm__("FUN_0808588c");
};

struct M090c3294 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    Lst090c3294 m_20;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    M090c3294();
    ~M090c3294();
    void send() __asm__("FUN_090c3274");
};

struct P090c3294 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_08703df4");
    void get2(int *x) __asm__("FUN_09052b3c");
    void get3(int *x) __asm__("FUN_090c11e0");
    void get4(short *x) __asm__("FUN_086fcf04");
};

struct S090c3294 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090c3294 *p) __asm__("FUN_090c3294");
};

int S090c3294::f(P090c3294 *p)
{
    CHBTrace trace(&trace090c3294);
    if (!p)
        hbAssertFailed(865, file090c3294);
    short v = p->m_36;
    M090c3294 m;
    Lst090c3294 L;
    short x120;
    int x124;
    int x128;
    int x132;
    int x136;
    union { char c; int i; } x140;
    int x144;
    int x148;
    int x152;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get0(&x124);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        m.m_8 = x124;
        goto ok;
    }
    if (v == 1001) {
        p->get0(&x128);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        m.m_12 = x128;
        goto ok;
    }
    if (v == 1002) {
        p->get0(&x132);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        m.m_16 = x132;
        goto ok;
    }
    if (v == 1003) {
        p->get0(&x136);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        int n = x136;
        L.init(n);
        for (int i = 0; i < n; i++) {
            p->get4(&x120);
            if (lockStatus(&lock090c3294) != -1) {
                L.fini();
                return 0;
            }
            x140.c = x120;
            L.add(&x140.c);
        }
        m.m_20.assign(&L);
        L.fini();
        goto ok;
    }
    if (v == 1004) {
        p->get3(&m.m_36);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1005) {
        p->get1(&m.m_40);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1006) {
        p->get1(&m.m_44);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1007) {
        p->get1(&m.m_48);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1008) {
        p->get1(&m.m_52);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1009) {
        p->get1(&m.m_56);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        p->get0(&x144);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        m.m_60 = x144;
        goto ok;
    }
    if (v == 1010) {
        p->get1(&m.m_64);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1011) {
        p->get1(&m.m_68);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        p->get0(&x148);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        m.m_72 = x148;
        p->get2(&m.m_76);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1012) {
        p->get0(&x152);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        m.m_80 = x152;
        p->get2(&m.m_84);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        p->get2(&m.m_88);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        p->get2(&m.m_92);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    if (v == 1013) {
        p->get1(&m.m_96);
        if (lockStatus(&lock090c3294) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090c3294, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

