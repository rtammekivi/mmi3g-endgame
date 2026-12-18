/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5M4f8aC1EPv=0x08736bb4 _ZN5M4f8aD1Ev=0x08736bd4 d096ff788=0x096ff788 _ZN5R4618D1Ev=0x0842f0da _ZN5L4618D1Ev=0x08431658 d095d00a4=0x095d00a4 d095d00bc=0x095d00bc */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo ti0898e4f8 __asm__("d_09d06f6c");
extern const char s0898e4f8_1[] __asm__("s_096ff8bc");
extern const char s0898e4f8_2[] __asm__("s_096ff8e4");
extern const char d096ff788[];
extern const char s0898e4f8_4[] __asm__("s_096ff910");

struct Str4f8 {
    char *p;
};
struct M4f8a {
    int m_0;
    Str4f8 m_4;
    Str4f8 m_8;
    int m_c;
    M4f8a(void *);
    ~M4f8a();
};
struct Peer4f8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(M4f8a *);
};
extern void fn080641d0(void *, void *) __asm__("FUN_080641d0");
extern void fn0806a1b8(void *, const char *) __asm__("FUN_0806a1b8");

extern "C" void FUN_0898e4f8(char *self, char *p1, int *p2)
{
    CHBTrace t(&ti0898e4f8);
    char *s64 = self + 64;
    M4f8a m(*(char **)(self + 44) + 0x94);
    if (*p2 == 2) {
        fn080641d0(&m.m_4, p1 + 4);
        fn080641d0(&m.m_8, p1);
        switch (*(unsigned *)(p1 + 16)) {
        case 1:
            m.m_c = 0;
            break;
        case 0:
        case 2:
        case 3:
            m.m_c = 1;
            break;
        case 4:
            t.info(s0898e4f8_1);
            break;
        default:
            t.error(s0898e4f8_2);
            break;
        }
    } else {
        fn0806a1b8(&m.m_4, d096ff788);
        fn0806a1b8(&m.m_8, d096ff788);
    }
    m.m_0 = *(int *)(s64 + 4);
    if (t.isEnabled(64)) {
        t.debug(s0898e4f8_4, m.m_0, m.m_4.p + 17, m.m_8.p + 17, m.m_c);
    }
    (*(Peer4f8 **)(self + 44))->v9(&m);
}

extern const CHBTraceInfo ti08434618 __asm__("d_09cdbf9c");
extern const char s08434618_1[] __asm__("s_09516a9c");
extern const char s08434618_2[] __asm__("s_09516acc");

struct R4618 {
    short s0;
    short s1;
    short s2;
    short s3;
    ~R4618();
};
struct L4618 {
    int count;
    int d[5];
    ~L4618();
};
struct E4618 {
    int m_0;
    void *m_4;
};
struct Item4618 {
    unsigned char b0;
    char pad[3];
    int w4;
    short s8;
    short sa;
};
struct C08434618 {
    void *m_0;
    unsigned char m_4;
    unsigned char m_5;
    char pad[2];
    int m_list;
    void f(const int *key) __asm__("FUN_08434618");
};

extern const char *fn08426b00(const int *) __asm__("FUN_08426b00");
extern E4618 *fn08433a58(void *, int) __asm__("FUN_08433a58");
extern int fn08433274(void *, const int *) __asm__("FUN_08433274");
extern int fn084331e0(void *) __asm__("FUN_084331e0");
extern R4618 fn08433564(void *) __asm__("FUN_08433564");
extern L4618 fn08434560(void *) __asm__("FUN_08434560");
extern void fn08433e18(void *, L4618 *) __asm__("FUN_08433e18");
extern Item4618 *fn0843184c(void *, int) __asm__("FUN_0843184c");
extern void fn0847bc3c(void *, unsigned char *, unsigned char *, int) __asm__("FUN_0847bc3c");
extern void fn0847bc8c(void *, unsigned char *, unsigned char *, int) __asm__("FUN_0847bc8c");
extern void fn0847bcdc(void *, unsigned char *, unsigned char *, int) __asm__("FUN_0847bcdc");
extern void fn0847bd2c(void *, unsigned char *, unsigned char *, int) __asm__("FUN_0847bd2c");
extern void fn0847bd7c(void *, unsigned char *, unsigned char *, const int &) __asm__("FUN_0847bd7c");
extern void fn0847bdcc(void *, unsigned char *, unsigned char *, short, short, short, short) __asm__("FUN_0847bdcc");
extern void fn0847be48(void *, unsigned char *, unsigned char *, unsigned char, int, short, short) __asm__("FUN_0847be48");

void C08434618::f(const int *key)
{
    CHBTrace t(&ti08434618);
    t.info(s08434618_1, m_4, m_5, fn08426b00(key));
    switch (*key) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
        break;
    default:
        t.error(s08434618_2, fn08426b00(key));
        break;
    }
    int i = 0;
    char *s0 = (char *)this;
    __asm__("" : "+r"(s0));
    register int *lp0 __asm__("r4") = (int *)(s0 + 8);
    if (i < m_list) {
        do {
            if (fn08433a58(lp0, i)->m_4) {
                unsigned int k = *key;
                if (k <= 8) {
                    char *s1 = (char *)this;
                    __asm__("" : "+r"(s1));
                    int *lp = (int *)(s1 + 8);
                    switch (k) {
                    case 0:
                        fn0847bc3c(fn08433a58(lp, i)->m_4, &m_4, &m_5, fn08433274(this, key));
                        break;
                    case 1:
                        fn0847bc8c(fn08433a58(lp, i)->m_4, &m_4, &m_5, fn08433274(this, key));
                        break;
                    case 2:
                        fn0847bcdc(fn08433a58(lp, i)->m_4, &m_4, &m_5, fn08433274(this, key));
                        break;
                    case 3:
                        fn0847bd2c(fn08433a58(lp, i)->m_4, &m_4, &m_5, fn08433274(this, key));
                        break;
                    case 4:
                        fn0847bd7c(fn08433a58(lp, i)->m_4, &m_4, &m_5, fn084331e0(this));
                        break;
                    case 5: {
                        R4618 r = fn08433564(this);
                        void *cb = fn08433a58(lp, i)->m_4;
                        fn0847bdcc(cb, &m_4, &m_5, r.s0, r.s1, r.s2, r.s3);
                        break;
                    }
                    case 8: {
                        L4618 l = fn08434560(this);
                        fn08433e18(this, &l);
                        if (l.count) {
                            for (int j = 0; j < l.count; j++) {
                                char *s2 = (char *)this;
                                __asm__("" : "+r"(s2));
                                void *cb = fn08433a58(s2 + 8, i)->m_4;
                                unsigned char b0 = fn0843184c(&l, j)->b0;
                                Item4618 *p = fn0843184c(&l, j);
                                short s8 = fn0843184c(&l, j)->s8;
                                short sa = fn0843184c(&l, j)->sa;
                                fn0847be48(cb, &m_4, &m_5, b0, p->w4, s8, sa);
                            }
                        }
                        break;
                    }
                    default:
                        break;
                    }
                }
            }
            int ni = i;
            char *s3 = (char *)this;
            __asm__("" : "+r"(s3));
            lp0 = (int *)(s3 + 8);
            int n = m_list;
            __asm__("" : "+r"(n), "+r"(ni) : "r"(lp0));
            i = ni + 1;
            if (i >= n)
                break;
        } while (1);
    }
}

extern const CHBTraceInfo ti084320a4 __asm__("d_09cdbf90");
extern const char s084320a4_1[] __asm__("s_09515784");
extern const char s084320a4_2[] __asm__("s_095157bc");
extern const char s084320a4_3[] __asm__("s_09515808");
extern const char s084320a4_4[] __asm__("s_09515854");
extern const char s084320a4_5[] __asm__("s_095158a0");
extern const char s084320a4_6[] __asm__("s_095158f4");
extern const int d095d00a4;
extern int d095d00bc;

struct P20a4 {
    unsigned char b0;
    char pad[7];
    short s8;
    short sa;
};
extern int fn08429718(P20a4 *) __asm__("FUN_08429718");
extern int fn08431130(void *, unsigned char) __asm__("FUN_08431130");
extern int fn08431fc4(void *, const unsigned char *, unsigned char *) __asm__("FUN_08431fc4");
extern int fn0808028c(void *, unsigned int, void *, int, int, int) __asm__("FUN_0808028c");
extern int fn08082e10(void *) __asm__("FUN_08082e10");
extern int fn0843117c(void *, int) __asm__("FUN_0843117c");
extern void fn084353fc(const unsigned char *, unsigned char) __asm__("FUN_084353fc");

extern "C" int FUN_084320a4(char *self, const unsigned char *a, P20a4 *p)
{
    int ok = 0;
    CHBTrace t(&ti084320a4);
    t.info(s084320a4_1, a[4], a[5], fn08429718(p));
    register int r1 __asm__("r13") = fn08431130(self, p->b0);
    if (r1) {
        ok = 1;
    } else {
        unsigned char b = 0;
        ok = fn08431fc4(self, a, &b);
        if (ok) {
            register unsigned char sh __asm__("r1") = p->b0;
            int mask = 1 << sh;
            char *dev = self + 12;
            fn0808028c(dev, 0x80040502, &mask, 4, r1, d095d00a4);
            int rc = fn08082e10(dev);
            t.info(s084320a4_2, rc);
            if (((rc == 0) | (rc == 2)) != 0) {
                int msg[4];
                msg[0] = p->b0;
                msg[1] = b;
                msg[2] = p->s8;
                msg[3] = p->sa;
                fn0808028c(dev, 0x80100500, msg, 16, r1, d095d00a4);
                rc = fn08082e10(dev);
                t.info(s084320a4_3, rc);
            }
            if (((rc == 0) | (rc == 2)) != 0) {
                fn0808028c(dev, 0x80040501, &mask, 4, r1, d095d00a4);
                rc = fn08082e10(dev);
                t.info(s084320a4_4, rc);
            }
            switch (rc) {
            case 1:
                ok = 0;
                break;
            case 3:
                ok = 0;
                break;
            case 0:
            case 2:
                ok = 1;
                break;
            default:
                break;
            }
            if (ok)
                ok = fn0843117c(self, mask);
        } else {
            t.error(s084320a4_5);
        }
        if (d095d00bc)
            ok = 1;
        if (ok) {
            int m = 1;
            __asm__("" : "+r"(m));
            *(int *)(self + 48) |= (m << p->b0);
        } else {
            fn084353fc(a, p->b0);
        }
    }
    t.info(s084320a4_6, *(int *)(self + 48), *(int *)(self + 52));
    return ok;
}
