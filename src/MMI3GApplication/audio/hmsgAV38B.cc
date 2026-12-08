/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38BC1Eisiiii=0x08700b78 _ZN4M38BnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38B __asm__("d_09cf5e04");

struct M38B {
    M38B(int a, short b, int c, int d, int e, int f);
    void *operator new(unsigned size) throw();
    virtual void v0();
    virtual void v1();
    void put(int v) __asm__("FUN_08700a80");
    char m_pad[28];
    int m_32;
    short m_36;
    char m_tail[42];
};

void putb(M38B *, char v) __asm__("FUN_090c11b8");
void putp1(M38B *, int *p) __asm__("FUN_090c1eb0");
void putp2(M38B *, int *p) __asm__("FUN_090c2004");

struct S38B {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38B *m) __asm__("FUN_086fe934");
    void f(unsigned p) __asm__("FUN_090c289c");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

typedef int (*Vf)(S38B *, unsigned);

extern const CHBTraceInfo trace090c289c __asm__("d_09d7ef40");
extern const char file090c289c[] __asm__("s_099a8bb0");
extern const char msg090c289ca[] __asm__("s_099a96f8");
extern const char msg090c289cb[] __asm__("s_099a972c");
extern const char msg090c289cc[] __asm__("s_099a9760");
extern const char msg090c289cd[] __asm__("s_099a9798");
extern const char msg090c289ce[] __asm__("s_099a97d4");
extern const char msg090c289cf[] __asm__("s_099a980c");
extern const char msg090c289cg[] __asm__("s_099a9844");
extern const char msg090c289ch[] __asm__("s_099a9878");
extern const char msg090c289ci[] __asm__("s_099a98b4");

void S38B::f(unsigned p)
{
    CHBTrace trace(&trace090c289c);
    if (!sub().m_y)
        hbAssertFailed(1059, file090c289c);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38B *m = new M38B(20, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1068, file090c289c);
    if (p == 0x80000000) {
        trace.info(msg090c289ca, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        int k = 196;
        m->put(*(int *)(sub().m_y + k));
        if (lockStatus(&lock38B) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 40);
        {
            const int &r = *(int *)(y - 24);
            m->put(r);
        }
        if (lockStatus(&lock38B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        trace.info(msg090c289cb, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = two;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 44);
        putp1(m, (int *)(y - 20));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        trace.info(msg090c289cc, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 124 + 48);
        putb(m, *(char *)(y0 + 136));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        trace.info(msg090c289cd, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 188;
        int t = *(int *)(y0 + k);
        putb(m, *(char *)(y0 + 137));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        trace.info(msg090c289ce, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 124 + 52);
        putp2(m, (int *)(y0 + 140));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        trace.info(msg090c289cf, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 124 + 56);
        putp2(m, (int *)(y0 + 148));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        trace.info(msg090c289cg, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int t = *(int *)(y0 + 124 + 60);
        putp2(m, (int *)(y0 + 156));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38B) != -1)
            goto fail;
        trace.info(msg090c289ch, name(), 7, conv(t));
        goto ok;
    } else {
        trace.error(msg090c289ci, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(1211, file090c289c);
    if (!send(m))
        hbAssertFailed(1213, file090c289c);
    return;
fail:
    if (lockStatus(&lock38B) == -1)
        hbAssertFailed(1220, file090c289c);
done:
    if (m)
        m->v1();
}
