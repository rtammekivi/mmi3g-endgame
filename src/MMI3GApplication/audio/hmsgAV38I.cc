/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38IC1Eisiiii=0x08700b78 _ZN4M38InwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38I __asm__("d_09cf5e04");

struct M38I {
    M38I(int a, short b, int c, int d, int e, int f);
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

struct S38I {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38I *m) __asm__("FUN_086fe934");
    void f09106a64(unsigned p) __asm__("FUN_09106a64");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38I *, unsigned);
char *at0806c590(char *, int) __asm__("FUN_0806c590");
char *at0862f2f8(char *, int) __asm__("FUN_0862f2f8");
void h08703dccunsignedchar(M38I *, unsigned char) __asm__("FUN_08703dcc");
void h090c11b8char(M38I *, char) __asm__("FUN_090c11b8");
void h091062d8int(M38I *, int *) __asm__("FUN_091062d8");
void h091063b4char(M38I *, char *) __asm__("FUN_091063b4");
extern const CHBTraceInfo trace09106a64 __asm__("d_09d7fc60");
extern const char file09106a64[] __asm__("s_099c5adc");
extern const char msg09106a64_0[] __asm__("s_099c6248");
extern const char msg09106a64_1[] __asm__("s_099c628c");
extern const char msg09106a64_2[] __asm__("s_099c62d0");
extern const char msg09106a64_3[] __asm__("s_099c6308");
extern const char msg09106a64_4[] __asm__("s_099c6348");
extern const char msg09106a64_5[] __asm__("s_099c6384");
extern const char msg09106a64_6[] __asm__("s_099c63c8");
extern const char msg09106a64_7[] __asm__("s_099c6400");
extern const char msg09106a64_8[] __asm__("s_099c6438");
extern const char msg09106a64_9[] __asm__("s_099c6470");
extern const char msg09106a64_10[] __asm__("s_099c64a8");

void S38I::f09106a64(unsigned p)
{
    CHBTrace trace(&trace09106a64);
    if (!sub().m_y)
        hbAssertFailed(733, file09106a64);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38I *m = new M38I(48, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(742, file09106a64);
    if (p == 0x80000000) {
        trace.info(msg09106a64_0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 244;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->put(rd(sub().m_y, 248));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        h08703dccunsignedchar(m, *(unsigned char *)(sub().m_y + 252));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 256));
        if (lockStatus(&lock38I) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg09106a64_1, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        {
            int k = 260;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38I) != -1)
            goto fail;
        h090c11b8char(m, *(char *)(sub().m_y + 264));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 268));
        if (lockStatus(&lock38I) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000002) {
        trace.info(msg09106a64_2, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 272;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 276));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        h090c11b8char(m, *(char *)(sub().m_y + 280));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->put(rd(sub().m_y, 284));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->put(rd(sub().m_y, 288));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 292));
        if (lockStatus(&lock38I) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg09106a64_3, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 272;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->putp((int *)(sub().m_y + 276));
        if (lockStatus(&lock38I) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 44);
        h091062d8int(m, (int *)(y2 - 24));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        trace.info(msg09106a64_4, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 48);
        char *list = y2 - 16;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38I) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h091063b4char(m, at0862f2f8(list, i));
            if (lockStatus(&lock38I) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        trace.info(msg09106a64_5, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 176);
        {
            int k = 128;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        trace.info(msg09106a64_6, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 180);
        char *list = y0 + 132;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38I) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->putp((int *)at0806c590(list, i));
            if (lockStatus(&lock38I) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        trace.info(msg09106a64_7, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 184);
        {
            int k = 148;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38I) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        trace.info(msg09106a64_8, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 188;
        int t = *(int *)(y0 + k);
        char *list = y0 + 152;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38I) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            m->putp((int *)at0806c590(list, i));
            if (lockStatus(&lock38I) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38I) != -1)
            goto fail;
        trace.info(msg09106a64_9, name(), 6, conv(t));
        goto ok;
    } else {
        trace.error(msg09106a64_10, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(990, file09106a64);
    if (!send(m))
        hbAssertFailed(992, file09106a64);
    return;
fail:
    if (lockStatus(&lock38I) == -1)
        hbAssertFailed(999, file09106a64);
done:
    if (m)
        m->v1();
}
