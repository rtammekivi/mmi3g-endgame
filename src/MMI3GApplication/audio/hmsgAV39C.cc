/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M39CC1Eisiiii=0x08700b78 _ZN4M39CnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock39C __asm__("d_09cf5e04");

struct M39C {
    M39C(int a, short b, int c, int d, int e, int f);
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

struct S39C {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M39C *m) __asm__("FUN_086fe934");
    void f0910a584(unsigned p) __asm__("FUN_0910a584");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S39C *, unsigned);
char *at0806c590(char *, int) __asm__("FUN_0806c590");
char *at08085ec0(char *, int) __asm__("FUN_08085ec0");
char *at080a0610(char *, int) __asm__("FUN_080a0610");
char *at0860eaf8(char *, int) __asm__("FUN_0860eaf8");
void h08703dccshort(M39C *, short) __asm__("FUN_08703dcc");
void h08703dccunsignedchar(M39C *, unsigned char) __asm__("FUN_08703dcc");
void h09052abclonglong(M39C *, long long) __asm__("FUN_09052abc");
void h09052b14int(M39C *, int) __asm__("FUN_09052b14");
void h090c11b8char(M39C *, char) __asm__("FUN_090c11b8");
void h09109318char(M39C *, char *) __asm__("FUN_09109318");
void h0910a450int(M39C *, int *) __asm__("FUN_0910a450");
extern const CHBTraceInfo trace0910a584 __asm__("d_09d7fd00");
extern const char file0910a584[] __asm__("s_099c68f8");
extern const char msg0910a584_0[] __asm__("s_099c8390");
extern const char msg0910a584_1[] __asm__("s_099c83c4");
extern const char msg0910a584_2[] __asm__("s_099c8400");
extern const char msg0910a584_3[] __asm__("s_099c8434");
extern const char msg0910a584_4[] __asm__("s_099c8468");
extern const char msg0910a584_5[] __asm__("s_099c84a8");
extern const char msg0910a584_6[] __asm__("s_099c84e4");
extern const char msg0910a584_7[] __asm__("s_099c8524");
extern const char msg0910a584_8[] __asm__("s_099c8560");
extern const char msg0910a584_9[] __asm__("s_099c859c");
extern const char msg0910a584_10[] __asm__("s_099c85d4");
extern const char msg0910a584_11[] __asm__("s_099c860c");
extern const char msg0910a584_12[] __asm__("s_099c8644");
extern const char msg0910a584_13[] __asm__("s_099c867c");
extern const char msg0910a584_14[] __asm__("s_099c86b4");
extern const char msg0910a584_15[] __asm__("s_099c86f0");
extern const char msg0910a584_16[] __asm__("s_099c8728");
extern const char msg0910a584_17[] __asm__("s_099c8764");
extern const char msg0910a584_18[] __asm__("s_099c87a0");
extern const char msg0910a584_19[] __asm__("s_099c87dc");
extern const char msg0910a584_20[] __asm__("s_099c8814");
extern const char msg0910a584_21[] __asm__("s_099c8850");
extern const char msg0910a584_22[] __asm__("s_099c8888");
extern const char msg0910a584_23[] __asm__("s_099c88c0");
extern const char msg0910a584_24[] __asm__("s_099c88fc");
extern const char msg0910a584_25[] __asm__("s_099c8934");
extern const char msg0910a584_26[] __asm__("s_099c8968");
extern const char msg0910a584_27[] __asm__("s_099c899c");
extern const char msg0910a584_28[] __asm__("s_099c89d4");
extern const char msg0910a584_29[] __asm__("s_099c8a0c");
extern const char msg0910a584_30[] __asm__("s_099c8a44");
extern const char msg0910a584_31[] __asm__("s_099c8a7c");
extern const char msg0910a584_32[] __asm__("s_099c8ab8");

void S39C::f0910a584(unsigned p)
{
    CHBTrace trace(&trace0910a584);
    if (!sub().m_y)
        hbAssertFailed(1611, file0910a584);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r12") = op0();
    int cnt = counter();
    M39C *m = new M39C(49, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1620, file0910a584);
    if (p == 0x80000000) {
        trace.info(msg0910a584_0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        char *list = sub().m_y + 420;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->put(*(int *)at080a0610(list, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
    } else if (p == 0x80000009) {
        trace.info(msg0910a584_1, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        m->putp((int *)(sub().m_y + 436));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg0910a584_2, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 440;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 444));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        char *list = sub().m_y + 448;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->putp((int *)at0806c590(list, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
    } else if (p == 0x80000002) {
        trace.info(msg0910a584_3, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 464;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 444));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000006) {
        trace.info(msg0910a584_4, name(), 2004);
        m->m_32 = 4;
        m->m_36 = 2004;
        int k2 = 468;
        h09052b14int(m, *(int *)(sub().m_y + k2));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg0910a584_5, name(), 2005);
        m->m_32 = 4;
        m->m_36 = 2005;
        h08703dccunsignedchar(m, *(unsigned char *)(sub().m_y + 472));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000004) {
        trace.info(msg0910a584_6, name(), 2006);
        m->m_32 = 4;
        m->m_36 = 2006;
        char *list = sub().m_y + 476;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (register int i __asm__("r11") = 0; i < n; i++) {
            m->putp((int *)at0806c590(list, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
        char *list2 = sub().m_y + 492;
        int n2 = *(int *)list2;
        m->put(n2);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (register int i __asm__("r10") = 0; i < n2; i++) {
            m->putp((int *)at0806c590(list2, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
    } else if (p == 0x80000007) {
        trace.info(msg0910a584_7, name(), 2007);
        m->m_32 = 4;
        m->m_36 = 2007;
        {
            int k = 508;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000005) {
        trace.info(msg0910a584_8, name(), 2008);
        m->m_32 = 4;
        m->m_36 = 2008;
        int k2 = 512;
        h09052b14int(m, *(int *)(sub().m_y + k2));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x8000000a) {
        trace.info(msg0910a584_9, name(), 2009);
        m->m_32 = 4;
        m->m_36 = 2009;
        m->putp((int *)(sub().m_y + 516));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        {
            const int &r = *(int *)(sub().m_y + 520);
            m->put(r);
        }
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x8000000b) {
        trace.info(msg0910a584_10, name(), 2010);
        m->m_32 = 4;
        m->m_36 = 2010;
        int k2 = 524;
        h09052b14int(m, *(int *)(sub().m_y + k2));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 528));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x8000000c) {
        trace.info(msg0910a584_11, name(), 2011);
        m->m_32 = 4;
        m->m_36 = 2011;
        char *list = sub().m_y + 532;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            const short &r1001 = *(unsigned char *)at08085ec0(list, i);
            h08703dccshort(m, r1001);
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
        int k6 = 548;
        h09052b14int(m, *(int *)(sub().m_y + k6));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x8000000e) {
        trace.info(msg0910a584_12, name(), 2012);
        m->m_32 = 4;
        m->m_36 = 2012;
        {
            int k = 552;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 556));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x8000000d) {
        trace.info(msg0910a584_13, name(), 2013);
        m->m_32 = 4;
        m->m_36 = 2013;
        m->putp((int *)(sub().m_y + 516));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        {
            const int &r = *(int *)(sub().m_y + 520);
            m->put(r);
        }
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000008) {
        trace.info(msg0910a584_14, name(), 2014);
        m->m_32 = 4;
        m->m_36 = 2014;
        {
            int k = 560;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39C) != -1)
            goto fail;
        int k5 = 564;
        h09052b14int(m, *(int *)(sub().m_y + k5));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 568));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 572));
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x8000000f) {
        trace.info(msg0910a584_15, name(), 2015);
        m->m_32 = 4;
        m->m_36 = 2015;
    } else if (p == 0x80000010) {
        trace.info(msg0910a584_16, name(), 2016);
        m->m_32 = 4;
        m->m_36 = 2016;
    } else if (p == 0x80000011) {
        trace.info(msg0910a584_17, name(), 2017);
        m->m_32 = 4;
        m->m_36 = 2017;
        char *list = sub().m_y + 420;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->put(*(int *)at080a0610(list, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
    } else if (p == 0x80000012) {
        trace.info(msg0910a584_18, name(), 2018);
        m->m_32 = 4;
        m->m_36 = 2018;
        {
            int k = 576;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock39C) != -1)
            goto fail;
        const long long &q5 = *(long long *)(sub().m_y + 580);
        h09052abclonglong(m, q5);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        const long long &q8 = *(long long *)(sub().m_y + 588);
        h09052abclonglong(m, q8);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        const long long &q11 = *(long long *)(sub().m_y + 596);
        h09052abclonglong(m, q11);
        if (lockStatus(&lock39C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 256;
        int t = *(int *)(y0 + k);
        char *list = y0 + 100;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h09109318char(m, at0860eaf8(list, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_19, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y0 = sub().m_y;
        int k = 260;
        int t = *(int *)(y0 + k);
        char *list = y0 + 120;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->put(*(int *)at080a0610(list, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_20, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int k = 264;
        int t = *(int *)(y0 + k);
        char *list = y0 + 136;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock39C) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->put(*(int *)at080a0610(list, i));
            if (lockStatus(&lock39C) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_21, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 276;
        int t = *(int *)(y0 + k);
        int k0 = 152;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_22, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 268;
        int t = *(int *)(y0 + k);
        int k0 = 156;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_23, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 272;
        int t = *(int *)(y0 + k);
        int k0 = 160;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_24, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int k = 280;
        int t = *(int *)(y0 + k);
        int k0 = 164;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_25, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int k = 284;
        int t = *(int *)(y0 + k);
        int k0 = 168;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_26, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int k = 288;
        int t = *(int *)(y0 + k);
        int k0 = 172;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_27, name(), 9, conv(t));
        goto ok;
    } else if (p == 0xc000000b) {
        m->m_32 = 2;
        m->m_36 = 10;
        char *y0 = sub().m_y;
        int k = 300;
        int t = *(int *)(y0 + k);
        h0910a450int(m, (int *)(y0 + 176));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_28, name(), 10, conv(t));
        goto ok;
    } else if (p == 0xc0000009) {
        m->m_32 = 2;
        m->m_36 = 11;
        char *y0 = sub().m_y;
        int k = 292;
        int t = *(int *)(y0 + k);
        m->putp((int *)(y0 + 212));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_29, name(), 11, conv(t));
        goto ok;
    } else if (p == 0xc000000a) {
        m->m_32 = 2;
        m->m_36 = 12;
        char *y0 = sub().m_y;
        int k = 296;
        int t = *(int *)(y0 + k);
        h0910a450int(m, (int *)(y0 + 216));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_30, name(), 12, conv(t));
        goto ok;
    } else if (p == 0xc000000c) {
        m->m_32 = 2;
        m->m_36 = 13;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 304);
        h090c11b8char(m, *(char *)(y0 + 252));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock39C) != -1)
            goto fail;
        trace.info(msg0910a584_31, name(), 13, conv(t));
        goto ok;
    } else {
        trace.error(msg0910a584_32, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(2230, file0910a584);
    if (!send(m))
        hbAssertFailed(2232, file0910a584);
    return;
fail:
    if (lockStatus(&lock39C) == -1)
        hbAssertFailed(2239, file0910a584);
done:
    if (m)
        m->v1();
}
