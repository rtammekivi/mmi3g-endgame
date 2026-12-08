/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M39AC1Eisiiii=0x08700b78 _ZN4M39AnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock39A __asm__("d_09cf5e04");

struct M39A {
    M39A(int a, short b, int c, int d, int e, int f);
    void *operator new(unsigned size) throw();
    virtual void v0();
    virtual void v1();
    void put(int v) __asm__("FUN_08700a80");
    void putp(int *v) __asm__("FUN_08700aa8");
    char m_pad[28];
    int m_32;
    short m_36;
    char m_tail[42];
};

struct S39A {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M39A *m) __asm__("FUN_086fe934");
    void f090a7bbc(unsigned p) __asm__("FUN_090a7bbc");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S39A *, unsigned);
void h09052b14int(M39A *, int) __asm__("FUN_09052b14");
void h090a672cint(M39A *, int *) __asm__("FUN_090a672c");
void h090a67f4int(M39A *, int *) __asm__("FUN_090a67f4");
void h090a6954int(M39A *, int *) __asm__("FUN_090a6954");
void h090a6a04int(M39A *, int *) __asm__("FUN_090a6a04");
void h090a6aacint(M39A *, int *) __asm__("FUN_090a6aac");
void h090a6b54int(M39A *, int *) __asm__("FUN_090a6b54");
void h090a6bfcint(M39A *, int *) __asm__("FUN_090a6bfc");
void h090a6c94int(M39A *, int *) __asm__("FUN_090a6c94");
void h090a6d2cint(M39A *, int *) __asm__("FUN_090a6d2c");
void h090a6ee4int(M39A *, int *) __asm__("FUN_090a6ee4");
void h090a6fdcint(M39A *, int *) __asm__("FUN_090a6fdc");
void h090a7044int(M39A *, int *) __asm__("FUN_090a7044");
extern const CHBTraceInfo trace090a7bbc __asm__("d_09d7ea40");
extern const char file090a7bbc[] __asm__("s_0999af04");
extern const char msg090a7bbc_0[] __asm__("s_0999cb4c");
extern const char msg090a7bbc_1[] __asm__("s_0999cb94");
extern const char msg090a7bbc_2[] __asm__("s_0999cbdc");
extern const char msg090a7bbc_3[] __asm__("s_0999cc1c");
extern const char msg090a7bbc_4[] __asm__("s_0999cc60");
extern const char msg090a7bbc_5[] __asm__("s_0999cca8");
extern const char msg090a7bbc_6[] __asm__("s_0999ccf0");
extern const char msg090a7bbc_7[] __asm__("s_0999cd38");
extern const char msg090a7bbc_8[] __asm__("s_0999cd80");
extern const char msg090a7bbc_9[] __asm__("s_0999cdc8");
extern const char msg090a7bbc_10[] __asm__("s_0999ce10");
extern const char msg090a7bbc_11[] __asm__("s_0999ce58");
extern const char msg090a7bbc_12[] __asm__("s_0999ce98");
extern const char msg090a7bbc_13[] __asm__("s_0999ced8");
extern const char msg090a7bbc_14[] __asm__("s_0999cf20");
extern const char msg090a7bbc_15[] __asm__("s_0999cf60");
extern const char msg090a7bbc_16[] __asm__("s_0999cf94");
extern const char msg090a7bbc_17[] __asm__("s_0999cfd0");
extern const char msg090a7bbc_18[] __asm__("s_0999d010");
extern const char msg090a7bbc_19[] __asm__("s_0999d04c");
extern const char msg090a7bbc_20[] __asm__("s_0999d08c");
extern const char msg090a7bbc_21[] __asm__("s_0999d0c4");
extern const char msg090a7bbc_22[] __asm__("s_0999d100");
extern const char msg090a7bbc_23[] __asm__("s_0999d134");
extern const char msg090a7bbc_24[] __asm__("s_0999d178");
extern const char msg090a7bbc_25[] __asm__("s_0999d1bc");
extern const char msg090a7bbc_26[] __asm__("s_0999d204");
extern const char msg090a7bbc_27[] __asm__("s_0999d244");
extern const char msg090a7bbc_28[] __asm__("s_0999d284");
extern const char msg090a7bbc_29[] __asm__("s_0999d2c8");
extern const char msg090a7bbc_30[] __asm__("s_0999d308");
extern const char msg090a7bbc_31[] __asm__("s_0999d344");
extern const char msg090a7bbc_32[] __asm__("s_0999d380");
extern const char msg090a7bbc_33[] __asm__("s_0999d3bc");
extern const char msg090a7bbc_34[] __asm__("s_0999d3fc");
extern const char msg090a7bbc_35[] __asm__("s_0999d43c");
extern const char msg090a7bbc_36[] __asm__("s_0999d478");
extern const char msg090a7bbc_37[] __asm__("s_0999d4b4");
extern const char msg090a7bbc_38[] __asm__("s_0999d4f0");
extern const char msg090a7bbc_39[] __asm__("s_0999d530");

void S39A::f090a7bbc(unsigned p)
{
    CHBTrace trace(&trace090a7bbc);
    if (!sub().m_y)
        hbAssertFailed(2540, file090a7bbc);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M39A *m = new M39A(31, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(2549, file090a7bbc);
    if (p == 0x80000000) {
        trace.info(msg090a7bbc_0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
    } else if (p == 0x80000001) {
        trace.info(msg090a7bbc_1, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 520;
        int t = *(int *)(y0 + k);
        h090a672cint(m, (int *)(y0 + 100));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_2, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y0 = sub().m_y;
        int k = 524;
        int t = *(int *)(y0 + k);
        {
            int k = 132;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_3, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int k = 552;
        int t = *(int *)(y0 + k);
        int k0 = 136;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_4, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 548;
        int t = *(int *)(y0 + k);
        int k0 = 140;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_5, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 528;
        int t = *(int *)(y0 + k);
        int k0 = 144;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_6, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 532;
        int t = *(int *)(y0 + k);
        int k0 = 148;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_7, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int k = 536;
        int t = *(int *)(y0 + k);
        int k0 = 152;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_8, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int k = 540;
        int t = *(int *)(y0 + k);
        int k0 = 156;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_9, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int k = 544;
        int t = *(int *)(y0 + k);
        int k0 = 160;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_10, name(), 9, conv(t));
        goto ok;
    } else if (p == 0xc0000009) {
        m->m_32 = 2;
        m->m_36 = 10;
        char *y0 = sub().m_y;
        int k = 556;
        int t = *(int *)(y0 + k);
        {
            int k = 164;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_11, name(), 10, conv(t));
        goto ok;
    } else if (p == 0xc000000a) {
        m->m_32 = 2;
        m->m_36 = 11;
        char *y0 = sub().m_y;
        int k = 560;
        int t = *(int *)(y0 + k);
        {
            int k = 168;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_12, name(), 11, conv(t));
        goto ok;
    } else if (p == 0xc000000b) {
        m->m_32 = 2;
        m->m_36 = 12;
        char *y0 = sub().m_y;
        int k = 564;
        int t = *(int *)(y0 + k);
        int k0 = 172;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_13, name(), 12, conv(t));
        goto ok;
    } else if (p == 0xc000000c) {
        m->m_32 = 2;
        m->m_36 = 13;
        char *y0 = sub().m_y;
        int k = 568;
        int t = *(int *)(y0 + k);
        int k0 = 176;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_14, name(), 13, conv(t));
        goto ok;
    } else if (p == 0xc000000d) {
        m->m_32 = 2;
        m->m_36 = 14;
        char *y0 = sub().m_y;
        int k = 572;
        int t = *(int *)(y0 + k);
        h090a67f4int(m, (int *)(y0 + 180));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_15, name(), 14, conv(t));
        goto ok;
    } else if (p == 0xc000000e) {
        m->m_32 = 2;
        m->m_36 = 15;
        char *y0 = sub().m_y;
        int k = 576;
        int t = *(int *)(y0 + k);
        h090a6954int(m, (int *)(y0 + 212));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_16, name(), 15, conv(t));
        goto ok;
    } else if (p == 0xc000000f) {
        m->m_32 = 2;
        m->m_36 = 16;
        char *y0 = sub().m_y;
        int k = 580;
        int t = *(int *)(y0 + k);
        h090a6a04int(m, (int *)(y0 + 252));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_17, name(), 16, conv(t));
        goto ok;
    } else if (p == 0xc0000010) {
        m->m_32 = 2;
        m->m_36 = 17;
        char *y0 = sub().m_y;
        int k = 584;
        int t = *(int *)(y0 + k);
        h090a6aacint(m, (int *)(y0 + 276));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_18, name(), 17, conv(t));
        goto ok;
    } else if (p == 0xc0000011) {
        m->m_32 = 2;
        m->m_36 = 18;
        char *y0 = sub().m_y;
        int k = 588;
        int t = *(int *)(y0 + k);
        h090a6b54int(m, (int *)(y0 + 300));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_19, name(), 18, conv(t));
        goto ok;
    } else if (p == 0xc0000012) {
        m->m_32 = 2;
        m->m_36 = 19;
        char *y0 = sub().m_y;
        int k = 592;
        int t = *(int *)(y0 + k);
        h090a6c94int(m, (int *)(y0 + 324));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_20, name(), 19, conv(t));
        goto ok;
    } else if (p == 0xc0000013) {
        m->m_32 = 2;
        m->m_36 = 20;
        char *y0 = sub().m_y;
        int k = 596;
        int t = *(int *)(y0 + k);
        h090a6bfcint(m, (int *)(y0 + 344));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_21, name(), 20, conv(t));
        goto ok;
    } else if (p == 0xc0000014) {
        m->m_32 = 2;
        m->m_36 = 21;
        char *y0 = sub().m_y;
        int k = 600;
        int t = *(int *)(y0 + k);
        int k0 = 364;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_22, name(), 21, conv(t));
        goto ok;
    } else if (p == 0xc0000015) {
        m->m_32 = 2;
        m->m_36 = 22;
        char *y0 = sub().m_y;
        int k = 604;
        int t = *(int *)(y0 + k);
        h090a6d2cint(m, (int *)(y0 + 368));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_23, name(), 22, conv(t));
        goto ok;
    } else if (p == 0xc0000016) {
        m->m_32 = 2;
        m->m_36 = 23;
        char *y0 = sub().m_y;
        int k = 608;
        int t = *(int *)(y0 + k);
        int k0 = 424;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_24, name(), 23, conv(t));
        goto ok;
    } else if (p == 0xc0000017) {
        m->m_32 = 2;
        m->m_36 = 24;
        char *y0 = sub().m_y;
        int k = 612;
        int t = *(int *)(y0 + k);
        int k0 = 428;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_25, name(), 24, conv(t));
        goto ok;
    } else if (p == 0xc0000018) {
        m->m_32 = 2;
        m->m_36 = 25;
        char *y0 = sub().m_y;
        int k = 616;
        int t = *(int *)(y0 + k);
        int k0 = 432;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_26, name(), 25, conv(t));
        goto ok;
    } else if (p == 0xc0000019) {
        m->m_32 = 2;
        m->m_36 = 26;
        char *y0 = sub().m_y;
        int k = 620;
        int t = *(int *)(y0 + k);
        int k0 = 436;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_27, name(), 26, conv(t));
        goto ok;
    } else if (p == 0xc000001a) {
        m->m_32 = 2;
        m->m_36 = 27;
        char *y0 = sub().m_y;
        int k = 624;
        int t = *(int *)(y0 + k);
        h090a6ee4int(m, (int *)(y0 + 440));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_28, name(), 27, conv(t));
        goto ok;
    } else if (p == 0xc000001b) {
        m->m_32 = 2;
        m->m_36 = 28;
        char *y0 = sub().m_y;
        int k = 628;
        int t = *(int *)(y0 + k);
        int k0 = 456;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_29, name(), 28, conv(t));
        goto ok;
    } else if (p == 0xc000001c) {
        m->m_32 = 2;
        m->m_36 = 29;
        char *y0 = sub().m_y;
        int k = 632;
        int t = *(int *)(y0 + k);
        int k0 = 460;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_30, name(), 29, conv(t));
        goto ok;
    } else if (p == 0xc000001d) {
        m->m_32 = 2;
        m->m_36 = 30;
        char *y0 = sub().m_y;
        int k = 636;
        int t = *(int *)(y0 + k);
        h090a6fdcint(m, (int *)(y0 + 464));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_31, name(), 30, conv(t));
        goto ok;
    } else if (p == 0xc000001e) {
        m->m_32 = 2;
        m->m_36 = 31;
        char *y0 = sub().m_y;
        int k = 640;
        int t = *(int *)(y0 + k);
        h090a7044int(m, (int *)(y0 + 472));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_32, name(), 31, conv(t));
        goto ok;
    } else if (p == 0xc000001f) {
        m->m_32 = 2;
        m->m_36 = 32;
        char *y0 = sub().m_y;
        int k = 644;
        int t = *(int *)(y0 + k);
        int k0 = 496;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_33, name(), 32, conv(t));
        goto ok;
    } else if (p == 0xc0000022) {
        m->m_32 = 2;
        m->m_36 = 33;
        char *y0 = sub().m_y;
        int k = 656;
        int t = *(int *)(y0 + k);
        int k0 = 500;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_34, name(), 33, conv(t));
        goto ok;
    } else if (p == 0xc0000020) {
        m->m_32 = 2;
        m->m_36 = 34;
        char *y0 = sub().m_y;
        int k = 648;
        int t = *(int *)(y0 + k);
        int k0 = 504;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_35, name(), 34, conv(t));
        goto ok;
    } else if (p == 0xc0000021) {
        m->m_32 = 2;
        m->m_36 = 35;
        char *y0 = sub().m_y;
        int k = 652;
        int t = *(int *)(y0 + k);
        int k0 = 508;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_36, name(), 35, conv(t));
        goto ok;
    } else if (p == 0xc0000023) {
        m->m_32 = 2;
        m->m_36 = 36;
        char *y0 = sub().m_y;
        int k = 660;
        int t = *(int *)(y0 + k);
        int k0 = 512;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_37, name(), 36, conv(t));
        goto ok;
    } else if (p == 0xc0000024) {
        m->m_32 = 2;
        m->m_36 = 37;
        char *y0 = sub().m_y;
        int k = 664;
        int t = *(int *)(y0 + k);
        {
            int k = 516;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock39A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39A) != -1)
            goto fail;
        trace.info(msg090a7bbc_38, name(), 37, conv(t));
        goto ok;
    } else {
        trace.error(msg090a7bbc_39, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(3174, file090a7bbc);
    if (!send(m))
        hbAssertFailed(3176, file090a7bbc);
    return;
fail:
    if (lockStatus(&lock39A) == -1)
        hbAssertFailed(3183, file090a7bbc);
done:
    if (m)
        m->v1();
}
