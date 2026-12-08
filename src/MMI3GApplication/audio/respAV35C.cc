/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M090d50a8C1Ev=0x090d422c _ZN9M090d50a8D1Ev=0x090d4258 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090d50a8 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090d50a8 __asm__("d_09d7f30c");
extern const char file090d50a8[] __asm__("s_099afe88");
extern const char msg090d50a8[] __asm__("s_099b12e0");

struct El090d50a8 {
    char m_b[28];
    void init() __asm__("FUN_09077a40");
    void fini() __asm__("FUN_087743ec");
};

struct Lst090d50a8 {
    char m_b[40];
    void init(int n) __asm__("FUN_08777400");
    void add(El090d50a8 *e) __asm__("FUN_08778968");
    int assign(Lst090d50a8 *o) __asm__("FUN_08780c34");
    void fini() __asm__("FUN_08776d68");
};

struct M090d50a8 {
    short m_0;
    short m_2;
    char m_pad4[4];
    long long m_8;
    int m_16;
    int m_20;
    long long m_24;
    int m_32;
    int m_36;
    int m_40;
    Lst090d50a8 m_44;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    long long m_100;
    int m_108;
    char m_pad112[8];
    long long m_120;
    int m_128;
    int m_132;
    long long m_136;
    int m_144;
    char m_pad148[4];
    int m_152;
    M090d50a8();
    ~M090d50a8();
    void send() __asm__("FUN_090d5088");
};

struct P090d50a8 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_08703df4");
    void get2(long long *x) __asm__("FUN_09052ae4");
    void get3(int *x) __asm__("FUN_09052b3c");
    void getE(El090d50a8 *e) __asm__("FUN_090d32f0");
};

struct S090d50a8 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090d50a8 *p) __asm__("FUN_090d50a8");
};

int S090d50a8::f(P090d50a8 *p)
{
    CHBTrace trace(&trace090d50a8);
    if (!p)
        hbAssertFailed(1441, file090d50a8);
    short v = p->m_36;
    M090d50a8 m;
    Lst090d50a8 L;
    El090d50a8 e;
    long long x228;
    int x236;
    long long x240;
    int x248;
    int x252;
    int x256;
    int x260;
    long long x264;
    long long x272;
    int x280;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1001) {
        p->get2(&m.m_8);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        p->get2(&x228);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_16 = x228;
        goto ok;
    }
    if (v == 1002) {
        p->get3(&m.m_20);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        goto ok;
    }
    if (v == 1003) {
        p->get2(&m.m_24);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        p->get0(&x236);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_32 = x236;
        p->get0(&m.m_36);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        p->get2(&x240);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_40 = x240;
        goto ok;
    }
    if (v == 1004) {
        p->get0(&x248);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        int n = x248;
        L.init(n);
        for (int i = 0; i < n; i++) {
            e.init();
            p->getE(&e);
            if (lockStatus(&lock090d50a8) != -1) {
                e.fini();
                L.fini();
                return 0;
            }
            L.add(&e);
            e.fini();
        }
        m.m_44.assign(&L);
        L.fini();
        goto ok;
    }
    if (v == 1005) {
        p->get3(&m.m_84);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        goto ok;
    }
    if (v == 1006) {
        p->get3(&m.m_88);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        p->get0(&x252);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_92 = x252;
        p->get0(&x256);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_96 = x256;
        p->get2(&m.m_100);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        p->get0(&x260);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_108 = x260;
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
    if (v == 1012)
        goto ok;
    if (v == 1013) {
        p->get2(&m.m_120);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        p->get2(&x264);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_128 = x264;
        p->get1(&m.m_132);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        goto ok;
    }
    if (v == 1014) {
        p->get2(&m.m_136);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        p->get2(&x272);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_144 = x272;
        goto ok;
    }
    if (v == 1015)
        goto ok;
    if (v == 1016)
        goto ok;
    if (v == 1000) {
        p->get0(&x280);
        if (lockStatus(&lock090d50a8) != -1)
            return 0;
        m.m_152 = x280;
        goto ok;
    }
    trace.error(msg090d50a8, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

