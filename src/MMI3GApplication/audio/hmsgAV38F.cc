/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38FC1Eisiiii=0x08700b78 _ZN4M38FnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38F __asm__("d_09cf5e04");

struct M38F {
    M38F(int a, short b, int c, int d, int e, int f);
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

struct S38F {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38F *m) __asm__("FUN_086fe934");
    void f0909cd50(unsigned p) __asm__("FUN_0909cd50");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38F *, unsigned);
char *at0883a074(char *, int) __asm__("FUN_0883a074");
void h09052b14int(M38F *, int) __asm__("FUN_09052b14");
void h0909c558char(M38F *, char *) __asm__("FUN_0909c558");
extern const CHBTraceInfo trace0909cd50 __asm__("d_09d7e900");
extern const char file0909cd50[] __asm__("s_09996ca4");
extern const char msg0909cd50_0[] __asm__("s_0999744c");
extern const char msg0909cd50_1[] __asm__("s_09997484");
extern const char msg0909cd50_2[] __asm__("s_099974c4");
extern const char msg0909cd50_3[] __asm__("s_09997504");
extern const char msg0909cd50_4[] __asm__("s_09997544");
extern const char msg0909cd50_5[] __asm__("s_09997584");
extern const char msg0909cd50_6[] __asm__("s_099975c0");
extern const char msg0909cd50_7[] __asm__("s_099975fc");
extern const char msg0909cd50_8[] __asm__("s_0999763c");
extern const char msg0909cd50_9[] __asm__("s_09997670");

void S38F::f0909cd50(unsigned p)
{
    CHBTrace trace(&trace0909cd50);
    if (!sub().m_y)
        hbAssertFailed(756, file0909cd50);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38F *m = new M38F(36, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(765, file0909cd50);
    if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 328;
        int t = *(int *)(y0 + k);
        {
            const int &r = *(int *)(y0 + 100);
            m->put(r);
        }
        if (lockStatus(&lock38F) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_0, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y0 = sub().m_y;
        int k = 332;
        int t = *(int *)(y0 + k);
        char *list = y0 + 104;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38F) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h0909c558char(m, at0883a074(list, i));
            if (lockStatus(&lock38F) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_1, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int k = 336;
        int t = *(int *)(y0 + k);
        char *list = y0 + 140;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38F) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h0909c558char(m, at0883a074(list, i));
            if (lockStatus(&lock38F) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_2, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 340;
        int t = *(int *)(y0 + k);
        char *list = y0 + 176;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38F) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h0909c558char(m, at0883a074(list, i));
            if (lockStatus(&lock38F) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_3, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 344;
        int t = *(int *)(y0 + k);
        char *list = y0 + 212;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38F) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h0909c558char(m, at0883a074(list, i));
            if (lockStatus(&lock38F) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_4, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 352;
        int t = *(int *)(y0 + k);
        char *list = y0 + 248;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38F) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h0909c558char(m, at0883a074(list, i));
            if (lockStatus(&lock38F) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_5, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int k = 348;
        int t = *(int *)(y0 + k);
        char *list = y0 + 284;
        int n = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38F) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            h0909c558char(m, at0883a074(list, i));
            if (lockStatus(&lock38F) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_6, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int k = 356;
        int t = *(int *)(y0 + k);
        {
            int k = 320;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38F) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_7, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int k = 360;
        int t = *(int *)(y0 + k);
        int k0 = 324;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38F) != -1)
            goto fail;
        trace.info(msg0909cd50_8, name(), 9, conv(t));
        goto ok;
    } else {
        trace.error(msg0909cd50_9, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(986, file0909cd50);
    if (!send(m))
        hbAssertFailed(988, file0909cd50);
    return;
fail:
    if (lockStatus(&lock38F) == -1)
        hbAssertFailed(995, file0909cd50);
done:
    if (m)
        m->v1();
}
