/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38DC1Eisiiii=0x08700b78 _ZN4M38DnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38D __asm__("d_09cf5e04");

struct M38D {
    M38D(int a, short b, int c, int d, int e, int f);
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

struct S38D {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38D *m) __asm__("FUN_086fe934");
    void f091001e0(unsigned p) __asm__("FUN_091001e0");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38D *, unsigned);

extern const CHBTraceInfo trace091001e0 __asm__("d_09d7fa80");
extern const char file091001e0[] __asm__("s_099c2944");
extern const char msg091001e0a[] __asm__("s_099c3090");
extern const char msg091001e0b[] __asm__("s_099c30c8");
extern const char msg091001e0c[] __asm__("s_099c3104");
extern const char msg091001e0d[] __asm__("s_099c3140");
extern const char msg091001e0e[] __asm__("s_099c317c");
extern const char msg091001e0f[] __asm__("s_099c31c0");
extern const char msg091001e0g[] __asm__("s_099c31fc");
extern const char msg091001e0h[] __asm__("s_099c3238");
extern const char msg091001e0i[] __asm__("s_099c3274");
extern const char msg091001e0j[] __asm__("s_099c32b0");
extern const char msg091001e0k[] __asm__("s_099c32ec");
extern const char msg091001e0l[] __asm__("s_099c3328");
extern const char msg091001e0m[] __asm__("s_099c3364");
extern const char msg091001e0n[] __asm__("s_099c33a4");
extern const char msg091001e0o[] __asm__("s_099c33e8");

void S38D::f091001e0(unsigned p)
{
    CHBTrace trace(&trace091001e0);
    if (!sub().m_y)
        hbAssertFailed(567, file091001e0);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38D *m = new M38D(100, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(576, file091001e0);
    if (p == 0x80000000) {
        trace.info(msg091001e0a, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 212;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(rd(sub().m_y, 216));
        if (lockStatus(&lock38D) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc000000b) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 196;
        int t = *(int *)(y0 + k);
        {
            const int &r = *(int *)(y0 + 100);
            m->put(r);
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0b, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 28);
        {
            const int &r = *(int *)(y2 - 20);
            m->put(r);
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0c, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 32);
        {
            const int &r = *(int *)(y2 - 16);
            m->put(r);
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0d, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 36);
        {
            const int &r = *(int *)(y2 - 12);
            m->put(r);
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0e, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 40);
        {
            const int &r = *(int *)(y2 - 8);
            m->put(r);
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0f, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 44);
        {
            const int &r = *(int *)(y2 - 4);
            m->put(r);
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0g, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y2 = sub().m_y + 124;
        int t = *(int *)(y2 + 48);
        {
            const int &r = *(int *)(y2 + 0);
            m->put(r);
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0h, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 176);
        {
            int k = 128;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0i, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 180);
        {
            int k = 132;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0j, name(), 9, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 10;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 184);
        {
            int k = 136;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0k, name(), 10, conv(t));
        goto ok;
    } else if (p == 0xc0000009) {
        m->m_32 = 2;
        m->m_36 = 11;
        char *y0 = sub().m_y;
        int k = 188;
        int t = *(int *)(y0 + k);
        {
            int k = 140;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0l, name(), 11, conv(t));
        goto ok;
    } else if (p == 0xc000000a) {
        m->m_32 = 2;
        m->m_36 = 12;
        char *y0 = sub().m_y;
        int k = 192;
        int t = *(int *)(y0 + k);
        {
            int k = 144;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0m, name(), 12, conv(t));
        goto ok;
    } else if (p == 0xc000000c) {
        m->m_32 = 2;
        m->m_36 = 13;
        char *y0 = sub().m_y;
        int k = 200;
        int t = *(int *)(y0 + k);
        {
            int k = 148;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38D) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38D) != -1)
            goto fail;
        trace.info(msg091001e0n, name(), 13, conv(t));
        goto ok;
    } else {
        trace.error(msg091001e0o, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(820, file091001e0);
    if (!send(m))
        hbAssertFailed(822, file091001e0);
    return;
fail:
    if (lockStatus(&lock38D) == -1)
        hbAssertFailed(829, file091001e0);
done:
    if (m)
        m->v1();
}
