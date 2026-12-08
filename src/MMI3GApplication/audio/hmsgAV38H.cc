/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38HC1Eisiiii=0x08700b78 _ZN4M38HnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38H __asm__("d_09cf5e04");

struct M38H {
    M38H(int a, short b, int c, int d, int e, int f);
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

struct S38H {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38H *m) __asm__("FUN_086fe934");
    void f090bf598(unsigned p) __asm__("FUN_090bf598");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38H *, unsigned);
char *at088b2198(char *, int) __asm__("FUN_088b2198");
char *at088b2368(char *, int) __asm__("FUN_088b2368");
char *at088b2524(char *, int) __asm__("FUN_088b2524");
char *at088b25c8(char *, int) __asm__("FUN_088b25c8");
char *at0892c880(char *, int) __asm__("FUN_0892c880");
void h08703dccunsignedchar(M38H *, unsigned char) __asm__("FUN_08703dcc");
void h09052b14int(M38H *, int) __asm__("FUN_09052b14");
void h090be504char(M38H *, char *) __asm__("FUN_090be504");
void h090be504int(M38H *, int *) __asm__("FUN_090be504");
void h090be5fcchar(M38H *, char *) __asm__("FUN_090be5fc");
void h090be5fcint(M38H *, int *) __asm__("FUN_090be5fc");
void h090be734char(M38H *, char *) __asm__("FUN_090be734");
void h090be8fcchar(M38H *, char *) __asm__("FUN_090be8fc");
void h090be8fcint(M38H *, int *) __asm__("FUN_090be8fc");
void h090be990int(M38H *, int *) __asm__("FUN_090be990");
void h090bea68int(M38H *, int *) __asm__("FUN_090bea68");
void h090bf444char(M38H *, char *) __asm__("FUN_090bf444");
void h090bf444int(M38H *, int *) __asm__("FUN_090bf444");
extern const CHBTraceInfo trace090bf598 __asm__("d_09d7eea0");
extern const char file090bf598[] __asm__("s_099a72dc");
extern const char msg090bf598_0[] __asm__("s_099a8194");
extern const char msg090bf598_1[] __asm__("s_099a81d4");
extern const char msg090bf598_2[] __asm__("s_099a8210");
extern const char msg090bf598_3[] __asm__("s_099a824c");
extern const char msg090bf598_4[] __asm__("s_099a8290");
extern const char msg090bf598_5[] __asm__("s_099a82cc");
extern const char msg090bf598_6[] __asm__("s_099a8308");
extern const char msg090bf598_7[] __asm__("s_099a8344");
extern const char msg090bf598_8[] __asm__("s_099a8380");
extern const char msg090bf598_9[] __asm__("s_099a83b8");
extern const char msg090bf598_10[] __asm__("s_099a83f0");
extern const char msg090bf598_11[] __asm__("s_099a8428");
extern const char msg090bf598_12[] __asm__("s_099a8464");
extern const char msg090bf598_13[] __asm__("s_099a849c");
extern const char msg090bf598_14[] __asm__("s_099a84d0");
extern const char msg090bf598_15[] __asm__("s_099a8504");
extern const char msg090bf598_16[] __asm__("s_099a8538");
extern const char msg090bf598_17[] __asm__("s_099a8574");
extern const char msg090bf598_18[] __asm__("s_099a85b4");
extern const char msg090bf598_19[] __asm__("s_099a85f8");
extern const char msg090bf598_20[] __asm__("s_099a8640");
extern const char msg090bf598_21[] __asm__("s_099a867c");
extern const char msg090bf598_22[] __asm__("s_099a86b4");
extern const char msg090bf598_23[] __asm__("s_099a86f0");
extern const char msg090bf598_24[] __asm__("s_099a8728");
extern const char msg090bf598_25[] __asm__("s_099a8760");
extern const char msg090bf598_26[] __asm__("s_099a8798");

void S38H::f090bf598(unsigned p)
{
    CHBTrace trace(&trace090bf598);
    if (!sub().m_y)
        hbAssertFailed(1873, file090bf598);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38H *m = new M38H(43, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1882, file090bf598);
    if (p == 0x80000000) {
        trace.info(msg090bf598_0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 588;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38H) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg090bf598_1, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        {
            int k = 592;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38H) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000002) {
        trace.info(msg090bf598_2, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 596;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38H) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg090bf598_3, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 600;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38H) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 484;
        int t = *(int *)(y0 + k);
        h090be504int(m, (int *)(y0 + 100));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_4, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y0 = sub().m_y;
        int k = 488;
        int t = *(int *)(y0 + k);
        h090bf444int(m, (int *)(y0 + 116));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_5, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int k = 492;
        int t = *(int *)(y0 + k);
        h090be5fcint(m, (int *)(y0 + 152));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_6, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 496;
        int t = *(int *)(y0 + k);
        h090be8fcint(m, (int *)(y0 + 180));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_7, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 500;
        int t = *(int *)(y0 + k);
        char *list = y0 + 188;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38H) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h090be504char(m, at088b25c8(list, i));
            if (lockStatus(&lock38H) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_8, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 504;
        int t = *(int *)(y0 + k);
        char *list = y0 + 216;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38H) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h090bf444char(m, at088b2524(list, i));
            if (lockStatus(&lock38H) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_9, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int k = 508;
        int t = *(int *)(y0 + k);
        char *list = y0 + 264;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38H) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h090be5fcchar(m, at088b2368(list, i));
            if (lockStatus(&lock38H) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_10, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int k = 512;
        int t = *(int *)(y0 + k);
        char *list = y0 + 304;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38H) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h090be734char(m, at088b2198(list, i));
            if (lockStatus(&lock38H) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_11, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int k = 516;
        int t = *(int *)(y0 + k);
        char *list = y0 + 364;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38H) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h090be8fcchar(m, at0892c880(list, i));
            if (lockStatus(&lock38H) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_12, name(), 9, conv(t));
        goto ok;
    } else if (p == 0xc0000009) {
        m->m_32 = 2;
        m->m_36 = 10;
        char *y0 = sub().m_y;
        int k = 520;
        int t = *(int *)(y0 + k);
        h090be990int(m, (int *)(y0 + 384));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_13, name(), 10, conv(t));
        goto ok;
    } else if (p == 0xc000000a) {
        m->m_32 = 2;
        m->m_36 = 11;
        char *y0 = sub().m_y;
        int k = 524;
        int t = *(int *)(y0 + k);
        {
            int k = 400;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_14, name(), 11, conv(t));
        goto ok;
    } else if (p == 0xc000000b) {
        m->m_32 = 2;
        m->m_36 = 12;
        char *y0 = sub().m_y;
        int k = 528;
        int t = *(int *)(y0 + k);
        h08703dccunsignedchar(m, *(unsigned char *)(y0 + 404));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_15, name(), 12, conv(t));
        goto ok;
    } else if (p == 0xc000000c) {
        m->m_32 = 2;
        m->m_36 = 13;
        char *y0 = sub().m_y;
        int k = 532;
        int t = *(int *)(y0 + k);
        int k0 = 408;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_16, name(), 13, conv(t));
        goto ok;
    } else if (p == 0xc000000d) {
        m->m_32 = 2;
        m->m_36 = 14;
        char *y0 = sub().m_y;
        int k = 536;
        int t = *(int *)(y0 + k);
        {
            int k = 412;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_17, name(), 14, conv(t));
        goto ok;
    } else if (p == 0xc000000e) {
        m->m_32 = 2;
        m->m_36 = 15;
        char *y0 = sub().m_y;
        int k = 540;
        int t = *(int *)(y0 + k);
        {
            int k = 416;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_18, name(), 15, conv(t));
        goto ok;
    } else if (p == 0xc0000013) {
        m->m_32 = 2;
        m->m_36 = 16;
        char *y0 = sub().m_y;
        int k = 560;
        int t = *(int *)(y0 + k);
        {
            int k = 420;
            m->put(*(unsigned short *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_19, name(), 16, conv(t));
        goto ok;
    } else if (p == 0xc0000014) {
        m->m_32 = 2;
        m->m_36 = 17;
        char *y0 = sub().m_y;
        int k = 564;
        int t = *(int *)(y0 + k);
        {
            int k = 424;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_20, name(), 17, conv(t));
        goto ok;
    } else if (p == 0xc000000f) {
        m->m_32 = 2;
        m->m_36 = 18;
        char *y0 = sub().m_y;
        int k = 544;
        int t = *(int *)(y0 + k);
        {
            int k = 428;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_21, name(), 18, conv(t));
        goto ok;
    } else if (p == 0xc0000015) {
        m->m_32 = 2;
        m->m_36 = 19;
        char *y0 = sub().m_y;
        int k = 568;
        int t = *(int *)(y0 + k);
        {
            int k = 432;
            m->put(*(unsigned short *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_22, name(), 19, conv(t));
        goto ok;
    } else if (p == 0xc0000010) {
        m->m_32 = 2;
        m->m_36 = 20;
        char *y0 = sub().m_y;
        int k = 548;
        int t = *(int *)(y0 + k);
        h090bea68int(m, (int *)(y0 + 436));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_23, name(), 20, conv(t));
        goto ok;
    } else if (p == 0xc0000011) {
        m->m_32 = 2;
        m->m_36 = 21;
        char *y0 = sub().m_y;
        int k = 552;
        int t = *(int *)(y0 + k);
        {
            int k = 476;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_24, name(), 21, conv(t));
        goto ok;
    } else if (p == 0xc0000012) {
        m->m_32 = 2;
        m->m_36 = 22;
        char *y0 = sub().m_y;
        int k = 556;
        int t = *(int *)(y0 + k);
        m->putp((int *)(y0 + 480));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38H) != -1)
            goto fail;
        trace.info(msg090bf598_25, name(), 22, conv(t));
        goto ok;
    } else {
        trace.error(msg090bf598_26, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(2351, file090bf598);
    if (!send(m))
        hbAssertFailed(2353, file090bf598);
    return;
fail:
    if (lockStatus(&lock38H) == -1)
        hbAssertFailed(2360, file090bf598);
done:
    if (m)
        m->v1();
}
