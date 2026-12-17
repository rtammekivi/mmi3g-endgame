/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN5V4a54C1Ev=0x0807dd08 _ZN5V4a54C1ERKS_=0x0807d454 _ZN5V4a54D1Ev=0x0807d524 _ZN5S4798D1Ev=0x0807d524 _ZN7Str4798D1Ev=0x08077774 d095d00a1=0x095d00a1 d09cf59cc=0x09cf59cc _ZN5V6650C1Ev=0x0807dd08 _ZN5V6650D1Ev=0x0807d524 _ZN5V6650aSERKS_=0x0807d6b4 _Znwj=0x0807e738 _ZN5E6650C1Ev=0x089ba6b0 */
#pragma interface
#include "CHBTrace.h"

void *operator new(unsigned int) throw();

extern const CHBTraceInfo ti08434a54 __asm__("d_09cdbf9c");
extern const char s08434a54_def[] __asm__("s_09516c20");
extern const char s08434a54_0[] __asm__("s_09516c44");
extern const char s08434a54_1[] __asm__("s_09516c50");
extern const char s08434a54_info[] __asm__("s_09516c5c");
extern const char s08434a54_err1[] __asm__("s_09516ca0");
extern const char s08434a54_err2[] __asm__("s_09516ce0");

struct V4a54 {
    int m[6];
    V4a54();
    V4a54(const V4a54 &);
    ~V4a54();
};
extern int fn084331a2(int *, int) __asm__("FUN_084331a2");
extern int fn0842e818(void *, unsigned char, unsigned char, const int &, V4a54) __asm__("FUN_0842e818");
extern int fn084331e0(void *) __asm__("FUN_084331e0");
extern void fn08434618(void *, const int &) __asm__("FUN_08434618");

static inline const char *nm4a54(int v)
{
    const char *s = s08434a54_def;
    switch (v) {
    case 0:
        s = s08434a54_0;
        break;
    case 1:
        s = s08434a54_1;
        break;
    }
    return s;
}

struct C08434a54 {
    void *m_0;
    unsigned char m_4;
    unsigned char m_5;
    void f(int a) __asm__("FUN_08434a54");
};

void C08434a54::f(int a)
{
    CHBTrace t(&ti08434a54);
    if (m_0) {
        V4a54 v;
        fn084331a2(&v.m[1], a);
        if (fn0842e818(m_0, m_4, m_5, 4, v)) {
            t.info(s08434a54_info, m_4, m_5, nm4a54(fn084331e0(this)));
            fn08434618(this, 4);
        } else {
            t.error(s08434a54_err1, m_4, m_5, nm4a54(fn084331e0(this)));
        }
    } else {
        t.error(s08434a54_err2);
    }
}

extern const CHBTraceInfo ti08424798 __asm__("d_09cdb69c");
extern const char s08424798_1[] __asm__("s_0950f1c8");
extern const char s08424798_2[] __asm__("s_0950f200");
extern const char s08424798_3[] __asm__("s_0950f23c");
extern const char s08424798_4[] __asm__("s_0950f274");

struct S4798 {
    int m[6];
    ~S4798();
};
struct Str4798 {
    char *p;
    ~Str4798();
};

extern void *fn0850a1b4(void *) __asm__("FUN_0850a1b4");
extern void *fn0850a0f4(void *) __asm__("FUN_0850a0f4");
extern void *fn0850a0dc(void *) __asm__("FUN_0850a0dc");
extern void *fn0850a0c4(void *) __asm__("FUN_0850a0c4");
extern int fn080b40c0(void *) __asm__("FUN_080b40c0");
extern S4798 fn08409f6c(void *) __asm__("FUN_08409f6c");
extern S4798 fn08409f90(void *) __asm__("FUN_08409f90");
extern int fn0840b610(void *, int, const S4798 &) __asm__("FUN_0840b610");
extern Str4798 fn08f7dc20(int) __asm__("FUN_08f7dc20");
struct M10_4798 {
    void c024(const int &) __asm__("FUN_0841c024");
    void fa70(const int &) __asm__("FUN_0841fa70");
};
extern void fn0840b6a4(void *, void *) __asm__("FUN_0840b6a4");

struct C08424798 {
    char pad[16];
    M10_4798 *m_10;
    void *m_14;
    void f(char *a) __asm__("FUN_08424798");
};

static inline void setC08(C08424798 *self, int x, const S4798 &s)
{
    int r = fn0840b610(self, x, s);
    self->m_10->c024(r);
}

void C08424798::f(char *a)
{
    CHBTrace t(&ti08424798);
    switch (*(unsigned short *)(a + 26)) {
    case 0xf00:
        t.error(s08424798_1, fn08f7dc20(fn0840b610(this, fn080b40c0(fn0850a1b4(m_14)), fn08409f6c(fn0850a1b4(m_14)))).p + 17);
        break;
    case 0xc20:
        t.error(s08424798_2, fn08f7dc20(fn0840b610(this, fn080b40c0(fn0850a0f4(m_14)), fn08409f6c(fn0850a0f4(m_14)))).p + 17);
        break;
    case 0xc08:
        t.error(s08424798_3, fn08f7dc20(fn0840b610(this, (unsigned char)fn080b40c0(fn0850a0dc(m_14)), fn08409f90(fn0850a0dc(m_14)))).p + 17);
        setC08(this, (unsigned char)fn080b40c0(fn0850a0dc(m_14)), fn08409f90(fn0850a0dc(m_14)));
        break;
    case 0xc02:
        t.error(s08424798_4, fn08f7dc20(fn0840b610(this, (unsigned char)fn080b40c0(fn0850a0c4(m_14)), fn08409f90(fn0850a0c4(m_14)))).p + 17);
        m_10->fa70(8);
        break;
    default:
        fn0840b6a4(this, a);
        break;
    }
}

extern const CHBTraceInfo ti084271bc __asm__("d_09cdb948");
extern const char s084271bc[] __asm__("s_095106ac");
extern const unsigned char d095d00a1;
struct E71bc {
    int key;
    char f[12];
};
extern E71bc d09cf59cc[];
extern int fn08426b00(int *) __asm__("FUN_08426b00");

extern "C" int FUN_084271bc(int *key, int idx)
{
    CHBTrace t(&ti084271bc);
    int nm = fn08426b00(key);
    t.info(s084271bc, nm, idx);
    bool found = false;
    for (unsigned char i = 0; i < d095d00a1 && !found; i++) {
        if (d09cf59cc[i].key == *key && d09cf59cc[i].f[idx])
            found = true;
    }
    return found;
}

extern const CHBTraceInfo ti084381d4 __asm__("d_09cdc23c");
extern const char s084381d4[] __asm__("s_09518610");
struct E81d4 {
    unsigned short a;
    unsigned short b;
    int *p;
};
extern E81d4 *fn084381c0(void *, int) __asm__("FUN_084381c0");

extern "C" int FUN_084381d4(char *self, unsigned short *arg)
{
    register int found __asm__("r8") = 0;
    register int i __asm__("r11") = 0;
    CHBTrace t(&ti084381d4);
    register int *lp0 __asm__("r1") = (int *)(self + 0x188);
    int *lp = lp0;
    if (found < *lp0) {
        do {
            if (*arg == fn084381c0(lp, i)->a) {
                if (!*fn084381c0(lp, i)->p) {
                    unsigned short a = fn084381c0(lp, i)->a;
                    unsigned short b = fn084381c0(lp, i)->b;
                    int c = *fn084381c0(lp, i)->p;
                    t.info(s084381d4, a, b, c);
                    found = 1;
                }
            }
            i++;
            lp = (int *)(self + 0x188);
            __asm__("" : "+r"(lp));
            if (i >= *lp)
                break;
        } while (!found);
    }
    return found;
}

extern const CHBTraceInfo ti089bc650 __asm__("d_09d08ab8");
extern const char s089bc650_1[] __asm__("s_0971afec");
extern const char s089bc650_2[] __asm__("s_0971b03c");
extern const char s089bc650_3[] __asm__("s_0971b074");

struct VSub6650 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int v5(void *, unsigned int);
};
struct V6650 {
    int m_0;
    VSub6650 m_4;
    int m[4];
    V6650();
    ~V6650();
    V6650 &operator=(const V6650 &);
};
struct E6650 {
    int m_0;
    int m_4;
    V6650 m_8;
    E6650();
};
struct Src6650 {
    void **m_0;
};
extern unsigned int fn08c7aa4c(Src6650 *) __asm__("FUN_08c7aa4c");
extern void fn089bac04(void *, int *, int *, V6650 *) __asm__("FUN_089bac04");
extern void fn089baad8(void *, int *, const int &) __asm__("FUN_089baad8");
extern void fn089bc628(void *, E6650 **) __asm__("FUN_089bc628");

extern "C" void FUN_089bc650(char *self, int *key, int *p2, Src6650 *src)
{
    CHBTrace t(&ti089bc650);
    V6650 val;
    unsigned int len = fn08c7aa4c(src);
    if (len) {
        if ((len % 3) == 0) {
            void *buf = src->m_0[2];
            VSub6650 *sub = &val.m_4;
            sub->v5(buf, len);
        } else {
            t.error(s089bc650_1);
        }
    }
    register int k __asm__("r0") = 0x80;
    if (*(int *)(self + k) == 1) {
        fn089bac04(self, key, p2, &val);
    } else {
        t.info(s089bc650_2, *key);
        int *list = (int *)(self + 0x23fc);
        if (*list > 24) {
            t.error(s089bc650_3, 25);
            fn089baad8(self, key, 4);
            return;
        }
        E6650 *e = new E6650();
        e->m_0 = *key;
        e->m_4 = *p2;
        e->m_8 = val;
        fn089bc628(list, &e);
    }
}
