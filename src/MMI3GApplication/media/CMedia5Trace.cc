/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN3B40C1EPv=0x08777400 _ZN3B40C1Ei=0x08777400 _ZN3B40D1Ev=0x08776d68 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo t08775208 __asm__("d_09cf7cfc");
extern const char m08775208a[] __asm__("s_095e8e54");
extern const char m08775208b[] __asm__("s_095e8ed0");
extern const char m08775208c[] __asm__("s_095e8ef4");
int open0804cc5c(const char *path, int flags) __asm__("FUN_0804cc5c");
int close0804d12c(int fd) __asm__("FUN_0804d12c");

void f08775208() __asm__("FUN_08775208");
void f08775208()
{
    CHBTrace trace(&t08775208);
    trace.warning(m08775208a);
    int fd = open0804cc5c(m08775208b, 0x101);
    if (fd != -1)
        close0804d12c(fd);
    else
        trace.error(m08775208c);
}

extern const CHBTraceInfo t08775534 __asm__("d_09cf7da4");
extern const char m08775534[] __asm__("s_095e9048");

struct S08775534 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(int a);
};

void f08775534(char *self, const char *p) __asm__("FUN_08775534");
void f08775534(char *self, const char *p)
{
    CHBTrace trace(&t08775534);
    trace.info(m08775534, (unsigned char)*p);
    ((S08775534 *)(self + 0x290))->v6(*p & 3);
}

struct Tm4 {
    int v;
    void init(void *p) __asm__("FUN_08771b40");
};
void *g876f988(void *self, int a) __asm__("FUN_0876f988");
int h8771a9c(void *o, int n, int a, Tm4 *t) __asm__("FUN_08771a9c");

void f08771b50(int *self, int a) __asm__("FUN_08771b50");
void f08771b50(int *self, int a)
{
    Tm4 t;
    t.init((char *)self + 36);
    int n = *self;
    void *o = 0;
    if (n > 0)
        o = g876f988(self, 0);
    h8771a9c(o, n, a, &t);
}

void d80641d0(void *dst, const void *src) __asm__("FUN_080641d0");
struct Pr { int a, b; };

void *f087740e0(char *t, const char *o) __asm__("FUN_087740e0");
void *f087740e0(char *t, const char *o)
{
    *(Pr *)t = *(const Pr *)o;
    d80641d0(t + 8, o + 8);
    d80641d0(t + 12, o + 12);
    *(int *)(t + 16) = *(const int *)(o + 16);
    *(int *)(t + 20) = *(const int *)(o + 20);
    *(int *)(t + 24) = *(const int *)(o + 24);
    return t;
}

static inline const char *cs(const CHBString &s) { return *(const char *const *)&s + 17; }

extern const CHBTraceInfo t087749c4 __asm__("d_09cf7f0c");
extern const char m087749c4a[] __asm__("s_095e8bb0");
extern const char m087749c4b[] __asm__("s_095e8bdc");
extern const char *g09cf7fa0 __asm__("d_09cf7fa0");

void f087749c4(char *self) __asm__("FUN_087749c4");
void f087749c4(char *self)
{
    CHBTrace trace(&t087749c4);
    trace.info(m087749c4a);
    ((CHBString *)(self + 0x1a10))->format(m087749c4b, g09cf7fa0 + 17);
}

extern const CHBTraceInfo t087753f0 __asm__("d_09cf7ea0");
extern const char m087753f0a[] __asm__("s_095e8fbc");
extern const char m087753f0b[] __asm__("s_095e8fe8");
void g08775208(void *self) __asm__("FUN_08775208");
void h0845c00c(void *obj, const CHBString &s, int *r) __asm__("FUN_0845c00c");

void f087753f0(char *self) __asm__("FUN_087753f0");
void f087753f0(char *self)
{
    CHBTrace trace(&t087753f0);
    g08775208(self);
    CHBString s(m087753f0a);
    if (trace.isEnabled(64))
        trace.debug(m087753f0b, cs(s));
    int res = 0;
    h0845c00c(*(void **)(self + 0x330), s, &res);
}

struct O10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(int a, int b, int c, int d);
};

extern const CHBTraceInfo t08774488 __asm__("d_09cf7f78");
extern const char m08774488a[] __asm__("s_095e89f4");
extern const char m08774488b[] __asm__("s_095e8a20");

void f08774488(char *self, int a, int b, int c, int d) __asm__("FUN_08774488");
void f08774488(char *self, int a, int b, int c, int d)
{
    CHBTrace trace(&t08774488);
    trace.info(m08774488a);
    O10 *o = *(O10 **)(self + 0x18d4);
    if (o)
        o->v10(a, b, c, d);
    else
        trace.error(m08774488b);
}

extern const CHBTraceInfo t087747fc __asm__("d_09cf7f3c");
extern const char m087747fc[] __asm__("s_095e8b30");
void h087a4b98(void *p) __asm__("FUN_087a4b98");
void h0845c09c(void *p) __asm__("FUN_0845c09c");

void f087747fc(char *self) __asm__("FUN_087747fc");
void f087747fc(char *self)
{
    CHBTrace trace(&t087747fc);
    trace.info(m087747fc);
    h087a4b98(self + 0x1adc);
    *(long long *)(self + 0x1a7c + 8) = 0;
    h0845c09c(*(void **)(self + 0x330));
    *(long long *)(self + 0x19fc + 48) = 0;
}

extern const char s095e9750[] __asm__("s_095e9750");
void *h9190fa0(const char *s) __asm__("FUN_09190fa0");
void h9190fcc(void *o) __asm__("FUN_09190fcc");

extern const CHBTraceInfo t0877661c __asm__("d_09cf7e1c");
void h91910d8(void *o, int v) __asm__("FUN_091910d8");

int f0877661c(int flag) __asm__("FUN_0877661c");
int f0877661c(int flag)
{
    CHBTrace trace(&t0877661c);
    int v = flag != 0;
    void *o = h9190fa0(s095e9750);
    if (o) {
        h91910d8(o, v);
        h9190fcc(o);
    }
    return 0;
}

extern const CHBTraceInfo t0877675c __asm__("d_09cf7df8");
void h919117c(void *o, int v) __asm__("FUN_0919117c");

int f0877675c(int flag) __asm__("FUN_0877675c");
int f0877675c(int flag)
{
    CHBTrace trace(&t0877675c);
    int v = flag != 0;
    void *o = h9190fa0(s095e9750);
    if (o) {
        h919117c(o, v);
        h9190fcc(o);
    }
    return 0;
}

extern const CHBTraceInfo t08777470 __asm__("d_09cf7e04");
struct B40 {
    int w[10];
    B40(void *p);
    B40(int p);
    ~B40();
};
void h919181c(void *o, B40 *b) __asm__("FUN_0919181c");

int f08777470(void *self) __asm__("FUN_08777470");
int f08777470(void *self)
{
    CHBTrace trace(&t08777470);
    void *o = h9190fa0(s095e9750);
    if (o) {
        {
            B40 b(self);
            h919181c(o, &b);
        }
        h9190fcc(o);
    }
    return 0;
}

extern const CHBTraceInfo t0877f148 __asm__("d_09cf83e4");
extern const char m0877f148a[] __asm__("s_095eddd0");
extern const char m0877f148b[] __asm__("s_095ede08");
extern const char m0877f148c[] __asm__("s_095ede40");

void f0877f148(void *self, int a, int c) __asm__("FUN_0877f148");
void f0877f148(void *self, int a, int c)
{
    CHBTrace trace(&t0877f148);
    switch (a) {
    case 0x501:
        trace.info(m0877f148a, c);
        break;
    case 0x502:
        trace.info(m0877f148b, c);
        break;
    default:
        trace.info(m0877f148c);
        break;
    }
}

extern const CHBTraceInfo t0878052c __asm__("d_09cf860c");
extern const char g09cf8318[] __asm__("d_09cf8318");
extern const char g09cf8308[] __asm__("d_09cf8308");
extern const char s095ede6c[] __asm__("s_095ede6c");
void h807c07c(const char *a, const char *b, int *v) __asm__("FUN_0807c07c");
void *h918547c(const char *s) __asm__("FUN_0918547c");
void h9186128(void *o, B40 *b) __asm__("FUN_09186128");

int f0878052c() __asm__("FUN_0878052c");
int f0878052c()
{
    CHBTrace trace(&t0878052c);
    int v = 0;
    h807c07c(g09cf8318, g09cf8308, &v);
    void *o = h918547c(s095ede6c);
    if (o) {
        B40 b(v);
        h9186128(o, &b);
    }
    return 0;
}

extern const CHBTraceInfo t08784450 __asm__("d_09cf88b4");
extern const char m08784450[] __asm__("s_095f0588");
int h87ad808(void *self, const int *a, const int *c) __asm__("FUN_087ad808");

int f08784450(char *self, const int *a, const int *c) __asm__("FUN_08784450");
int f08784450(char *self, const int *a, const int *c)
{
    CHBTrace trace(&t08784450);
    trace.info(m08784450, *a, *c);
    int *f = (int *)(self + 0x5fc);
    if (f[4] == 1 && f[5] != 0) {
        f[4] = 0;
        f[5] = 0;
    }
    int r = h87ad808(self, a, c);
    return r;
}

extern const CHBTraceInfo t087848e8 __asm__("d_09cf877c");
int a80641d0(void *dst, const void *src) __asm__("FUN_080641d0");

void f087848e8(char *self, char *p) __asm__("FUN_087848e8");
void f087848e8(char *self, char *p)
{
    CHBTrace trace(&t087848e8);
    char *f = self + 0x43c;
    if (*(long long *)p == *(long long *)(f + 44))
        a80641d0(self + 0x4a4, p + 16);
}

extern const CHBTraceInfo t08790714 __asm__("d_09cf8bf8");
extern const char m08790714a[] __asm__("s_095f742c");
extern const char m08790714b[] __asm__("s_095f7458");
void h84590a8(int a, unsigned b, void *c) __asm__("FUN_084590a8");

void f08790714(char *self, const unsigned *p) __asm__("FUN_08790714");
void f08790714(char *self, const unsigned *p)
{
    CHBTrace trace(&t08790714);
    if (*p <= 8) {
        trace.info(m08790714a, *p);
        h84590a8(*(int *)(self + 16), *p, self + 0x80c);
    } else
        trace.warning(m08790714b);
}

struct O19 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19(int a);
};

extern const CHBTraceInfo t08790a58 __asm__("d_09cf8c64");
extern const char m08790a58a[] __asm__("s_095f7660");
extern const char m08790a58b[] __asm__("s_095f7688");
void h91832a8(void *o, unsigned code) __asm__("FUN_091832a8");

void f08790a58(char *self) __asm__("FUN_08790a58");
void f08790a58(char *self)
{
    CHBTrace trace(&t08790a58);
    char *s = *(char **)(self + 16);
    int state = *(int *)(s + 0x11c);
    int val = *(int *)(s + 0xe8);
    if (state == 2) {
        trace.info(m08790a58a, val);
        (*(O19 **)(self + 8))->v19(val);
    } else {
        trace.info(m08790a58b);
        h91832a8(*(void **)(self + 8), 0xc0000013);
    }
}

void c879078c(int *a, const int *s) __asm__("FUN_0879078c");
void h84590a8(int a, unsigned b, void *c) __asm__("FUN_084590a8");
void h91832a8(void *o, unsigned code) __asm__("FUN_091832a8");

extern const CHBTraceInfo t087907a8 __asm__("d_09cf8bbc");
extern const char m087907a8a[] __asm__("s_095f748c");
extern const char m087907a8b[] __asm__("s_095f74b8");

void f087907a8(char *self) __asm__("FUN_087907a8");
void f087907a8(char *self)
{
    CHBTrace trace(&t087907a8);
    char *o = *(char **)(self + 16);
    int state = *(int *)(o + 0x124);
    int tmp[2];
    c879078c(tmp, (int *)(o + 0xf0));
    if (state == 2) {
        trace.info(m087907a8a, tmp[0]);
        h84590a8(*(int *)(self + 16), tmp[0], self + 0x80c);
    } else
        trace.warning(m087907a8b);
}

struct O28 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28(int a);
};

extern const CHBTraceInfo t08790adc __asm__("d_09cf8c58");
extern const char m08790adca[] __asm__("s_095f76b8");
extern const char m08790adcb[] __asm__("s_095f76dc");

void f08790adc(char *self) __asm__("FUN_08790adc");
void f08790adc(char *self)
{
    CHBTrace trace(&t08790adc);
    char *o = *(char **)(self + 16);
    int state = *(int *)(o + 0x124);
    int tmp[2];
    c879078c(tmp, (int *)(o + 0xf0));
    if (state == 2) {
        trace.info(m08790adca, tmp[0]);
        (*(O28 **)(self + 8))->v28(tmp[0]);
    } else {
        trace.info(m08790adcb);
        h91832a8(*(void **)(self + 8), 0xc0000018);
    }
}

struct O14 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(int a);
};

struct St { char p[116]; int st; const int &state() const { return st; } };
void notice(CHBTrace &t, const char *fmt, ...) __asm__("FUN_08079ae4");

extern const CHBTraceInfo t08791484 __asm__("d_09cf8cac");
extern const char m08791484[] __asm__("s_095f7fb4");

void f08791484(char *self, int a) __asm__("FUN_08791484");
void f08791484(char *self, int a)
{
    CHBTrace trace(&t08791484);
    O14 *o = *(O14 **)(self + 8);
    if (((St *)o)->state() == 2)
        o->v14(a);
    else if (trace.isEnabled(32))
        notice(trace, m08791484, ((St *)*(char **)(self + 8))->state());
}
