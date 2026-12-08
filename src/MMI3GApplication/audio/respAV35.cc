/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9M090f71b8C1Ev=0x090f4d48 _ZN9M090f71b8D1Ev=0x090f4d80 _ZN9M090b0c34C1Ev=0x090ad66c _ZN9M090b0c34D1Ev=0x090ad6e0 _ZN9M09098640C1Ev=0x09095388 _ZN9M09098640D1Ev=0x090953fc _ZN9M090a9394C1Ev=0x090a5258 _ZN9M090a9394D1Ev=0x090a5284 _ZN9M090c0600C1Ev=0x090bd814 _ZN9M090c0600D1Ev=0x090bd82c _ZN9M090ca614C1Ev=0x090c8ff4 _ZN9M090ca614D1Ev=0x090c9020 _ZN9M0909b2d0C1Ev=0x090994c8 _ZN9M0909b2d0D1Ev=0x0909950c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090f71b8 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090f71b8 __asm__("d_09d7f8ac");
extern const char file090f71b8[] __asm__("s_099be644");
extern const char msg090f71b8[] __asm__("s_099bf678");

struct M090f71b8 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    char m_56;
    char m_pad57[3];
    int m_60;
    int m_64;
    int m_68;
    M090f71b8();
    ~M090f71b8();
    void send() __asm__("FUN_090f7198");
};

struct P090f71b8 {
    char m_pad[36];
    short m_36;
    void get0(short *x) __asm__("FUN_086fcf04");
    void get1(int *x) __asm__("FUN_086fcf34");
    void get2(int *x) __asm__("FUN_08703df4");
    void get3(long long *x) __asm__("FUN_09052ae4");
};

struct S090f71b8 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090f71b8 *p) __asm__("FUN_090f71b8");
};

int S090f71b8::f(P090f71b8 *p)
{
    CHBTrace trace(&trace090f71b8);
    if (!p)
        hbAssertFailed(1316, file090f71b8);
    short v = p->m_36;
    M090f71b8 m;
    short x76;
    long long x80;
    long long x88;
    int x96;
    int x100;
    long long x104;
    int x112;
    int x116;
    int x120;
    int x124;
    long long x128;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get3(&x80);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_8 = x80;
        goto ok;
    }
    if (v == 1001) {
        p->get3(&x88);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_12 = x88;
        goto ok;
    }
    if (v == 1002) {
        p->get2(&m.m_16);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        p->get2(&m.m_20);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        p->get1(&x96);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_24 = x96;
        goto ok;
    }
    if (v == 1003) {
        p->get2(&m.m_28);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        p->get2(&m.m_32);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        p->get1(&x100);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_36 = x100;
        goto ok;
    }
    if (v == 1004) {
        p->get3(&x104);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_40 = x104;
        goto ok;
    }
    if (v == 1005) {
        p->get1(&x112);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_44 = x112;
        p->get1(&x116);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_48 = x116;
        goto ok;
    }
    if (v == 1006) {
        p->get2(&m.m_52);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        goto ok;
    }
    if (v == 1007) {
        p->get0(&x76);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_56 = x76;
        goto ok;
    }
    if (v == 1008) {
        p->get1(&x120);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_60 = x120;
        goto ok;
    }
    if (v == 1009) {
        p->get1(&x124);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_64 = x124;
        goto ok;
    }
    if (v == 1010) {
        p->get3(&x128);
        if (lockStatus(&lock090f71b8) != -1)
            return 0;
        m.m_68 = x128;
        goto ok;
    }
    trace.error(msg090f71b8, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock090b0c34 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090b0c34 __asm__("d_09d7eb8c");
extern const char file090b0c34[] __asm__("s_0999f574");
extern const char msg090b0c34[] __asm__("s_099a0b9c");

struct M090b0c34 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    char m_pad12[12];
    int m_24;
    int m_28;
    char m_pad32[4];
    int m_36;
    int m_40;
    char m_pad44[60];
    int m_104;
    char m_pad108[44];
    int m_152;
    char m_pad156[8];
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
    int m_184;
    int m_188;
    int m_192;
    int m_196;
    int m_200;
    int m_204;
    M090b0c34();
    ~M090b0c34();
    void send() __asm__("FUN_090b0c14");
};

struct P090b0c34 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_08703df4");
    void get2(int *x) __asm__("FUN_09052b3c");
    void get3(int *x) __asm__("FUN_090ae674");
    void get4(int *x) __asm__("FUN_090ae704");
    void get5(int *x) __asm__("FUN_090ae810");
    void get6(int *x) __asm__("FUN_090aea2c");
    void get7(int *x) __asm__("FUN_090aeccc");
    void get8(int *x) __asm__("FUN_090aeddc");
};

struct S090b0c34 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090b0c34 *p) __asm__("FUN_090b0c34");
};

int S090b0c34::f(P090b0c34 *p)
{
    CHBTrace trace(&trace090b0c34);
    if (!p)
        hbAssertFailed(2292, file090b0c34);
    short v = p->m_36;
    M090b0c34 m;
    int x212;
    int x216;
    int x220;
    int x224;
    int x228;
    int x232;
    int x236;
    int x240;
    int x244;
    int x248;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get3(&m.m_8);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    if (v == 1001) {
        p->get4(&m.m_24);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    if (v == 1002) {
        p->get5(&m.m_28);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    if (v == 1003) {
        p->get0(&x212);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_36 = x212;
        goto ok;
    }
    if (v == 1004) {
        p->get6(&m.m_40);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    if (v == 1005) {
        p->get7(&m.m_104);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    if (v == 1006) {
        p->get8(&m.m_152);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    if (v == 1007) {
        p->get2(&m.m_164);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    if (v == 1008) {
        p->get0(&x216);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_168 = x216;
        goto ok;
    }
    if (v == 1009) {
        p->get0(&x220);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_172 = x220;
        goto ok;
    }
    if (v == 1010) {
        p->get0(&x224);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_176 = x224;
        goto ok;
    }
    if (v == 1011) {
        p->get0(&x228);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_180 = x228;
        goto ok;
    }
    if (v == 1012) {
        p->get0(&x232);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_184 = x232;
        goto ok;
    }
    if (v == 1013) {
        p->get0(&x236);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_188 = x236;
        goto ok;
    }
    if (v == 1014) {
        p->get0(&x240);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_192 = x240;
        goto ok;
    }
    if (v == 1015) {
        p->get0(&x244);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_196 = x244;
        goto ok;
    }
    if (v == 1016) {
        p->get0(&x248);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        m.m_200 = x248;
        goto ok;
    }
    if (v == 1017) {
        p->get1(&m.m_204);
        if (lockStatus(&lock090b0c34) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg090b0c34, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock09098640 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace09098640 __asm__("d_09d7e7cc");
extern const char file09098640[] __asm__("s_09993ca8");
extern const char msg09098640[] __asm__("s_09995528");

struct M09098640 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    char m_pad48[4];
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    char m_pad80[4];
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    M09098640();
    ~M09098640();
    void send() __asm__("FUN_09098620");
};

struct P09098640 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_08703df4");
    void get2(long long *x) __asm__("FUN_09052ae4");
    void get3(int *x) __asm__("FUN_09052b3c");
};

struct S09098640 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P09098640 *p) __asm__("FUN_09098640");
};

int S09098640::f(P09098640 *p)
{
    CHBTrace trace(&trace09098640);
    if (!p)
        hbAssertFailed(1404, file09098640);
    short v = p->m_36;
    M09098640 m;
    int x104;
    int x108;
    int x112;
    int x116;
    int x120;
    int x124;
    int x128;
    int x132;
    long long x136;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get0(&x104);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_8 = x104;
        goto ok;
    }
    if (v == 1001) {
        p->get1(&m.m_12);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        p->get0(&x108);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_16 = x108;
        goto ok;
    }
    if (v == 1002) {
        p->get1(&m.m_20);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        goto ok;
    }
    if (v == 1003) {
        p->get1(&m.m_24);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        p->get0(&x112);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_28 = x112;
        goto ok;
    }
    if (v == 1004) {
        p->get1(&m.m_32);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        goto ok;
    }
    if (v == 1005) {
        p->get0(&m.m_36);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        p->get0(&m.m_40);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        p->get0(&x116);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_44 = x116;
        goto ok;
    }
    if (v == 1006)
        goto ok;
    if (v == 1007) {
        p->get1(&m.m_52);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        p->get1(&m.m_56);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        p->get0(&x120);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_60 = x120;
        p->get0(&x124);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_64 = x124;
        goto ok;
    }
    if (v == 1008) {
        p->get1(&m.m_68);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        goto ok;
    }
    if (v == 1009) {
        p->get1(&m.m_72);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        goto ok;
    }
    if (v == 1010) {
        p->get0(&x128);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_76 = x128;
        goto ok;
    }
    if (v == 1011)
        goto ok;
    if (v == 1012)
        goto ok;
    if (v == 1013)
        goto ok;
    if (v == 1014) {
        p->get1(&m.m_84);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        p->get0(&x132);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_88 = x132;
        p->get3(&m.m_92);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        goto ok;
    }
    if (v == 1015) {
        p->get2(&x136);
        if (lockStatus(&lock09098640) != -1)
            return 0;
        m.m_96 = x136;
        goto ok;
    }
    trace.error(msg09098640, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock090a9394 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090a9394 __asm__("d_09d7ea4c");
extern const char file090a9394[] __asm__("s_0999af04");
extern const char msg090a9394[] __asm__("s_0999d5a8");

struct M090a9394 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    char m_pad44[4];
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    char m_pad68[12];
    int m_80;
    int m_84;
    int m_88;
    char m_pad92[4];
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    M090a9394();
    ~M090a9394();
    void send() __asm__("FUN_090a9374");
};

struct P090a9394 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_09052b3c");
    void get2(int *x) __asm__("FUN_090a6e54");
    void get3(int *x) __asm__("FUN_090a6f6c");
};

struct S090a9394 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090a9394 *p) __asm__("FUN_090a9394");
};

int S090a9394::f(P090a9394 *p)
{
    CHBTrace trace(&trace090a9394);
    if (!p)
        hbAssertFailed(2328, file090a9394);
    short v = p->m_36;
    M090a9394 m;
    int x124;
    int x128;
    int x132;
    int x136;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get0(&x124);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        m.m_8 = x124;
        goto ok;
    }
    if (v == 1001) {
        p->get1(&m.m_12);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1002) {
        p->get1(&m.m_16);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1003) {
        p->get1(&m.m_20);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1004) {
        p->get0(&x128);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        m.m_24 = x128;
        goto ok;
    }
    if (v == 1005) {
        p->get0(&x132);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        m.m_28 = x132;
        goto ok;
    }
    if (v == 1006) {
        p->get1(&m.m_32);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1007) {
        p->get1(&m.m_36);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1008) {
        p->get1(&m.m_40);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1009)
        goto ok;
    if (v == 1010)
        goto ok;
    if (v == 1011) {
        p->get1(&m.m_48);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1012) {
        p->get1(&m.m_52);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1013) {
        p->get1(&m.m_56);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1014) {
        p->get1(&m.m_60);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1015) {
        p->get2(&m.m_64);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1016) {
        p->get1(&m.m_80);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1017) {
        p->get1(&m.m_84);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1018) {
        p->get3(&m.m_88);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1019) {
        p->get1(&m.m_96);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1020) {
        p->get1(&m.m_100);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1021) {
        p->get1(&m.m_104);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1022) {
        p->get1(&m.m_108);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1023) {
        p->get1(&m.m_112);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        goto ok;
    }
    if (v == 1024) {
        p->get0(&x136);
        if (lockStatus(&lock090a9394) != -1)
            return 0;
        m.m_116 = x136;
        goto ok;
    }
    trace.error(msg090a9394, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock090c0600 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090c0600 __asm__("d_09d7eeac");
extern const char file090c0600[] __asm__("s_099a72dc");
extern const char msg090c0600[] __asm__("s_099a87c4");

struct M090c0600 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    int m_12;
    short m_16;
    char m_18;
    char m_pad19[1];
    short m_20;
    char m_22;
    char m_pad23[1];
    int m_24;
    int m_28;
    short m_32;
    char m_34;
    char m_pad35[1];
    int m_36;
    int m_40;
    short m_44;
    char m_46;
    char m_pad47[1];
    int m_48;
    short m_52;
    char m_pad54[2];
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    short m_76;
    char m_pad78[2];
    int m_80;
    M090c0600();
    ~M090c0600();
    void send() __asm__("FUN_090c05e0");
};

struct P090c0600 {
    char m_pad[36];
    short m_36;
    void get0(short *x) __asm__("FUN_086fcf04");
    void get1(int *x) __asm__("FUN_086fcf34");
    void get2(int *x) __asm__("FUN_08703df4");
    void get3(long long *x) __asm__("FUN_09052ae4");
    void get4(int *x) __asm__("FUN_09052b3c");
};

struct S090c0600 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090c0600 *p) __asm__("FUN_090c0600");
};

int S090c0600::f(P090c0600 *p)
{
    CHBTrace trace(&trace090c0600);
    if (!p)
        hbAssertFailed(1635, file090c0600);
    short v = p->m_36;
    M090c0600 m;
    short x88;
    short x90;
    short x92;
    short x94;
    int x96;
    long long x100;
    int x108;
    int x112;
    int x116;
    int x120;
    int x124;
    long long x128;
    int x136;
    long long x140;
    int x148;
    int x152;
    int x156;
    int x160;
    int x164;
    int x168;
    int x172;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get1(&x96);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_8 = x96;
        p->get3(&x100);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_12 = x100;
        p->get1(&x108);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_16 = x108;
        p->get0(&x88);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_18 = x88;
        p->get1(&x112);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_20 = x112;
        p->get0(&x90);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_22 = x90;
        goto ok;
    }
    if (v == 1001) {
        p->get1(&x116);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_24 = x116;
        goto ok;
    }
    if (v == 1002) {
        p->get1(&x120);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_28 = x120;
        p->get1(&x124);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_32 = x124;
        p->get0(&x92);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_34 = x92;
        p->get3(&x128);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_36 = x128;
        p->get2(&m.m_40);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        goto ok;
    }
    if (v == 1003) {
        p->get1(&x136);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_44 = x136;
        p->get0(&x94);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_46 = x94;
        p->get3(&x140);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_48 = x140;
        p->get1(&x148);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_52 = x148;
        goto ok;
    }
    if (v == 1004) {
        p->get1(&x152);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_56 = x152;
        goto ok;
    }
    if (v == 1005) {
        p->get4(&m.m_60);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        goto ok;
    }
    if (v == 1006) {
        p->get1(&x156);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_64 = x156;
        goto ok;
    }
    if (v == 1007) {
        p->get1(&x160);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_68 = x160;
        goto ok;
    }
    if (v == 1008) {
        p->get1(&x164);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_72 = x164;
        goto ok;
    }
    if (v == 1009) {
        p->get1(&x168);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_76 = x168;
        goto ok;
    }
    if (v == 1010) {
        p->get1(&x172);
        if (lockStatus(&lock090c0600) != -1)
            return 0;
        m.m_80 = x172;
        goto ok;
    }
    trace.error(msg090c0600, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock090ca614 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace090ca614 __asm__("d_09d7f12c");
extern const char file090ca614[] __asm__("s_099ac0d4");
extern const char msg090ca614[] __asm__("s_099acf5c");

struct M090ca614 {
    short m_0;
    short m_2;
    char m_pad4[4];
    int m_8;
    char m_12;
    char m_13;
    char m_14;
    char m_15;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    char m_68;
    char m_69;
    char m_70;
    char m_71;
    char m_72;
    char m_73;
    char m_74;
    char m_75;
    int m_76;
    int m_80;
    int m_84;
    short m_88;
    short m_90;
    M090ca614();
    ~M090ca614();
    void send() __asm__("FUN_090ca5f4");
};

struct P090ca614 {
    char m_pad[36];
    short m_36;
    void get0(short *x) __asm__("FUN_086fcf04");
    void get1(int *x) __asm__("FUN_086fcf34");
    void get2(int *x) __asm__("FUN_08703df4");
    void get3(long long *x) __asm__("FUN_09052ae4");
    void get4(int *x) __asm__("FUN_09052b3c");
};

struct S090ca614 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P090ca614 *p) __asm__("FUN_090ca614");
};

int S090ca614::f(P090ca614 *p)
{
    CHBTrace trace(&trace090ca614);
    if (!p)
        hbAssertFailed(647, file090ca614);
    short v = p->m_36;
    M090ca614 m;
    short x96;
    short x98;
    short x100;
    short x102;
    short x104;
    short x106;
    short x108;
    short x110;
    short x112;
    short x114;
    short x116;
    short x118;
    long long x120;
    long long x128;
    long long x136;
    long long x144;
    long long x152;
    long long x160;
    long long x168;
    long long x176;
    long long x184;
    int x192;
    int x196;
    int x200;
    int x204;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000) {
        p->get2(&m.m_8);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        goto ok;
    }
    if (v == 1001) {
        p->get0(&x96);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_12 = x96;
        p->get0(&x98);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_13 = x98;
        p->get0(&x100);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_14 = x100;
        p->get0(&x102);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_15 = x102;
        p->get3(&x120);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_16 = x120;
        goto ok;
    }
    if (v == 1002) {
        p->get1(&m.m_20);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        p->get1(&m.m_24);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        p->get1(&m.m_28);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        goto ok;
    }
    if (v == 1003) {
        p->get3(&x128);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_32 = x128;
        p->get3(&x136);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_36 = x136;
        p->get3(&x144);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_40 = x144;
        p->get3(&x152);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_44 = x152;
        p->get3(&x160);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_48 = x160;
        p->get3(&x168);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_52 = x168;
        p->get2(&m.m_56);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        goto ok;
    }
    if (v == 1004) {
        p->get3(&x176);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_60 = x176;
        p->get3(&x184);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_64 = x184;
        goto ok;
    }
    if (v == 1005) {
        p->get0(&x104);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_68 = x104;
        goto ok;
    }
    if (v == 1006) {
        p->get0(&x106);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_69 = x106;
        goto ok;
    }
    if (v == 1007) {
        p->get0(&x108);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_70 = x108;
        goto ok;
    }
    if (v == 1008) {
        p->get0(&x110);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_71 = x110;
        goto ok;
    }
    if (v == 1009) {
        p->get0(&x112);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_72 = x112;
        goto ok;
    }
    if (v == 1010) {
        p->get0(&x114);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_73 = x114;
        goto ok;
    }
    if (v == 1011) {
        p->get0(&x116);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_74 = x116;
        goto ok;
    }
    if (v == 1012) {
        p->get0(&x118);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_75 = x118;
        goto ok;
    }
    if (v == 1013) {
        p->get1(&x192);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_76 = x192;
        goto ok;
    }
    if (v == 1014) {
        p->get4(&m.m_80);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        p->get1(&x196);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_84 = x196;
        goto ok;
    }
    if (v == 1015) {
        p->get1(&x200);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_88 = x200;
        goto ok;
    }
    if (v == 1016) {
        p->get1(&x204);
        if (lockStatus(&lock090ca614) != -1)
            return 0;
        m.m_90 = x204;
        goto ok;
    }
    trace.error(msg090ca614, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

extern char lock0909b2d0 __asm__("d_09cf5e04");
extern const CHBTraceInfo trace0909b2d0 __asm__("d_09d7e86c");
extern const char file0909b2d0[] __asm__("s_09995930");
extern const char msg0909b2d0[] __asm__("s_099968bc");

struct M0909b2d0 {
    short m_0;
    short m_2;
    char m_pad4[8];
    int m_12;
    char m_pad16[4];
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    char m_pad40[4];
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    char m_pad60[4];
    int m_64;
    char m_pad68[4];
    int m_72;
    char m_pad76[4];
    int m_80;
    M0909b2d0();
    ~M0909b2d0();
    void send() __asm__("FUN_0909b2b0");
};

struct P0909b2d0 {
    char m_pad[36];
    short m_36;
    void get0(int *x) __asm__("FUN_086fcf34");
    void get1(int *x) __asm__("FUN_08703df4");
    void get2(long long *x) __asm__("FUN_09052ae4");
};

struct S0909b2d0 {
    short op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int f(P0909b2d0 *p) __asm__("FUN_0909b2d0");
};

int S0909b2d0::f(P0909b2d0 *p)
{
    CHBTrace trace(&trace0909b2d0);
    if (!p)
        hbAssertFailed(854, file0909b2d0);
    short v = p->m_36;
    M0909b2d0 m;
    int x88;
    long long x92;
    long long x100;
    int x108;
    long long x112;
    int x120;
    m.m_0 = op0();
    m.m_2 = v;
    if (v == 1000)
        goto ok;
    if (v == 1001)
        goto ok;
    if (v == 1002) {
        p->get0(&x88);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        m.m_12 = x88;
        goto ok;
    }
    if (v == 1003)
        goto ok;
    if (v == 1004)
        goto ok;
    if (v == 1005)
        goto ok;
    if (v == 1006) {
        p->get1(&m.m_20);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        goto ok;
    }
    if (v == 1007) {
        p->get2(&x92);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        m.m_24 = x92;
        goto ok;
    }
    if (v == 1008) {
        p->get2(&x100);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        m.m_28 = x100;
        goto ok;
    }
    if (v == 1009) {
        p->get0(&x108);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        m.m_32 = x108;
        p->get2(&x112);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        m.m_36 = x112;
        goto ok;
    }
    if (v == 1010)
        goto ok;
    if (v == 1011) {
        p->get0(&x120);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        m.m_44 = x120;
        p->get0(&m.m_48);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        p->get1(&m.m_52);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        goto ok;
    }
    if (v == 1012) {
        p->get1(&m.m_56);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        goto ok;
    }
    if (v == 1013)
        goto ok;
    if (v == 1014) {
        p->get0(&m.m_64);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        goto ok;
    }
    if (v == 1016)
        goto ok;
    if (v == 1017)
        goto ok;
    if (v == 1018) {
        p->get1(&m.m_72);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        goto ok;
    }
    if (v == 1015)
        goto ok;
    if (v == 1019) {
        p->get0(&m.m_80);
        if (lockStatus(&lock0909b2d0) != -1)
            return 0;
        goto ok;
    }
    trace.error(msg0909b2d0, name(), v);
    return 0;
ok:
    m.send();
    return 1;
}

