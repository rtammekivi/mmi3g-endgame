/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c d095d00b4=0x095d00b4 d095d00ac=0x095d00ac d095d00b0=0x095d00b0 d095d00a8=0x095d00a8 d09cf5a5c=0x09cf5a5c d09cf5a5d=0x09cf5a5d _ZN6L043f8C1ERKS_=0x0808aadc _ZN6L043f8D1Ev=0x080624a4 _ZN6S043f8D1Ev=0x08077774 d09716b88=0x09716b88 d09716b8c=0x09716b8c d09716b90=0x09716b90 d09a383d4=0x09a383d4 d09d0885e=0x09d0885e _ZN5L1884D1Ev=0x08431658 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo ti08429c48 __asm__("d_09cdbee4");
extern int d095d00b4;
extern int d095d00ac;
extern const char s08429c48_1[] __asm__("s_0951192c");
extern const char s08429c48_2[] __asm__("s_0951193c");
extern const char s08429c48_3[] __asm__("s_0951198c");
extern const char s08429c48_4[] __asm__("s_095119bc");
extern const char s08429c48_5[] __asm__("s_09511a24");
extern const char s08429c48_6[] __asm__("s_09511a7c");
extern int fn08429858(void *) __asm__("FUN_08429858");
extern void fn084298a8(void *) __asm__("FUN_084298a8");
extern int fn08429868(void *) __asm__("FUN_08429868");
extern int fn08429bf8(void *, void *, void *, const char *) __asm__("FUN_08429bf8");
extern void fn08082e60(int, int, const char *) __asm__("FUN_08082e60");

struct C08429c48 {
    char pad0[84];
    char m_54[0x38];
    int m_8c;
    unsigned short m_90;
    int f(int a) __asm__("FUN_08429c48");
};

int C08429c48::f(int a)
{
    CHBTrace t(&ti08429c48);
    if (!m_8c) {
        if (d095d00b4) {
            if (fn08429858(m_54)) {
                unsigned short *p90 = &m_90;
                fn084298a8(this);
                void *p4 = m_54;
                int v8 = fn08429868(m_54);
                int r = fn08429bf8(&p4, &v8, &d095d00ac, s08429c48_1);
                __asm__("" : "+r"(p90) : "r"(r));
                *p90 = r;
                if (r != 0x7fff) {
                    m_8c = 1;
                } else {
                    m_8c = 0;
                    if (a) {
                        t.info(s08429c48_2, r);
                    } else {
                        fn08082e60(0, 1, s08429c48_3);
                        t.error(s08429c48_2, *p90);
                    }
                }
            } else {
                m_8c = 0;
                if (a) {
                    t.info(s08429c48_4);
                } else {
                    fn08082e60(0, 1, s08429c48_5);
                    t.error(s08429c48_4);
                }
            }
        } else {
            m_8c = 0;
            t.info(s08429c48_6);
        }
    }
    return m_8c;
}

extern const CHBTraceInfo ti0842a0f4 __asm__("d_09cdbef0");
extern int d095d00b0;
extern unsigned char d095d00a8;
struct Tbl0842a0f4 {
    char a;
    char b;
    char pad[10];
};
extern Tbl0842a0f4 d09cf5a5c[];
extern const char s0842a0f4_1[] __asm__("s_09511be0");
extern const char s0842a0f4_2[] __asm__("s_09511c44");
extern char *fn0842a0bc(void *, int) __asm__("FUN_0842a0bc");

extern "C" int FUN_0842a0f4(void *self, int *list)
{
    register int i __asm__("r9") = 0;
    register int ret __asm__("r13") = 1;
    CHBTrace t(&ti0842a0f4);
    if (i < *list) {
        do {
            register int ok1 __asm__("r12") = 0;
            if (!d095d00b0) {
                register unsigned char *cntp __asm__("r11") = &d095d00a8;
                register unsigned int j __asm__("r8") = 0;
                if ((unsigned)ok1 < *cntp) {
                    do {
                        register int v __asm__("r3") = fn0842a0bc(list, i)[0];
                        __asm__("" : "+r"(v));
                        if (d09cf5a5c[j].a == v)
                            ok1 = 1;
                        register int nj __asm__("r1") = j;
                        __asm__("" : "+r"(nj));
                        j = (unsigned char)(nj + 1);
                        __asm__("" : "+r"(j));
                        if (j >= *cntp)
                            break;
                    } while (!ok1);
                }
            } else {
                ok1 = 1;
            }
            register int ok2 __asm__("r11") = 0;
            register unsigned int j2 __asm__("r8") = 0;
            if ((unsigned)ok2 < d095d00a8) {
                do {
                    register int v __asm__("r3") = fn0842a0bc(list, i)[1];
                    __asm__("" : "+r"(v));
                    if (d09cf5a5c[j2].b == v)
                        ok2 = 1;
                    register int nj __asm__("r1") = j2;
                    __asm__("" : "+r"(nj));
                    j2 = (unsigned char)(nj + 1);
                    __asm__("" : "+r"(j2));
                    if (j2 >= d095d00a8)
                        break;
                } while (!ok2);
            }
            if (!ok1) {
                ret = 0;
                t.error(s0842a0f4_1, (unsigned char)fn0842a0bc(list, i)[0], i);
            }
            if (!ok2) {
                ret = 0;
                t.error(s0842a0f4_2, (unsigned char)fn0842a0bc(list, i)[1], i);
            }
            register int ni __asm__("r1") = i;
            __asm__("" : "+r"(ni));
            i = (unsigned char)(ni + 1);
            __asm__("" : "+r"(i));
            if (i >= *list)
                break;
        } while (ret);
    }
    return ret;
}

extern const CHBTraceInfo ti089b43f8 __asm__("d_09d0858c");
extern const int g089b43f8 __asm__("d_09a31390");
extern const char s089b43f8_1[] __asm__("s_09716b80");
extern const char d09716b88[];
extern const char d09716b8c[];
extern const char d09716b90[];
extern const char s089b43f8_5[] __asm__("s_09716b94");
extern void fn0806a1b8(void *, const char *) __asm__("FUN_0806a1b8");
extern unsigned short *fn0806b67c(void *, int) __asm__("FUN_0806b67c");
extern void fn0806a21c(void *, const char *) __asm__("FUN_0806a21c");
extern char *fn08049e18(unsigned int, char *, int) __asm__("FUN_08049e18");

struct L043f8 {
    int count;
    int a, b, c;
    L043f8(const L043f8 &);
    ~L043f8();
};
struct S043f8 {
    char *p;
    S043f8() : p((char *)&g089b43f8) {}
    ~S043f8();
};
struct Arg043f8 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    int m_8;
    int m_c;
    L043f8 m_list;
};

extern "C" void FUN_089b43f8(void *self, const Arg043f8 *a)
{
    CHBTrace t(&ti089b43f8);
    L043f8 list(a->m_list);
    S043f8 str;
    int empty = list.count == 0;
    if (empty) {
        fn0806a1b8(&str, s089b43f8_1);
    } else {
        fn0806a1b8(&str, d09716b88);
        for (int i = 0; i < list.count; i++) {
            char buf[8];
            fn08049e18(*fn0806b67c(&list, i), buf, 16);
            fn0806a21c(&str, buf);
            if (i < list.count - 1)
                fn0806a21c(&str, d09716b8c);
            else
                fn0806a21c(&str, d09716b90);
        }
    }
    if (t.isEnabled(64)) {
        int m0 = a->m_0;
        int m4 = a->m_4;
        int m5 = a->m_5;
        int m6 = a->m_6;
        int m8 = a->m_8;
        int mc = a->m_c;
        const char *cs = str.p + 17;
        t.debug(s089b43f8_5, m0, m4, m5, m6, m8, mc, cs);
    }
}

extern int fn0804cc08(const char *) __asm__("FUN_0804cc08");
extern void *fn0807e348(int) __asm__("FUN_0807e348");
extern void fn0807eebc(int, const char *, const char *) __asm__("FUN_0807eebc");
extern int fn0804bf58(char *, const char *, const char *, const char *) __asm__("FUN_0804bf58");
extern const char *d09a383d4[];
extern const char s08602fb0_1[] __asm__("s_095a012c");
extern const char s08602fb0_2[] __asm__("s_095a0ad4");
extern const char s08602fb0_3[] __asm__("s_095a0b2c");

struct C08602fb0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const char *v4();
    char pad[0x90];
    char **m_94;
    char **f() __asm__("FUN_08602fb0");
};

char **C08602fb0::f()
{
    int n = 0;
    int len = fn0804cc08(v4());
    len += fn0804cc08(v4());
    if (!m_94) {
        m_94 = (char **)fn0807e348(12);
        if (!m_94)
            fn0807eebc(0x1b2, s08602fb0_1, s08602fb0_2);
        for (; d09a383d4[n]; n++) {
            m_94[n] = (char *)fn0807e348(len + fn0804cc08(d09a383d4[n]));
            char **slot = &m_94[n];
            __asm__("" : "+r"(slot));
            if (*slot) {
                const char *s1 = v4();
                const char *s2 = v4();
                fn0804bf58(*slot, d09a383d4[n], s1, s2);
            } else {
                fn0807eebc(0x1c2, s08602fb0_1, s08602fb0_3);
            }
        }
        m_94[n] = 0;
    }
    return m_94;
}

extern const CHBTraceInfo ti089b7a94 __asm__("d_09d08934");
extern const char s089b7a94_1[] __asm__("s_09719288");
extern const char s089b7a94_2[] __asm__("s_09719298");
extern const char s089b7a94_3[] __asm__("s_097192a8");
extern short d09d0885e;
extern int fn089b766e(void *) __asm__("FUN_089b766e");
extern void *fn089b7834(void *) __asm__("FUN_089b7834");
extern void fn089b9660(void *, short) __asm__("FUN_089b9660");

struct Sub089b7a94 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(short);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(const int &);
};
struct Base089b7a94 {
    virtual void b0();
    char pad0[16];
};
struct C089b7a94 : Base089b7a94, Sub089b7a94 {
    void f(const short *arg) __asm__("FUN_089b7a94");
};

void C089b7a94::f(const short *arg)
{
    CHBTrace t(&ti089b7a94);
    t.info(s089b7a94_1, *arg);
    if (*arg >= 0 && *arg <= d09d0885e) {
        Sub089b7a94 *sub = this;
        sub->v9(0);
        if (fn089b766e((char *)this + 0xcc) == 1) {
            t.info(s089b7a94_2, *arg);
            fn089b9660(fn089b7834((char *)this + 0xe0), *arg);
        }
        sub->v4(*arg);
    } else {
        v9(1);
        t.info(s089b7a94_3);
    }
}

extern const CHBTraceInfo ti08431884 __asm__("d_09cdbf90");
extern const char s08431884_1[] __asm__("s_095150d0");
extern const char s08431884_2[] __asm__("s_09515108");
extern const char s08431884_3[] __asm__("s_09515148");
struct L1884 {
    int count;
    int d[5];
    ~L1884();
};
extern L1884 fn08434560(const unsigned char *) __asm__("FUN_08434560");
extern unsigned char *fn0843184c(void *, int) __asm__("FUN_0843184c");
extern int fn08429718(void *) __asm__("FUN_08429718");
extern int fn08431350(void *, const unsigned char *, unsigned char) __asm__("FUN_08431350");

extern "C" int FUN_08431884(void *self, const unsigned char *a)
{
    CHBTrace t(&ti08431884);
    t.info(s08431884_1, a[4], a[5]);
    int ok = 1;
    L1884 list = fn08434560(a);
    if (list.count) {
        register int i __asm__("r11") = 0;
        if (i < list.count) {
            do {
                unsigned char a4 = a[4];
                unsigned char a5 = a[5];
                int s = fn08429718(fn0843184c(&list, i));
                t.info(s08431884_2, i, a4, a5, s);
                unsigned char c = *fn0843184c(&list, i);
                if (!fn08431350(self, a, c))
                    ok = 0;
                i++;
            } while (i < list.count);
        }
    } else {
        t.info(s08431884_3);
    }
    return ok;
}
