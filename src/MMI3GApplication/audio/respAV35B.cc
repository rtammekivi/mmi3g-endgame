/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M090f1930C1Ev=0x090f0ae4 _ZN9M090f1930D1Ev=0x090f0b1c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090f1930 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090f1930 __asm__("d_09d7f76c");
extern const char file090f1930[] __asm__("s_099bbe34");
extern const char msg090f1930[] __asm__("s_099bd308");

struct Lst090f1930 {
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    void init(int n) __asm__("FUN_08069378");
    void add(int *x) __asm__("FUN_0806bec8");
    int assign(Lst090f1930 *o) __asm__("FUN_080d6bd4");
    void fini() __asm__("FUN_0804d504");
};

struct M090f1930 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    char m_pad12[4];
    int m_16;
    int m_20;
    char m_pad24[4];
    int m_28;
    Lst090f1930 m_32;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    char m_pad76[4];
    M090f1930();
    ~M090f1930();
    void send() __asm__("FUN_090f1910");
};

struct P090f1930 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_08703df4");
    void get1(long long *x) __asm__("FUN_09052ae4");
    void get2(int *x) __asm__("FUN_09052b3c");
    void get3(int *x) __asm__("FUN_086fcf34");
};

struct S090f1930 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090f1930 *p) __asm__("FUN_090f1930");
};

int S090f1930::f(P090f1930 *p)
{
    CHBTrace trace(&trace090f1930);
    if (!p)
        hbAssertFailed(913, file090f1930);
    short v = p->m_36;
    M090f1930 m;
    Lst090f1930 L;
    long long x100;
    long long x108;
    int x116;
    long long x120;
    int x128;
    long long x132;
    long long x140;
    long long x148;
    long long x156;
    long long x164;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get1(&x100);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        m.m_8 = x100;
        goto ok;
    }
    if (v == 1001)
        goto ok;
    if (v == 1002) {
        p->get1(&x108);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        m.m_16 = x108;
        goto ok;
    }
    if (v == 1003) {
        p->get0(&m.m_20);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        goto ok;
    }
    if (v == 1004)
        goto ok;
    if (v == 1005) {
        p->get0(&m.m_28);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        goto ok;
    }
    if (v == 1006) {
        p->get3(&x116);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        int n = x116;
        L.init(n);
        for (int i = 0; i < n; i++) {
            p->get1(&x120);
            if (lockStatus(&lock090f1930) != -1) {
                L.fini();
                return 0;
            }
            x128 = x120;
            L.add(&x128);
        }
        m.m_32.assign(&L);
        L.fini();
        goto ok;
    }
    if (v == 1007) {
        p->get1(&x132);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        m.m_48 = x132;
        p->get1(&x140);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        m.m_52 = x140;
        p->get1(&x148);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        m.m_56 = x148;
        goto ok;
    }
    if (v == 1008) {
        p->get1(&x156);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        m.m_60 = x156;
        goto ok;
    }
    if (v == 1009) {
        p->get1(&x164);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        m.m_64 = x164;
        p->get2(&m.m_68);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        p->get2(&m.m_72);
        if (lockStatus(&lock090f1930) != -1)
            return 0;
        goto ok;
    }
    if (v == 1010)
        goto ok;
    if (v == 1011)
        goto ok;
    trace.error(msg090f1930, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

