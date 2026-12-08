/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38JC1Eisiiii=0x08700b78 _ZN4M38JnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38J __asm__("d_09cf5e04");

struct M38J {
    M38J(int a, short b, int c, int d, int e, int f);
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

struct S38J {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38J *m) __asm__("FUN_086fe934");
    void f090f66f4(unsigned p) __asm__("FUN_090f66f4");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38J *, unsigned);
char *at0883446c(char *, int) __asm__("FUN_0883446c");
char *at08960e30(char *, int) __asm__("FUN_08960e30");
void h09052b14int(M38J *, int) __asm__("FUN_09052b14");
void h090f5860char(M38J *, char *) __asm__("FUN_090f5860");
void h090f59a8char(M38J *, char *) __asm__("FUN_090f59a8");
void h090f5b00int(M38J *, int *) __asm__("FUN_090f5b00");
void h090f5c6cint(M38J *, int *) __asm__("FUN_090f5c6c");
void h090f5cecint(M38J *, int *) __asm__("FUN_090f5cec");
extern const CHBTraceInfo trace090f66f4 __asm__("d_09d7f8a0");
extern const char file090f66f4[] __asm__("s_099be644");
extern const char msg090f66f4_0[] __asm__("s_099bf248");
extern const char msg090f66f4_1[] __asm__("s_099bf280");
extern const char msg090f66f4_2[] __asm__("s_099bf2bc");
extern const char msg090f66f4_3[] __asm__("s_099bf2f0");
extern const char msg090f66f4_4[] __asm__("s_099bf328");
extern const char msg090f66f4_5[] __asm__("s_099bf35c");
extern const char msg090f66f4_6[] __asm__("s_099bf394");
extern const char msg090f66f4_7[] __asm__("s_099bf3d0");
extern const char msg090f66f4_8[] __asm__("s_099bf40c");
extern const char msg090f66f4_9[] __asm__("s_099bf448");
extern const char msg090f66f4_10[] __asm__("s_099bf484");
extern const char msg090f66f4_11[] __asm__("s_099bf4c8");
extern const char msg090f66f4_12[] __asm__("s_099bf500");
extern const char msg090f66f4_13[] __asm__("s_099bf538");
extern const char msg090f66f4_14[] __asm__("s_099bf56c");
extern const char msg090f66f4_15[] __asm__("s_099bf59c");
extern const char msg090f66f4_16[] __asm__("s_099bf5dc");
extern const char msg090f66f4_17[] __asm__("s_099bf614");
extern const char msg090f66f4_18[] __asm__("s_099bf64c");

void S38J::f090f66f4(unsigned p)
{
    CHBTrace trace(&trace090f66f4);
    if (!sub().m_y)
        hbAssertFailed(1486, file090f66f4);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38J *m = new M38J(25, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1495, file090f66f4);
    if (p == 0x80000000) {
        trace.info(msg090f66f4_0, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) != -1)
            goto fail;
        h090f5b00int(m, (int *)(sub().m_y + 240));
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg090f66f4_1, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000002) {
        trace.info(msg090f66f4_2, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg090f66f4_3, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000004) {
        trace.info(msg090f66f4_4, name(), 2004);
        m->m_32 = 4;
        m->m_36 = 2004;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000005) {
        trace.info(msg090f66f4_5, name(), 2005);
        m->m_32 = 4;
        m->m_36 = 2005;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000006) {
        trace.info(msg090f66f4_6, name(), 2006);
        m->m_32 = 4;
        m->m_36 = 2006;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000007) {
        trace.info(msg090f66f4_7, name(), 2007);
        m->m_32 = 4;
        m->m_36 = 2007;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000008) {
        trace.info(msg090f66f4_8, name(), 2008);
        m->m_32 = 4;
        m->m_36 = 2008;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000009) {
        trace.info(msg090f66f4_9, name(), 2009);
        m->m_32 = 4;
        m->m_36 = 2009;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x8000000a) {
        trace.info(msg090f66f4_10, name(), 2010);
        m->m_32 = 4;
        m->m_36 = 2010;
        {
            int k = 236;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38J) != -1)
            goto fail;
        h090f5cecint(m, (int *)(sub().m_y + 276));
        if (lockStatus(&lock38J) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 196;
        int t = *(int *)(y0 + k);
        {
            const int &r = *(int *)(y0 + 100);
            m->put(r);
        }
        if (lockStatus(&lock38J) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        trace.info(msg090f66f4_11, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y0 = sub().m_y;
        int k = 200;
        int t = *(int *)(y0 + k);
        h090f5c6cint(m, (int *)(y0 + 104));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        trace.info(msg090f66f4_12, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int k = 204;
        int t = *(int *)(y0 + k);
        char *list = y0 + 116;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38J) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h090f5860char(m, at0883446c(list, i));
            if (lockStatus(&lock38J) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        trace.info(msg090f66f4_13, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 208;
        int t = *(int *)(y0 + k);
        char *list = y0 + 136;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38J) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h090f59a8char(m, at08960e30(list, i));
            if (lockStatus(&lock38J) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        trace.info(msg090f66f4_14, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 212;
        int t = *(int *)(y0 + k);
        int k0 = 184;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        trace.info(msg090f66f4_15, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 216);
        m->putp((int *)(y0 + 188));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        trace.info(msg090f66f4_16, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 220;
        int t = *(int *)(y0 + k);
        int k0 = 192;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38J) != -1)
            goto fail;
        trace.info(msg090f66f4_17, name(), 6, conv(t));
        goto ok;
    } else {
        trace.error(msg090f66f4_18, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(1788, file090f66f4);
    if (!send(m))
        hbAssertFailed(1790, file090f66f4);
    return;
fail:
    if (lockStatus(&lock38J) == -1)
        hbAssertFailed(1797, file090f66f4);
done:
    if (m)
        m->v1();
}
