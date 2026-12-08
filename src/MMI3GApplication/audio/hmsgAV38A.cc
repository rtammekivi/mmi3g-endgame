/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38AC1Eisiiii=0x08700b78 _ZN4M38AnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38A __asm__("d_09cf5e04");

struct M38A {
    M38A(int a, short b, int c, int d, int e, int f);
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

struct S38A {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38A *m) __asm__("FUN_086fe934");
    void f(unsigned p) __asm__("FUN_0909ab14");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38A *, unsigned);
char *atE(char *list, int i) __asm__("FUN_0909aadc");
void putl(M38A *, char *e) __asm__("FUN_09099f4c");

extern const CHBTraceInfo trace0909ab14 __asm__("d_09d7e860");
extern const char file0909ab14[] __asm__("s_09995930");
extern const char msg0909ab14a[] __asm__("s_09996664");
extern const char msg0909ab14b[] __asm__("s_099966a0");
extern const char msg0909ab14c[] __asm__("s_099966d8");
extern const char msg0909ab14d[] __asm__("s_09996714");
extern const char msg0909ab14e[] __asm__("s_0999674c");
extern const char msg0909ab14f[] __asm__("s_09996784");
extern const char msg0909ab14g[] __asm__("s_099967b8");
extern const char msg0909ab14h[] __asm__("s_099967ec");
extern const char msg0909ab14i[] __asm__("s_09996820");
extern const char msg0909ab14j[] __asm__("s_09996854");
extern const char msg0909ab14k[] __asm__("s_09996890");

void S38A::f(unsigned p)
{
    CHBTrace trace(&trace0909ab14);
    if (!sub().m_y)
        hbAssertFailed(1019, file0909ab14);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38A *m = new M38A(13, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1028, file0909ab14);
    if (p == 0x80000000) {
        trace.info(msg0909ab14a, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 204;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38A) != -1)
            goto fail;
        m->put(rd(sub().m_y, 208));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        int *q = (int *)(sub().m_y + 212);
        m->putp(q);
        if (lockStatus(&lock38A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg0909ab14b, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        {
            int k = 216;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000002) {
        trace.info(msg0909ab14c, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 220;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38A) != -1)
            goto fail;
        m->put(rd(sub().m_y, 224));
        if (lockStatus(&lock38A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg0909ab14d, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 228;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38A) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 28);
        {
            const int &r = *(int *)(y - 24);
            m->put(r);
        }
        if (lockStatus(&lock38A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        trace.info(msg0909ab14e, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = two;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 32);
        m->putp((int *)(y - 20));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        trace.info(msg0909ab14f, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 3;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 36);
        m->putp((int *)(y - 16));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        trace.info(msg0909ab14g, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 4;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 40);
        {
            const int &r = *(int *)(y - 12);
            m->put(r);
        }
        if (lockStatus(&lock38A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        trace.info(msg0909ab14h, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 6;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 44);
        {
            const int &r = *(int *)(y - 8);
            m->put(r);
        }
        if (lockStatus(&lock38A) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        trace.info(msg0909ab14i, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        int two = 2;
        m->m_32 = two;
        m->m_36 = 5;
        char *y = sub().m_y + 124;
        int t = *(int *)(y + 48);
        char *list = y - 4;
        register int n __asm__("r10") = *(int *)list;
        m->put(n);
        if (lockStatus(&lock38A) != -1)
            goto fail;
        for (int i = 0; i < n; i++) {
            putl(m, atE(list, i));
            if (lockStatus(&lock38A) != -1)
                goto fail;
        }
        m->put(conv(t));
        if (lockStatus(&lock38A) != -1)
            goto fail;
        trace.info(msg0909ab14j, name(), 5, conv(t));
        goto ok;
    } else {
        trace.error(msg0909ab14k, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(1216, file0909ab14);
    if (!send(m))
        hbAssertFailed(1218, file0909ab14);
    return;
fail:
    if (lockStatus(&lock38A) == -1)
        hbAssertFailed(1225, file0909ab14);
done:
    if (m)
        m->v1();
}
