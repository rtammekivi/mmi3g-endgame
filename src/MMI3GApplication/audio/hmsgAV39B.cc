/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M39BC1Eisiiii=0x08700b78 _ZN4M39BnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock39B __asm__("d_09cf5e04");

struct M39B {
    M39B(int a, short b, int c, int d, int e, int f);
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

struct S39B {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M39B *m) __asm__("FUN_086fe934");
    void f090cfb80(unsigned p) __asm__("FUN_090cfb80");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S39B *, unsigned);
char *at080d3950(char *, int) __asm__("FUN_080d3950");
char *at08777728(char *, int) __asm__("FUN_08777728");
char *at0877793c(char *, int) __asm__("FUN_0877793c");
char *at08777a60(char *, int) __asm__("FUN_08777a60");
char *at0878560c(char *, int) __asm__("FUN_0878560c");
char *at090cfb48(char *, int) __asm__("FUN_090cfb48");
void h09052abclonglong(M39B *, long long) __asm__("FUN_09052abc");
void h09052abcunsignedlonglong(M39B *, unsigned long long) __asm__("FUN_09052abc");
void h09052b14int(M39B *, int) __asm__("FUN_09052b14");
void h090ce3c4char(M39B *, char *) __asm__("FUN_090ce3c4");
void h090ce44cchar(M39B *, char *) __asm__("FUN_090ce44c");
void h090ce4e4int(M39B *, int *) __asm__("FUN_090ce4e4");
void h090ce650int(M39B *, int *) __asm__("FUN_090ce650");
void h090ce6bcchar(M39B *, char *) __asm__("FUN_090ce6bc");
void h090ce75cchar(M39B *, char *) __asm__("FUN_090ce75c");
void h090ce858int(M39B *, int *) __asm__("FUN_090ce858");
void h090ceb94char(M39B *, char *) __asm__("FUN_090ceb94");
void h090cec8cint(M39B *, int *) __asm__("FUN_090cec8c");
extern const CHBTraceInfo trace090cfb80 __asm__("d_09d7f260");
extern const char file090cfb80[] __asm__("s_099adcf4");
extern const char msg090cfb80_0[] __asm__("s_099af320");
extern const char msg090cfb80_1[] __asm__("s_099af350");
extern const char msg090cfb80_2[] __asm__("s_099af384");
extern const char msg090cfb80_3[] __asm__("s_099af3b4");
extern const char msg090cfb80_4[] __asm__("s_099af3e8");
extern const char msg090cfb80_5[] __asm__("s_099af424");
extern const char msg090cfb80_6[] __asm__("s_099af45c");
extern const char msg090cfb80_7[] __asm__("s_099af49c");
extern const char msg090cfb80_8[] __asm__("s_099af4d0");
extern const char msg090cfb80_9[] __asm__("s_099af504");
extern const char msg090cfb80_10[] __asm__("s_099af53c");
extern const char msg090cfb80_11[] __asm__("s_099af574");
extern const char msg090cfb80_12[] __asm__("s_099af5ac");
extern const char msg090cfb80_13[] __asm__("s_099af5e4");
extern const char msg090cfb80_14[] __asm__("s_099af61c");
extern const char msg090cfb80_15[] __asm__("s_099af654");
extern const char msg090cfb80_16[] __asm__("s_099af688");
extern const char msg090cfb80_17[] __asm__("s_099af6bc");
extern const char msg090cfb80_18[] __asm__("s_099af6f4");
extern const char msg090cfb80_19[] __asm__("s_099af72c");
extern const char msg090cfb80_20[] __asm__("s_099af768");
extern const char msg090cfb80_21[] __asm__("s_099af7a0");
extern const char msg090cfb80_22[] __asm__("s_099af7d4");
extern const char msg090cfb80_23[] __asm__("s_099af810");
extern const char msg090cfb80_24[] __asm__("s_099af848");
extern const char msg090cfb80_25[] __asm__("s_099af884");
extern const char msg090cfb80_26[] __asm__("s_099af8c0");
extern const char msg090cfb80_27[] __asm__("s_099af8f8");
extern const char msg090cfb80_28[] __asm__("s_099af930");
extern const char msg090cfb80_29[] __asm__("s_099af96c");
extern const char msg090cfb80_30[] __asm__("s_099af9a8");
extern const char msg090cfb80_31[] __asm__("s_099af9dc");
extern const char msg090cfb80_32[] __asm__("s_099afa14");
extern const char msg090cfb80_33[] __asm__("s_099afa48");
extern const char msg090cfb80_34[] __asm__("s_099afa8c");

void S39B::f090cfb80(unsigned p)
{
    CHBTrace trace(&trace090cfb80);
    if (!sub().m_y)
        hbAssertFailed(2566, file090cfb80);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M39B *m = new M39B(55, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(2575, file090cfb80);
    if (p == 0x80000000) {
        trace.info(msg090cfb80_0, name(), 2004);
        m->m_32 = 4;
        m->m_36 = 2004;
        char *list = sub().m_y + 644;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r11") = 0; i < n; i++) {
            h090ceb94char(m, at0877793c(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        {
            const int &r = *(int *)(sub().m_y + 684);
            m->put(r);
        }
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg090cfb80_1, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 688;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000004) {
        trace.info(msg090cfb80_2, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        const long long &q2 = *(long long *)(sub().m_y + 692);
        h09052abclonglong(m, q2);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        int k5 = 700;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k5));
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg090cfb80_3, name(), 2005);
        m->m_32 = 4;
        m->m_36 = 2005;
        h090ce858int(m, (int *)(sub().m_y + 704));
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000002) {
        trace.info(msg090cfb80_4, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        const long long &q2 = *(long long *)(sub().m_y + 692);
        h09052abclonglong(m, q2);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 796));
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000005) {
        trace.info(msg090cfb80_5, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        int k2 = 800;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k2));
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000006) {
        trace.info(msg090cfb80_6, name(), 2006);
        m->m_32 = 4;
        m->m_36 = 2006;
        {
            int k = 804;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39B) != -1)
            goto fail;
        int k5 = 808;
        h09052b14int(m, *(int *)(sub().m_y + k5));
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000007) {
        trace.info(msg090cfb80_7, name(), 2007);
        m->m_32 = 4;
        m->m_36 = 2007;
        {
            int k = 812;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 10;
        char *y0 = sub().m_y;
        int k = 524;
        int t = *(int *)(y0 + k);
        {
            const int &r = *(int *)(y0 + 100);
            m->put(r);
        }
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_8, name(), 10, conv(t));
        goto ok;
    } else if (p == 0xc000000a) {
        m->m_32 = 2;
        m->m_36 = 11;
        char *y0 = sub().m_y;
        int k = 536;
        int t = *(int *)(y0 + k);
        const int &hr0 = *(int *)(y0 + 104);
        h09052b14int(m, hr0);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_9, name(), 11, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 12;
        char *y0 = sub().m_y;
        int k = 512;
        int t = *(int *)(y0 + k);
        {
            const int &r = *(int *)(y0 + 108);
            m->put(r);
        }
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_10, name(), 12, conv(t));
        goto ok;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 13;
        char *y0 = sub().m_y;
        int k = 496;
        int t = *(int *)(y0 + k);
        {
            const int &r = *(int *)(y0 + 112);
            m->put(r);
        }
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_11, name(), 13, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 14;
        char *y0 = sub().m_y;
        int k = 504;
        int t = *(int *)(y0 + k);
        h090cec8cint(m, (int *)(y0 + 116));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_12, name(), 14, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 15;
        char *y0 = sub().m_y;
        int k = 520;
        int t = *(int *)(y0 + k);
        char *list = y0 + 128;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r8") = 0; i < n; i++) {
            h090ceb94char(m, at0877793c(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_13, name(), 15, conv(t));
        goto ok;
    } else if (p == 0xc0000009) {
        m->m_32 = 2;
        m->m_36 = 16;
        char *y0 = sub().m_y;
        int k = 532;
        int t = *(int *)(y0 + k);
        char *list = y0 + 168;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r8") = 0; i < n; i++) {
            h090ceb94char(m, at0877793c(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_14, name(), 16, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 17;
        char *y0 = sub().m_y;
        int k = 508;
        int t = *(int *)(y0 + k);
        char *list = y0 + 208;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r8") = 0; i < n; i++) {
            h090ce75cchar(m, at08777728(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_15, name(), 17, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 19;
        char *y0 = sub().m_y;
        int k = 528;
        int t = *(int *)(y0 + k);
        char *list = y0 + 252;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r8") = 0; i < n; i++) {
            h090ce6bcchar(m, at08777a60(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_16, name(), 19, conv(t));
        goto ok;
    } else if (p == 0xc0000010) {
        m->m_32 = 2;
        m->m_36 = 18;
        char *y0 = sub().m_y;
        int k = 560;
        int t = *(int *)(y0 + k);
        h090ce4e4int(m, (int *)(y0 + 288));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_17, name(), 18, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 20;
        char *y0 = sub().m_y;
        int k = 500;
        int t = *(int *)(y0 + k);
        h090ce650int(m, (int *)(y0 + 360));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_18, name(), 20, conv(t));
        goto ok;
    } else if (p == 0xc0000011) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int k = 564;
        int t = *(int *)(y0 + k);
        char *list = y0 + 372;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r8") = 0; i < n; i++) {
            h090ce3c4char(m, at0878560c(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_19, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000012) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int k = 568;
        int t = *(int *)(y0 + k);
        {
            int k = 400;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_20, name(), 9, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 21;
        int k = 516;
        int t = *(int *)(sub().m_y + k);
        int k0 = 404;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_21, name(), 21, conv(t));
        goto ok;
    } else if (p == 0xc000000b) {
        m->m_32 = 2;
        m->m_36 = 22;
        int k = 540;
        int t = *(int *)(sub().m_y + k);
        int k0 = 408;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_22, name(), 22, conv(t));
        goto ok;
    } else if (p == 0xc0000013) {
        m->m_32 = 2;
        m->m_36 = 7;
        int k = 572;
        int t = *(int *)(sub().m_y + k);
        int k0 = 412;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_23, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc000000c) {
        m->m_32 = 2;
        m->m_36 = 23;
        char *y0 = sub().m_y;
        int k = 544;
        int t = *(int *)(y0 + k);
        char *list = y0 + 416;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r8") = 0; i < n; i++) {
            h090ce44cchar(m, at090cfb48(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_24, name(), 23, conv(t));
        goto ok;
    } else if (p == 0xc000000d) {
        m->m_32 = 2;
        m->m_36 = 24;
        int k = 548;
        int t = *(int *)(sub().m_y + k);
        int k0 = 448;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_25, name(), 24, conv(t));
        goto ok;
    } else if (p == 0xc0000014) {
        m->m_32 = 2;
        m->m_36 = 25;
        char *y0 = sub().m_y;
        int k = 576;
        int t = *(int *)(y0 + k);
        char *list = y0 + 452;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39B) != -1)
            goto fail;
        for (register int i __asm__("r8") = 0; i < n; i++) {
            h09052abcunsignedlonglong(m, (unsigned)*(int *)at080d3950(list, i));
            if (lockStatus(&lock39B) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_26, name(), 25, conv(t));
        goto ok;
    } else if (p == 0xc000000e) {
        m->m_32 = 2;
        m->m_36 = 26;
        int k = 552;
        int t = *(int *)(sub().m_y + k);
        int k0 = 468;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_27, name(), 26, conv(t));
        goto ok;
    } else if (p == 0xc000000f) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 556;
        int t = *(int *)(y0 + k);
        m->putp((int *)(y0 + 472));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_28, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000015) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 580;
        int t = *(int *)(y0 + k);
        {
            int k = 476;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_29, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000016) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 584;
        int t = *(int *)(y0 + k);
        {
            int k = 480;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_30, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000017) {
        m->m_32 = 2;
        m->m_36 = 3;
        int k = 588;
        int t = *(int *)(sub().m_y + k);
        int k0 = 484;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_31, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000018) {
        m->m_32 = 2;
        m->m_36 = 2;
        int k = 592;
        int t = *(int *)(sub().m_y + k);
        int k0 = 488;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_32, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000019) {
        m->m_32 = 2;
        m->m_36 = 1;
        int k = 596;
        int t = *(int *)(sub().m_y + k);
        int k0 = 492;
        h09052abcunsignedlonglong(m, (unsigned)*(int *)(sub().m_y + k0));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39B) != -1)
            goto fail;
        trace.info(msg090cfb80_33, name(), 1, conv(t));
        goto ok;
    } else {
        trace.error(msg090cfb80_34, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(3206, file090cfb80);
    if (!send(m))
        hbAssertFailed(3208, file090cfb80);
    return;
fail:
    if (lockStatus(&lock39B) == -1)
        hbAssertFailed(3215, file090cfb80);
done:
    if (m)
        m->v1();
}
