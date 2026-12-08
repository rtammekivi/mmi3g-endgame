/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38CC1Eisiiii=0x08700b78 _ZN4M38CnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38C __asm__("d_09cf5e04");

struct M38C {
    M38C(int a, short b, int c, int d, int e, int f);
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

struct S38C {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38C *m) __asm__("FUN_086fe934");
    void f090c72d0(unsigned p) __asm__("FUN_090c72d0");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38C *, unsigned);

extern const CHBTraceInfo trace090c72d0 __asm__("d_09d7f080");
extern const char file090c72d0[] __asm__("s_099aab64");
extern const char msg090c72d0a[] __asm__("s_099ab9ec");
extern const char msg090c72d0b[] __asm__("s_099aba20");
extern const char msg090c72d0c[] __asm__("s_099aba58");
extern const char msg090c72d0d[] __asm__("s_099aba90");
extern const char msg090c72d0e[] __asm__("s_099abac8");
extern const char msg090c72d0f[] __asm__("s_099abb04");
extern const char msg090c72d0g[] __asm__("s_099abb3c");
extern const char msg090c72d0h[] __asm__("s_099abb74");
extern const char msg090c72d0i[] __asm__("s_099abba8");
extern const char msg090c72d0j[] __asm__("s_099abbdc");

void S38C::f090c72d0(unsigned p)
{
    CHBTrace trace(&trace090c72d0);
    if (!sub().m_y)
        hbAssertFailed(1132, file090c72d0);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38C *m = new M38C(24, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1141, file090c72d0);
    if (p == 0x80000002) {
        trace.info(msg090c72d0a, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 140;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 144));
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 148));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg090c72d0b, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        {
            int k = 152;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 156));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000000) {
        trace.info(msg090c72d0c, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 140;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 156));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg090c72d0d, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 140;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 156));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000004) {
        trace.info(msg090c72d0e, name(), 2004);
        m->m_32 = 4;
        m->m_36 = 2004;
        {
            int k = 156;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 160));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000005) {
        trace.info(msg090c72d0f, name(), 2005);
        m->m_32 = 4;
        m->m_36 = 2005;
        {
            int k = 140;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 164));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000006) {
        trace.info(msg090c72d0g, name(), 2006);
        m->m_32 = 4;
        m->m_36 = 2006;
        {
            int k = 140;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 168));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000007) {
        trace.info(msg090c72d0h, name(), 2007);
        m->m_32 = 4;
        m->m_36 = 2007;
        {
            int k = 140;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 172));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000008) {
        trace.info(msg090c72d0i, name(), 2008);
        m->m_32 = 4;
        m->m_36 = 2008;
        {
            int k = 140;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38C) != -1)
            goto fail;
        m->put(rd(sub().m_y, 176));
        if (lockStatus(&lock38C) == -1)
            goto ok;
        goto fail;
    } else {
        trace.error(msg090c72d0j, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(1316, file090c72d0);
    if (!send(m))
        hbAssertFailed(1318, file090c72d0);
    return;
fail:
    if (lockStatus(&lock38C) == -1)
        hbAssertFailed(1325, file090c72d0);
done:
    if (m)
        m->v1();
}
