/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9L0842a64cC1Ev=0x084298c4 _ZN9L0842a64cD1Ev=0x08429a0c _ZN9B0842ab90C2Ev=0x08429924 _ZN10M10842ab90C1Ev=0x08429994 _ZN10M20842ab90C1Ev=0x08429bd8 _ZN10M30842ab90C1Ev=0x084316b0 _ZTV9C0842ab90=0x09511514 _ZN9C0842ab90C1Eiii=0x0842ab90 _ZN6S3012AC1Ev=0x0842f0b0 _ZN6S3012AD1Ev=0x0842f0da _ZN9R08431558D1Ev=0x084297ce */
#pragma interface
#include "CHBTrace.h"

struct Item089bad70 {
    int a;
    int b;
    int c;
};
extern Item089bad70 **at089bad70(char *, int) __asm__("FUN_089ba9e0");
extern void use089bad70(char *, int *, int *, int *) __asm__("FUN_089bac04");
extern void dtor089bad70(int *) __asm__("FUN_0807d524");
extern void del089bad70(void *) __asm__("FUN_0807e414");
extern void pop089bad70(char *) __asm__("FUN_089ba99c");

void f089bad70(char *self) __asm__("FUN_089bad70");
void f089bad70(char *self)
{
    int i = *(int *)(self + 0x23fc) - 1;
    while (i >= 0) {
        char *list = self + 0x23fc;
        Item089bad70 *it = *at089bad70(list, i);
        register int k __asm__("r0") = 0x80;
        if (*(int *)(self + k) != 1)
            break;
        use089bad70(self, &it->a, &it->b, &it->c);
        if (it) {
            dtor089bad70(&it->c);
            del089bad70(it);
        }
        pop089bad70(list);
        i--;
    }
}

extern const CHBTraceInfo ti08364308 __asm__("d_09cd90f4");
extern const char s08364308[] __asm__("s_094940a4");
extern void set08364308(char *, const int &, const int &) __asm__("FUN_08356abc");
void f08364308(char *self, const unsigned char *a) __asm__("FUN_08364308");
void f08364308(char *self, const unsigned char *a)
{
    CHBTrace t(&ti08364308);
    int b0 = *a & 1;
    register int k0 __asm__("r0") = 0x27c;
    char *dev = *(char **)(self + k0);
    k0 = 0xe8;
    int v0 = *(int *)(dev + k0);
    set08364308(dev + 0x78c, v0, b0);
    int b1 = (*a >> 1) & 1;
    register int kf8 __asm__("r1") = 0xf8;
    k0 = 0x27c;
    char *dev2 = *(char **)(self + k0);
    if (*(int *)(dev2 + kf8)) {
        k0 = 0xec;
        int v1 = *(int *)(dev2 + k0);
        set08364308(dev2 + 0x764, v1, b1);
    } else if (b1) {
        t.warning(s08364308);
    }
}

extern const CHBTraceInfo ti08426984 __asm__("d_09cdb93c");
extern const char s08426984[] __asm__("s_09510014");
extern void g08426984(char *) __asm__("FUN_084268d8");
void f08426984(char *self, char *a) __asm__("FUN_08426984");
void f08426984(char *self, char *a)
{
    CHBTrace t(&ti08426984);
    char *o = *(char **)(a + 20);
    if (o) {
        int st = *(int *)(o + 0xec);
        char *q = o + 100;
        __asm__("" : "+r"(q));
        int v = *(int *)q;
        if (st == 2) {
            if (v) {
                t.info(s08426984);
                g08426984(self);
            }
        }
    }
}

extern int sprintf08430c2c(char *, const char *, ...) __asm__("FUN_0804bf58");
extern char buf08430c2c[] __asm__("s_09a377e8");
extern const char fmt08430c2c[] __asm__("s_09514554");
struct S08430c2c {
    short a, b;
    unsigned short c_raw;
    short d;
};
char *f08430c2c(S08430c2c *s) __asm__("FUN_08430c2c");
char *f08430c2c(S08430c2c *s)
{
    int a = s->a;
    int b = s->b;
    register char *p __asm__("r1") = (char *)s + 4;
    __asm__("" : "+r"(p));
    int c = *(short *)p;
    sprintf08430c2c(buf08430c2c, fmt08430c2c, a, b, c, s->d);
    return buf08430c2c;
}

extern const CHBTraceInfo ti08432cb4 __asm__("d_09cdbf90");
extern const char s08432cb4[] __asm__("s_09515f14");
extern int f08427090_cb(unsigned char, unsigned char, unsigned char *) __asm__("FUN_08427090");
extern int f08432bcc_cb(char *, unsigned char) __asm__("FUN_08432bcc");
int f08432cb4(char *self, const unsigned char *a, const unsigned char *b, unsigned char *out, int flag) __asm__("FUN_08432cb4");
int f08432cb4(char *self, const unsigned char *a, const unsigned char *b, unsigned char *out, int flag)
{
    register int ok __asm__("r8") = 0;
    CHBTrace t(&ti08432cb4);
    t.info(s08432cb4, *a, *b);
    *out = ok;
    do {
        ok = f08427090_cb(*a, *b, out);
        if (!ok)
            break;
        if (flag)
            ok = f08432bcc_cb(self, *out);
        if (ok)
            break;
        (*out)++;
    } while (*out != 0);
    return ok;
}

extern const CHBTraceInfo ti0842a64c __asm__("d_09cdbecc");
extern const char s0842a64c_1[] __asm__("s_09511d40");
extern const char s0842a64c_2[] __asm__("s_09511d7c");
struct Pair0842a64c {
    unsigned char a;
    unsigned char b;
};
struct L0842a64c {
    char d[16];
    L0842a64c();
    ~L0842a64c();
    void add(const Pair0842a64c &) __asm__("FUN_0842a630");
};
struct Sink0842a64c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(const L0842a64c &);
};
extern char *at0842a64c(char *, int) __asm__("FUN_08429eac");
extern char *get0842a64c(char *) __asm__("FUN_08429838");
void f0842a64c(char *self) __asm__("FUN_0842a64c");
void f0842a64c(char *self)
{
    int i = 0;
    CHBTrace t(&ti0842a64c);
    t.info(s0842a64c_1);
    Pair0842a64c p;
    L0842a64c l;
    register int z __asm__("r0") = 0;
    __asm__("" : "+r"(z));
    if (z < *(int *)(self + 28)) {
        do {
            char *e = get0842a64c(at0842a64c(self + 28, i));
            if (e) {
                p.a = e[4];
                p.b = e[5];
                l.add(p);
            }
            i++;
        } while (i < *(int *)(self + 28));
    }
    Sink0842a64c *s = *(Sink0842a64c **)(self + 16);
    if (s)
        s->v5(l);
    else
        t.error(s0842a64c_2);
}

extern const CHBTraceInfo ti08433a90 __asm__("d_09cdbf9c");
extern const char s08433a90[] __asm__("s_095167d4");
struct B08433a90 {
    char pad[4];
    unsigned char m_4;
    unsigned char m_5;
};
struct E08433a90 {
    int m_0;
    void *m_4;
};
extern const char *str08433a90(B08433a90 *) __asm__("FUN_08429758");
extern E08433a90 *at08433a90(char *, int) __asm__("FUN_08433a58");
extern void cb08433a90(void *, unsigned char *, unsigned char *, int, B08433a90 *) __asm__("FUN_0847bec8");
struct C08433a90 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    short m_6;
    int m_8;
    void f(int a, B08433a90 *b) __asm__("FUN_08433a90");
};
void C08433a90::f(int a, B08433a90 *b)
{
    CHBTrace t(&ti08433a90);
    t.info(s08433a90, m_4, m_5, a, str08433a90(b), b->m_4, b->m_5);
    for (int i = 0; i < m_8; i++) {
        if (at08433a90((char *)this + 8, i)->m_4) {
            void *p = at08433a90((char *)this + 8, i)->m_4;
            cb08433a90(p, &m_4, &m_5, a, b);
        }
    }
}

extern const CHBTraceInfo ti0842ab90 __asm__("d_09cdbefc");
extern const char s0842ab90[] __asm__("s_09511e2c");
extern int g0842ab90 __asm__("d_095d00b4");
extern void f0842aae8_ab(void *) __asm__("FUN_0842aae8");
extern void f0842a64c_ab(void *) __asm__("FUN_0842a64c");
extern int f08429c48_ab(void *, int) __asm__("FUN_08429c48");
struct B0842ab90 {
    int m_4;
    int m_8;
    int m_12;
    B0842ab90();
    virtual void v0();
};
struct M10842ab90 {
    char d[40];
    M10842ab90();
};
struct M20842ab90 {
    char d[16];
    M20842ab90();
};
struct M30842ab90 {
    char d[56];
    M30842ab90();
};
struct C0842ab90 : B0842ab90 {
    int m_16;
    int m_20;
    int m_24;
    M10842ab90 m_28;
    M20842ab90 m_68;
    M30842ab90 m_84;
    int m_140;
    short m_144;
    C0842ab90(int a, int b, int c);
    virtual void v0();
};
C0842ab90::C0842ab90(int a, int b, int c)
    : m_16(a), m_20(b), m_24(c), m_28(), m_68(), m_84(), m_140(0), m_144(0x7fff)
{
    CHBTrace t(&ti0842ab90);
    t.info(s0842ab90);
    f0842aae8_ab(this);
    f0842a64c_ab(this);
    if (g0842ab90)
        f08429c48_ab(this, 1);
}

extern const char s08432d60_1[] __asm__("s_09515f50");
extern const char s08432d60_2[] __asm__("s_09515fa8");
extern const char s08432d60_3[] __asm__("s_09516018");
extern void clr08432d60(char *, int, const unsigned char *) __asm__("FUN_08066840");
extern int find08432d60(char *, int, int, int *) __asm__("FUN_08431994");
extern void rem08432d60(char *, int, int) __asm__("FUN_08412a04");
extern void fin08432d60(char *) __asm__("FUN_084317c8");
int f08432d60(char *self, int a, int b) __asm__("FUN_08432d60");
int f08432d60(char *self, int a, int b)
{
    register int ret __asm__("r9") = 0;
    CHBTrace t(&ti08432cb4);
    char *list = self + 24;
    t.info(s08432d60_1, a, b, *(int *)(self + 24));
    if (*(int *)(self + 24)) {
        if (b == 255) {
            unsigned char z = ret;
            clr08432d60(list, 0, &z);
            ret = 1;
        } else {
            int idx = ret;
            if (find08432d60(self, a, b, &idx)) {
                rem08432d60(list, idx, idx);
                ret = 1;
            } else {
                t.info(s08432d60_2);
            }
        }
    } else {
        t.info(s08432d60_3);
        ret = 1;
    }
    fin08432d60(self);
    return ret;
}

extern const CHBTraceInfo ti0843aac4 __asm__("d_09cdc23c");
extern const char s0843aac4_1[] __asm__("s_09518e70");
extern const char s0843aac4_2[] __asm__("s_09518eb0");
struct E0843aac4 {
    unsigned short m_0;
    unsigned short m_2;
};
extern int assign0843aac4(char *, const int *) __asm__("FUN_084385d0");
extern E0843aac4 *at0843aac4(char *, int) __asm__("FUN_08437f84");
extern void fin0843aac4(char *) __asm__("FUN_0843a49c");
void f0843aac4(char *self, const int *a) __asm__("FUN_0843aac4");
void f0843aac4(char *self, const int *a)
{
    register int z __asm__("r9") = 0;
    __asm__("" : "+r"(z));
    register int i __asm__("r11") = 0;
    CHBTrace t(&ti0843aac4);
    t.info(s0843aac4_1, *a);
    register int k __asm__("r0") = 0x154;
    *(int *)(self + k) = z;
    char *l = self + 0x144;
    __asm__("" : "+r"(l));
    assign0843aac4(l, a);
    if (z < *(int *)l) {
        register char *lp __asm__("r9");
        do {
            lp = (char *)0x144;
            __asm__("" : "+r"(lp));
            lp += (int)self;
            unsigned short v1 = at0843aac4(lp, i)->m_2;
            unsigned short v0 = at0843aac4(lp, i)->m_0;
            t.info(s0843aac4_2, i, v1, v0);
            i++;
        } while (i < *(int *)lp);
    }
    fin0843aac4(self);
}

extern const CHBTraceInfo ti0843df00 __asm__("d_09cdc24c");
extern const char s0843df00_1[] __asm__("s_0951a298");
extern const char s0843df00_2[] __asm__("s_0951a2c4");
extern const char s0843dcb4_0[] __asm__("s_0951a0a8");
extern const char s0843dcb4_1[] __asm__("s_0951a0e0");
extern const char s0843dcb4_2[] __asm__("s_0951a140");
extern const char s0843dcb4_3[] __asm__("s_0951a1b0");
extern void f0836dbf4_df(void *) __asm__("FUN_0836dbf4");
extern int getb0843dcb4(char *) __asm__("FUN_0809d03c");
struct Sink0843df00 {
    virtual void v0();
    virtual void v1();
    virtual void v2(unsigned, unsigned, int);
    virtual void v3(unsigned, unsigned, int);
    virtual void v4();
    virtual void v5();
    virtual void v6(unsigned char, unsigned char, unsigned char, unsigned char);
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
};
struct C0843df00 {
    char pad0[20];
    unsigned short m_20;
    char pad1[22];
    unsigned char *m_44;
    unsigned char *m_48;
    char *m_52;
    void *m_56;
    int m_60;
    Sink0843df00 *m_64;
    void f0() __asm__("FUN_0843df00");
    void f1() __asm__("FUN_0843dcb4");
};
void C0843df00::f0()
{
    CHBTrace t(&ti0843df00);
    t.warning(s0843df00_1);
    f0836dbf4_df(m_56);
    if (m_64 && m_48) {
        unsigned char *p = m_48;
        m_64->v11(p[0], p[1], p[2], m_20 >> 8, (unsigned char)m_20, p[3]);
        unsigned char *p2 = m_48;
        unsigned r = (p2[0] << 24) | (p2[1] << 16) | p2[2];
        m_64->v3(((unsigned)m_20 << 16) | p2[3], r, 0);
        del089bad70(m_48);
        m_48 = 0;
    } else {
        t.warning(s0843df00_1);
    }
    t.info(s0843df00_2, m_20);
}
void C0843df00::f1()
{
    CHBTrace t(&ti0843df00);
    t.info(s0843dcb4_0, m_20);
    if (m_64 && m_44) {
        unsigned short val = (m_44[0] << 8) | m_44[1];
        m_64->v6(m_44[0], m_44[1], m_20 >> 8, (unsigned char)m_20);
        del089bad70(m_44);
        m_44 = 0;
        unsigned cur = ((unsigned)(unsigned char)getb0843dcb4(m_52 + 0x1b0) << 8) | (unsigned char)getb0843dcb4(m_52 + 0x1c8);
        if (val == cur) {
            t.info(s0843dcb4_1, m_20, val);
            m_64->v2(m_20, val, 1);
        } else {
            unsigned cur2 = ((unsigned)(unsigned char)getb0843dcb4(m_52 + 0x1b0) << 8) | (unsigned char)getb0843dcb4(m_52 + 0x1c8);
            t.warning(s0843dcb4_2, m_20, cur2, val);
            m_64->v2(m_20, val, 0);
        }
    } else {
        t.warning(s0843dcb4_3);
    }
}

struct S3012A {
    S3012A();
    ~S3012A();
    short m_c;
    short m_d;
    short m_e;
    short m_f;
};
extern const CHBTraceInfo ti08430120 __asm__("d_09cdbf20");
extern const char fmt08430120[] __asm__("s_09513e5c");
void h08430120(char *, const unsigned char &, const unsigned char &, S3012A &) __asm__("FUN_0842b308");
typedef void (*Fn08430120)(char *, const unsigned char &, const unsigned char &, int *);
void f08430120(char *self, const unsigned char &a, const unsigned char &b, const short &c, const short &d, const short &e, const short &f) __asm__("FUN_08430120");
void f08430120(char *self, const unsigned char &a, const unsigned char &b, const short &c, const short &d, const short &e, const short &f)
{
    CHBTrace trace(&ti08430120);
    trace.info(fmt08430120, a, b, c, d, e, f);
    char *q = self + 20;
    const int &w = *(int *)(q + 108);
    int wv = w;
    if (wv) {
        S3012A s;
        s.m_c = c;
        s.m_d = d;
        s.m_e = e;
        s.m_f = f;
        h08430120(self + 0x380, a, b, s);
    } else {
        char *m = *(char **)(self + 20);
        int two = 2;
        (*(Fn08430120 *)(m + 124 + 12))(q, a, b, &two);
    }
}

extern const int tmoA4 __asm__("d_095d00a4");
extern const int tmoAC __asm__("d_095d00ac");
extern int flagBC __asm__("d_095d00bc");
int devctl0843(char *, int, void *, int, int, int) __asm__("FUN_0808028c");
int errno0843(char *) __asm__("FUN_08082e10");

struct M08430f14 {
    int a;
    int b;
};
extern const char fmt1_08430f14[] __asm__("s_095149a0");
extern const char fmt2_08430f14[] __asm__("s_09514a10");
int ch08430f14(int, int) __asm__("FUN_0842700c");
int f08430f14(char *self, int a, int b) __asm__("FUN_08430f14");
int f08430f14(char *self, int a, int b)
{
    CHBTrace t(&ti08432cb4);
    t.info(fmt1_08430f14, a, b);
    int ok;
    int ch = ch08430f14(a, b);
    if (ch != 0xff) {
        M08430f14 m = { 0, 0 };
        m.b = ch;
        devctl0843((m.a = b, self), 0x80080501, &m, 8, 0, tmoAC);
        int e = errno0843(self);
        t.info(fmt2_08430f14, m.b, m.a, e);
        ok = 0;
        switch (e) {
        case 0: ok = 1; break;
        case 1: ok = 0; break;
        case 2: ok = 1; break;
        case 3: ok = 0; break;
        }
    } else {
        ok = 1;
    }
    if (flagBC)
        ok = 1;
    return ok;
}

extern const char s1_1b70[] __asm__("s_0951539c");
extern const char s2_1b70[] __asm__("s_095153ec");
extern const char s3_1b70[] __asm__("s_0951544c");
extern int get08431b70(char *, const unsigned char *, unsigned char *) __asm__("FUN_08431aa4");
extern int flush08431b70(char *) __asm__("FUN_08430e54");
int f08431b70(char *self, const unsigned char *a, int b, int c) __asm__("FUN_08431b70");
int f08431b70(char *self, const unsigned char *a, int b, int c)
{
    int ok = 0;
    CHBTrace t(&ti08432cb4);
    t.info(s1_1b70, *a, b, c);
    unsigned char ch = ok;
    ok = get08431b70(self, a, &ch);
    if (ok) {
        M08430f14 m;
        m.a = ch;
        devctl0843((m.b = b, self), 0x8008050b, &m, 8, 0, tmoAC);
        int e = errno0843(self);
        t.info(s2_1b70, m.b, m.a, e);
        switch (e) {
        case 0: ok = 1; break;
        case 1: ok = 0; break;
        case 2: ok = 1; break;
        case 3: ok = 0; break;
        }
    } else {
        t.warning(s3_1b70);
    }
    int f = flagBC;
    if (f)
        ok = 1;
    if (c) {
        if (ok) {
            ok = flush08431b70(self);
            if (f)
                ok = 1;
        }
    }
    return ok;
}

extern const char s1_1350[] __asm__("s_09514dec");
extern const char s2_1350[] __asm__("s_09514e48");
extern int clr08431350(char *, int) __asm__("FUN_08431264");
extern void err08431350(void *, int) __asm__("FUN_084353fc");
int f08431350(char *self, void *a, int b) __asm__("FUN_08431350");
int f08431350(char *self, void *a, int b)
{
    register int ok __asm__("r9") = 0;
    CHBTrace t(&ti08432cb4);
    int mask = 1 << b;
    char *o = self + 12;
    devctl0843(o, 0x80040502, &mask, 4, ok, tmoA4);
    int e = errno0843(o);
    t.info(s1_1350, b, e);
    switch (e) {
    case 0: ok = 1; break;
    case 1: ok = 0; break;
    case 2: ok = 1; break;
    case 3: ok = 0; break;
    }
    int ok2 = clr08431350(self, mask);
    if (flagBC) {
        ok = 1;
        ok2 = 1;
        goto body;
    }
    if (ok) {
    body:
        mask = ~mask;
        *(int *)(self + 48) &= mask;
        if (ok2)
            goto done;
    }
    err08431350(a, b);
done:
    t.info(s2_1350, *(int *)(self + 48), *(int *)(self + 52));
    int ret = 0;
    if (ok) {
        if (ok2)
            ret = 1;
    }
    return ret;
}

extern const char s1_1558[] __asm__("s_09514fc8");
extern const char s2_1558[] __asm__("s_09515020");
struct R08431558 {
    int a;
    int b;
    ~R08431558();
};
extern R08431558 mk08431558(char *, M08430f14 *) __asm__("FUN_0843146c");
extern int assign08431558(void *, const R08431558 &) __asm__("FUN_08430cac");
int f08431558(char *self, int a, void *out) __asm__("FUN_08431558");
int f08431558(char *self, int a, void *out)
{
    register int ok __asm__("r9") = 0;
    CHBTrace t(&ti08432cb4);
    M08430f14 m = { 0, 0 };
    devctl0843((m.a = a, self + 12), 0xc0080505, &m, 8, ok, tmoA4);
    int e = errno0843(self);
    t.info(s1_1558, e);
    switch (e) {
    case 0: ok = 1; break;
    case 1: ok = 0; break;
    case 2: ok = 1; break;
    case 3: ok = 0; break;
    }
    if (flagBC) {
        ok = 1;
        goto body;
    }
    if (ok) {
    body:
        t.info(s2_1558, *(int *)((char *)&t + 16));
        register char *fp __asm__("r5") = (char *)&t;
        __asm__("" : "+r"(fp));
        R08431558 r = mk08431558(self, (M08430f14 *)(fp + 12));
        assign08431558(out, r);
    }
    return ok;
}
