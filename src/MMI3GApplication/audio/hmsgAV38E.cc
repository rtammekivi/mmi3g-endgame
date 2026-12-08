/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4M38EC1Eisiiii=0x08700b78 _ZN4M38EnwEj=0x0807e738 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
int counter() __asm__("FUN_08700ad0");
extern char lock38E __asm__("d_09cf5e04");

struct M38E {
    M38E(int a, short b, int c, int d, int e, int f);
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

struct S38E {
    int op0() __asm__("FUN_086fcf76");
    int name() __asm__("FUN_086fcfd8");
    int conv(int v) __asm__("FUN_086fcffe");
    int send(M38E *m) __asm__("FUN_086fe934");
    void f090b5d18(unsigned p) __asm__("FUN_090b5d18");
    struct Sub { char m_pad[56]; char *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

static inline int rd(char *y, int k)
{
    register int r __asm__("r0") = k;
    __asm__("" : "+r"(r));
    return *(int *)(y + r);
}
typedef int (*Vf)(S38E *, unsigned);
void h09052b14int(M38E *, int) __asm__("FUN_09052b14");
void h090b52e4int(M38E *, int *) __asm__("FUN_090b52e4");
void h090b539cint(M38E *, int *) __asm__("FUN_090b539c");
void h090b5424int(M38E *, int *) __asm__("FUN_090b5424");
void h090b54acint(M38E *, int *) __asm__("FUN_090b54ac");
extern const CHBTraceInfo trace090b5d18 __asm__("d_09d7ecc0");
extern const char file090b5d18[] __asm__("s_099a2774");
extern const char msg090b5d18a[] __asm__("s_099a36f0");
extern const char msg090b5d18b[] __asm__("s_099a3728");
extern const char msg090b5d18c[] __asm__("s_099a3764");
extern const char msg090b5d18d[] __asm__("s_099a379c");
extern const char msg090b5d18e[] __asm__("s_099a37dc");
extern const char msg090b5d18f[] __asm__("s_099a3820");
extern const char msg090b5d18g[] __asm__("s_099a3860");
extern const char msg090b5d18h[] __asm__("s_099a389c");
extern const char msg090b5d18i[] __asm__("s_099a38d8");
extern const char msg090b5d18j[] __asm__("s_099a3910");
extern const char msg090b5d18k[] __asm__("s_099a3948");
extern const char msg090b5d18l[] __asm__("s_099a3980");
extern const char msg090b5d18m[] __asm__("s_099a39c0");
extern const char msg090b5d18n[] __asm__("s_099a39fc");
extern const char msg090b5d18o[] __asm__("s_099a3a30");
extern const char msg090b5d18p[] __asm__("s_099a3a70");
extern const char msg090b5d18q[] __asm__("s_099a3aa8");
extern const char msg090b5d18r[] __asm__("s_099a3adc");
extern const char msg090b5d18s[] __asm__("s_099a3b18");
extern const char msg090b5d18t[] __asm__("s_099a3b50");
extern const char msg090b5d18u[] __asm__("s_099a3b90");

void S38E::f090b5d18(unsigned p)
{
    CHBTrace trace(&trace090b5d18);
    if (!sub().m_y)
        hbAssertFailed(1241, file090b5d18);
    char *vt = *(char **)this;
    int v = (*(Vf *)(vt + 72))(this, p);
    register int n0 __asm__("r13") = op0();
    int cnt = counter();
    M38E *m = new M38E(32, n0, 0, 0, cnt, v);
    if (!m)
        hbAssertFailed(1250, file090b5d18);
    if (p == 0x80000000) {
        trace.info(msg090b5d18a, name(), 2000);
        m->m_32 = 4;
        m->m_36 = 2000;
        {
            int k = 292;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38E) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000001) {
        trace.info(msg090b5d18b, name(), 2001);
        m->m_32 = 4;
        m->m_36 = 2001;
        {
            int k = 292;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38E) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000002) {
        trace.info(msg090b5d18c, name(), 2002);
        m->m_32 = 4;
        m->m_36 = 2002;
        {
            int k = 296;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38E) == -1)
            goto ok;
        goto fail;
    } else if (p == 0x80000003) {
        trace.info(msg090b5d18d, name(), 2003);
        m->m_32 = 4;
        m->m_36 = 2003;
        {
            int k = 296;
            m->put(*(int *)(sub().m_y + k));
        }
        if (lockStatus(&lock38E) == -1)
            goto ok;
        goto fail;
    } else if (p == 0xc0000000) {
        m->m_32 = 2;
        m->m_36 = 1;
        char *y0 = sub().m_y;
        int k = 220;
        int t = *(int *)(y0 + k);
        h090b52e4int(m, (int *)(y0 + 100));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18e, name(), 1, conv(t));
        goto ok;
    } else if (p == 0xc0000001) {
        m->m_32 = 2;
        m->m_36 = 2;
        char *y0 = sub().m_y;
        int k = 224;
        int t = *(int *)(y0 + k);
        {
            int k = 128;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18f, name(), 2, conv(t));
        goto ok;
    } else if (p == 0xc0000002) {
        m->m_32 = 2;
        m->m_36 = 3;
        char *y0 = sub().m_y;
        int k = 228;
        int t = *(int *)(y0 + k);
        {
            int k = 132;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18g, name(), 3, conv(t));
        goto ok;
    } else if (p == 0xc0000003) {
        m->m_32 = 2;
        m->m_36 = 4;
        char *y0 = sub().m_y;
        int k = 232;
        int t = *(int *)(y0 + k);
        {
            int k = 136;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18h, name(), 4, conv(t));
        goto ok;
    } else if (p == 0xc0000004) {
        m->m_32 = 2;
        m->m_36 = 5;
        char *y0 = sub().m_y;
        int k = 236;
        int t = *(int *)(y0 + k);
        {
            int k = 140;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18i, name(), 5, conv(t));
        goto ok;
    } else if (p == 0xc0000005) {
        m->m_32 = 2;
        m->m_36 = 6;
        char *y0 = sub().m_y;
        int k = 240;
        int t = *(int *)(y0 + k);
        {
            int k = 144;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18j, name(), 6, conv(t));
        goto ok;
    } else if (p == 0xc0000006) {
        m->m_32 = 2;
        m->m_36 = 7;
        char *y0 = sub().m_y;
        int k = 244;
        int t = *(int *)(y0 + k);
        int k0 = 148;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18k, name(), 7, conv(t));
        goto ok;
    } else if (p == 0xc0000007) {
        m->m_32 = 2;
        m->m_36 = 8;
        char *y0 = sub().m_y;
        int k = 248;
        int t = *(int *)(y0 + k);
        h090b539cint(m, (int *)(y0 + 152));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18l, name(), 8, conv(t));
        goto ok;
    } else if (p == 0xc0000008) {
        m->m_32 = 2;
        m->m_36 = 9;
        char *y0 = sub().m_y;
        int k = 252;
        int t = *(int *)(y0 + k);
        h090b5424int(m, (int *)(y0 + 168));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18m, name(), 9, conv(t));
        goto ok;
    } else if (p == 0xc0000009) {
        m->m_32 = 2;
        m->m_36 = 10;
        char *y0 = sub().m_y;
        int k = 256;
        int t = *(int *)(y0 + k);
        int k0 = 184;
        h09052b14int(m, *(int *)(y0 + k0));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18n, name(), 10, conv(t));
        goto ok;
    } else if (p == 0xc000000a) {
        m->m_32 = 2;
        m->m_36 = 11;
        char *y0 = sub().m_y;
        int k = 260;
        int t = *(int *)(y0 + k);
        {
            int k = 188;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18o, name(), 11, conv(t));
        goto ok;
    } else if (p == 0xc000000b) {
        m->m_32 = 2;
        m->m_36 = 12;
        char *y0 = sub().m_y;
        int k = 264;
        int t = *(int *)(y0 + k);
        {
            int k = 192;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18p, name(), 12, conv(t));
        goto ok;
    } else if (p == 0xc000000c) {
        m->m_32 = 2;
        m->m_36 = 13;
        char *y0 = sub().m_y;
        int k = 268;
        int t = *(int *)(y0 + k);
        h090b54acint(m, (int *)(y0 + 196));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18q, name(), 13, conv(t));
        goto ok;
    } else if (p == 0xc000000d) {
        m->m_32 = 2;
        m->m_36 = 14;
        char *y0 = sub().m_y;
        int k = 272;
        int t = *(int *)(y0 + k);
        {
            int k = 208;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18r, name(), 14, conv(t));
        goto ok;
    } else if (p == 0xc000000e) {
        m->m_32 = 2;
        m->m_36 = 15;
        char *y0 = sub().m_y;
        int k = 276;
        int t = *(int *)(y0 + k);
        {
            int k = 212;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18s, name(), 15, conv(t));
        goto ok;
    } else if (p == 0xc000000f) {
        m->m_32 = 2;
        m->m_36 = 16;
        char *y0 = sub().m_y;
        int k = 280;
        int t = *(int *)(y0 + k);
        {
            int k = 216;
            m->put(*(int *)(y0 + k));
        }
        if (lockStatus(&lock38E) != -1)
            goto fail;
        m->put(conv(t));
        if (lockStatus(&lock38E) != -1)
            goto fail;
        trace.info(msg090b5d18t, name(), 16, conv(t));
        goto ok;
    } else {
        trace.error(msg090b5d18u, name(), p);
        goto done;
    }
ok:
    if (!m)
        hbAssertFailed(1573, file090b5d18);
    if (!send(m))
        hbAssertFailed(1575, file090b5d18);
    return;
fail:
    if (lockStatus(&lock38E) == -1)
        hbAssertFailed(1582, file090b5d18);
done:
    if (m)
        m->v1();
}
