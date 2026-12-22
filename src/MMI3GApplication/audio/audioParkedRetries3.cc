/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5K2f44C1Ev=0x089c2f44 _ZN5K2f44nwEj=0x0807e738 _ZN5K3f2cC1ERK6KStr98=0x089c3f2c _ZN5K3f2cnwEj=0x0807e738 _ZN6S0a3acC1Ei=0x08078040 _ZN6S0a3acD1Ev=0x08077774 _ZN6S028bcD1Ev=0x08077774 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo ti089b318c __asm__("d_09d086c4");
extern const char s089b318c[] __asm__("s_09716720");
struct C089b318c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const int &);
    void f() __asm__("FUN_089b318c");
};
void C089b318c::f()
{
    CHBTrace t(&ti089b318c);
    char *dev = *(char **)((char *)this + 0x36c);
    register int state __asm__("r2") = *(int *)(dev + 0x204);
    register int k __asm__("r0") = 0xb4;
    int flag = *(int *)(dev + k);
    register int saved __asm__("r10") = state;
    if (state == 2) {
        t.info(s089b318c, flag);
        if (flag) {
            int three = 3;
            v4(three);
        } else {
            int s = saved;
            v4(s);
        }
    }
}

extern const CHBTraceInfo ti08431fc4 __asm__("d_09cdbf90");
extern const char s1_1fc4[] __asm__("s_095156dc");
extern const char s2_1fc4[] __asm__("s_09515718");
extern int f08431ca4(char *, const unsigned char *, int *, unsigned char *) __asm__("FUN_08431ca4");
extern int f084271bc(int *, unsigned char) __asm__("FUN_084271bc");

int f08431fc4(char *self, const unsigned char *a, unsigned char *out) __asm__("FUN_08431fc4");
int f08431fc4(char *self, const unsigned char *a, unsigned char *out)
{
    register int ret __asm__("r11") = 0;
    CHBTrace t(&ti08431fc4);
    t.info(s1_1fc4, a[4], a[5]);
    unsigned char ch = ret;
    int k = 8;
    if (f08431ca4(self, a, &k, &ch)) {
        *out = ret;
        int done = 0;
        unsigned char i = 0;
        do {
            int k2 = 8;
            if (f084271bc(&k2, i)) {
                if (ch == i) {
                    done = 1;
                    ret = 1;
                } else {
                    (*out)++;
                }
            }
            i++;
            if (i > 9)
                break;
        } while (!done);
    } else {
        t.error(s2_1fc4);
    }
    return ret;
}

extern const char s1_2bcc[] __asm__("s_09515ec8");
extern int f0842700c(int, int) __asm__("FUN_0842700c");
extern int f084271bc_i(int *, int) __asm__("FUN_084271bc");
extern unsigned char *at08432bcc(char *, int) __asm__("FUN_08085ef4");
int f08432bcc(char *self, int a) __asm__("FUN_08432bcc");
int f08432bcc(char *self, int a)
{
    register int i __asm__("r8") = 0;
    int conflict = 0;
    CHBTrace t(&ti08431fc4);
    t.info(s1_2bcc, a);
    do {
        int ch = f0842700c(a, i);
        if (ch != 0xff) {
            char *list = self + 24;
            register int hit __asm__("r9") = 0;
            register int j __asm__("r10") = 0;
            if (hit < *(int *)(self + 24)) {
                do {
                    int ch2 = f0842700c(*at08432bcc(list, j), i);
                    if (ch2 != 0xff) {
                        if (ch2 != ch) {
                            hit = 1;
                            conflict = 1;
                        } else {
                            int k = 9;
                            if (f084271bc_i(&k, i) != 1) {
                                hit = 1;
                                conflict = 1;
                            }
                        }
                    }
                    j++;
                    if (j >= *(int *)(self + 24))
                        break;
                } while (!hit);
            }
        }
        register int next __asm__("r1") = i;
        __asm__("" : "+r"(next));
        i = (unsigned char)(next + 1);
        __asm__("" : "+r"(i));
        if ((unsigned)i > 9)
            break;
    } while (!conflict);
    return !conflict;
}

extern const CHBTraceInfo ti08435624 __asm__("d_09cdbf9c");
extern const char s08435624_a[] __asm__("s_09516fac");
extern const char s08435624_b[] __asm__("s_09517014");
struct Item08435624 {
    unsigned char id;
    Item08435624 &operator=(const Item08435624 &o) __asm__("FUN_08430c6c");
};
extern Item08435624 *fn0843184c(void *, int) __asm__("FUN_0843184c");
extern int fn08429718(void *) __asm__("FUN_08429718");
extern void fn08435608(void *, void *) __asm__("FUN_08435608");
extern void fn08433e18(void *, void *) __asm__("FUN_08433e18");

extern "C" void FUN_08435624(char *self, int *list, Item08435624 *item)
{
    register int found __asm__("r8") = 0;
    int i = 0;
    CHBTrace t(&ti08435624);
    __asm__("" : "+r"(found));
    if (found < *list) {
        do {
            Item08435624 *p = fn0843184c(list, i);
            unsigned int b = p->id;
            unsigned int a = item->id;
            if (b == a) {
                t.info(s08435624_a, (unsigned char)self[4], (unsigned char)self[5], fn08429718(item));
                found = 1;
                *fn0843184c(list, i) = *item;
            }
            i++;
            if (found)
                goto done;
        } while (i < *list);
    }
    t.info(s08435624_b, (unsigned char)self[4], (unsigned char)self[5], fn08429718(item));
    fn08435608(list, item);
done:
    fn08433e18(self, list);
}

extern const char s08431994_a[] __asm__("s_0951519c");
extern const char s08431994_b[] __asm__("s_095151f0");
extern const char s08431994_c[] __asm__("s_09515258");
extern void fn084317c8(void *) __asm__("FUN_084317c8");
extern unsigned char *fn08085ef4(void *, int) __asm__("FUN_08085ef4");
extern int fn08427138(int, unsigned char *, unsigned char *) __asm__("FUN_08427138");

extern "C" int FUN_08431994(char *self, int a1, int a2, int *outIdx)
{
    register int i __asm__("r10") = 0;
    register int ret __asm__("r11") = 0;
    CHBTrace t(&ti08431fc4);
    unsigned char b0;
    unsigned char b1;
    unsigned char *p_b1 = &b1;
    t.info(s08431994_a, a1, a2, *(int *)(self + 24));
    int found = ret;
    b0 = ret;
    *p_b1 = ret;
    __asm__("" : "+r"(p_b1));
    fn084317c8(self);
    __asm__("" : "+r"(ret));
    if (ret < *(int *)(self + 24)) {
        {
            register int d __asm__("macl");
            __asm__ volatile("" : "=r"(d));
        }
        do {
            typedef unsigned char *(*AtFn)(void *, int);
            register AtFn f_at __asm__("r12") = fn08085ef4;
            unsigned char *p = f_at(self + 24, i);
            if (fn08427138(*p, &b0, p_b1)) {
                if (a2 == *p_b1) {
                    *outIdx = i;
                    found = 1;
                }
            } else {
                t.info(s08431994_b, *f_at(self + 24, i));
            }
            i++;
            if (i >= *(int *)(self + 24))
                break;
        } while (!found);
    }
    if (found) {
        ret = 1;
    } else {
        *outIdx = -1;
        t.info(s08431994_c);
    }
    {
        register int z __asm__("r1");
        __asm__ volatile("" : "=z"(z));
    }
    return ret;
}

struct K0fc7T {
    ~K0fc7T() {}
    K0fc7T &operator=(const K0fc7T &o)
    {
        m_a = o.m_a;
        m_b = o.m_b;
        return *this;
    }
    int operator==(const K0fc7T &o) const
    {
        return m_a == o.m_a && m_b == o.m_b;
    }
    int m_a;
    int m_b;
};
struct KStr98 {
    char *m_p;
    int m_b;
    KStr98 &operator=(const KStr98 &o) __asm__("FUN_080641d0");
};
struct K2f44 {
    K2f44();
    void *operator new(unsigned n) throw();
    char m_d[36];
};
struct K3f2c {
    K3f2c(const KStr98 &s);
    void *operator new(unsigned n) throw();
    char m_d[40];
};
struct K0fc7M {
    char pad[0x28];
    K0fc7T add(void *o) __asm__("FUN_08305dac");
    int has(const K0fc7T &t) __asm__("FUN_08c77a40");
};

extern const K0fc7T g089bfc7c __asm__("d_09d0ad54");
extern const CHBTraceInfo ti089bfc7c __asm__("d_09d08bbc");
extern const CHBTraceInfo ti089bf988 __asm__("d_09d08bd4");
extern const char c_089bfc7c[] __asm__("s_0971bb38");
extern const char FUN_089bfc7c[] __asm__("s_0971bb50");
extern const char e_089bfc7c[] __asm__("s_0971bba4");
extern const char s_089bf988_a[] __asm__("s_0971ba14");
extern const char s_089bf988_b[] __asm__("s_0971ba30");
extern const char s_089bf988_c[] __asm__("s_0971ba70");
extern void err089bfc7c(char *, int) __asm__("FUN_089c24a8");

struct C089bfc7c {
    char pad0[0x118];
    K0fc7M m_map2;
    K0fc7T m_cur2;
    char pad1[0x30];
    K0fc7M m_map;
    K0fc7T m_cur;
    KStr98 m_str;
    int m_ok;
    void f() __asm__("FUN_089bfc7c");
    void g(const KStr98 &s) __asm__("FUN_089bf988");
};

void C089bfc7c::f()
{
    CHBTrace t(&ti089bfc7c);
    register int k __asm__("r0") = 0x1b0;
    if (*(int *)((char *)this + k)) {
        if (g089bfc7c == m_cur) {
            t.info(c_089bfc7c);
            m_cur = m_map.add(new K2f44());
        } else if (m_map.has(m_cur)) {
            t.info(c_089bfc7c);
            m_cur = m_map.add(new K2f44());
        } else {
            t.info(FUN_089bfc7c);
        }
    } else {
        t.info(e_089bfc7c);
        err089bfc7c((char *)this + 20, 0x80000003);
    }
}

void C089bfc7c::g(const KStr98 &s)
{
    CHBTrace t(&ti089bf988);
    register int k __asm__("r0") = 0x1b0;
    int ok = *(int *)((char *)this + k);
    if (ok) {
        m_str = s;
        if (g089bfc7c == m_cur2) {
            if (t.isEnabled(64))
                t.debug(s_089bf988_a, s.m_p + 17);
            m_cur2 = m_map2.add(new K3f2c(m_str));
        } else if (m_map2.has(m_cur2)) {
            if (t.isEnabled(64))
                t.debug(s_089bf988_a, s.m_p + 17);
            m_cur2 = m_map2.add(new K3f2c(m_str));
        } else {
            t.info(s_089bf988_b);
        }
    } else {
        t.info(s_089bf988_c);
        int z = ok;
        typedef void (*Vf)(char *, int *);
        char *sub = (char *)this + 20;
        (*(Vf *)(*(char **)sub + 44))(sub, &z);
    }
}

extern const char s08432eac_a[] __asm__("s_095160e4");
extern const char s08432eac_b[] __asm__("s_09516148");
extern const char *fn084297dc(int *) __asm__("FUN_084297dc");
extern int fn08430f14(char *, int, unsigned int) __asm__("FUN_08430f14");
extern int fn08430e54(char *) __asm__("FUN_08430e54");
extern int fn08432e44(char *, int) __asm__("FUN_08432e44");

extern "C" int FUN_08432eac(char *self, int a1, int *a2, unsigned int a3, const int s0)
{
    register int ret __asm__("r9") = 0;
    CHBTrace t(&ti08431fc4);
    t.info(s08432eac_a, a1, fn084297dc(a2), a3, s0);
    if (*a2 != 3) {
        if (*a2 != 2) {
            unsigned char i = 0;
            do {
                if (*a2 != 1 || a3 != i)
                    ret = fn08430f14(self, a1, i);
                i++;
            } while (i <= 9);
        } else {
            if (a3 <= 9) {
                ret = fn08430f14(self, a1, a3);
            } else {
                t.info(s08432eac_b, fn084297dc(a2), a3);
            }
        }
        if (s0) {
            if (ret)
                ret = fn08430e54(self);
        }
        if (ret) {
            if (*a2 != 2)
                fn08432e44(self, a1);
            fn084317c8(self);
        }
    } else {
        ret = 1;
    }
    return ret;
}

extern const CHBTraceInfo ti0860a3ac __asm__("d_09ce3138");
extern const char s0860a3ac[] __asm__("s_095a59c0");
extern void *fn08681224() __asm__("FUN_08681224");
extern int *fn0804d424() __asm__("FUN_0804d424");
extern void fn08527458(char *, void *) __asm__("FUN_08527458");
extern void *fn08676d34(void *) __asm__("FUN_08676d34");
extern void fn08641e40(void *) __asm__("FUN_08641e40");
extern void fn0869bba0(char *) __asm__("FUN_0869bba0");
extern void fn086752ec(void *, int) __asm__("FUN_086752ec");

struct S0a3ac {
    S0a3ac(int);
    ~S0a3ac();
    int m;
};

extern "C" void FUN_0860a3ac(char *self)
{
    CHBTrace t(&ti0860a3ac);
    void *mgr = fn08681224();
    {
        S0a3ac s(*fn0804d424());
        fn08527458(self + 0x268, &s);
    }
    int flag = 0;
    register int k0 __asm__("r0") = 0x3f4;
    char *p = *(char **)(self + k0);
    register int k __asm__("r0") = 0xcc;
    int v2 = *(int *)(p + k);
    k -= 60;
    if (*(int *)(p + k)) {
        if (v2 == 2)
            flag = 1;
    }
    t.info(s0860a3ac, flag);
    if (flag) {
        fn08641e40(fn08676d34(mgr));
        register int k2 __asm__("r0") = 0x748;
        *(int *)(self + k2) = 1;
    }
    fn0869bba0(self + 0x164);
    fn086752ec(mgr, 1);
}

extern const CHBTraceInfo ti086028bc __asm__("d_09ce2ecc");
extern const int g086028bc __asm__("d_09a31390");
extern const char s086028bc_1[] __asm__("s_095a0210");
extern const char s086028bc_2[] __asm__("s_095a0248");
extern const char s086028bc_3[] __asm__("s_095a0254");
extern const char s086028bc_4[] __asm__("s_095a0298");
extern const char s086028bc_5[] __asm__("s_095a02e8");
extern const char s086028bc_6[] __asm__("s_095a02f8");
extern const char s086028bc_7[] __asm__("s_095a0334");
extern const char s086028bc_8[] __asm__("s_095a0344");
extern const char s086028bc_9[] __asm__("s_095a0380");
extern const char s086028bc_10[] __asm__("s_095a0390");
extern const char s086028bc_11[] __asm__("s_095a03cc");
extern int fn0804b874(void *, const char *, void *) __asm__("FUN_0804b874");
extern int fn0804b60c(const char *, char *) __asm__("FUN_0804b60c");

struct S028bc {
    const void *p;
    S028bc() : p(&g086028bc) {}
    ~S028bc();
};

struct C086028bc {
    char pad0[0xac];
    unsigned short m_ac;
    unsigned short m_ae;
    unsigned short m_b0;
    unsigned short m_pad;
    int m_b4;
    int m_b8;
    int m_bc;
    int f(void *a, char *b) __asm__("FUN_086028bc");
};

int C086028bc::f(void *a, char *b)
{
    register int ret __asm__("r13") = 0;
    CHBTrace t(&ti086028bc);
    S028bc s;
    register int z __asm__("r0") = 0;
    char *val = (char *)z;
    __asm__("" : "+r"(z));
    m_b4 = z;
    m_b8 = z;
    m_bc = z;
    int bad = (a == 0) || (b == 0);
    if (bad) {
        t.error(s086028bc_1);
        return 0;
    }
    if (fn0804b874(a, s086028bc_2, &val)) {
        t.error(s086028bc_3);
    } else if (!val) {
        t.error(s086028bc_4);
    } else if (!fn0804b60c(s086028bc_5, val)) {
        m_b8 = 1;
        m_ae++;
        t.info(s086028bc_6, m_ae);
        typedef int (*Vf)(char *, unsigned short);
        ret = (*(Vf *)(*(char **)b + 40))(b, m_ae);
    } else if (!fn0804b60c(s086028bc_7, val)) {
        m_b4 = 1;
        m_ac++;
        t.info(s086028bc_8, m_ac);
        typedef int (*Vf)(char *, unsigned short);
        ret = (*(Vf *)(*(char **)b + 44))(b, m_ac);
    } else if (!fn0804b60c(s086028bc_9, val)) {
        m_bc = 1;
        m_b0++;
        t.info(s086028bc_10, m_b0);
        typedef int (*Vf)(char *, unsigned short);
        ret = (*(Vf *)(*(char **)b + 48))(b, m_b0);
    } else {
        t.info(s086028bc_11);
    }
    return ret;
}
