/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void ctor08078040(int *l, int v) __asm__("FUN_08078040");
void use085273bc(char *a, int *l) __asm__("FUN_085273bc");
void dtor08077774(int *l) __asm__("FUN_08077774");
void f08605ccc(char *self) __asm__("FUN_08605ccc");

void f08605ccc(char *self)
{
    int l;
    char *q = self + 0x9c;
    ctor08078040(&l, *(int *)(self + 0x11c));
    use085273bc(q, &l);
    dtor08077774(&l);
}

extern const CHBTraceInfo ti0860a938 __asm__("d_09ce3138");
void a086306c8(char *a) __asm__("FUN_086306c8");
void b0863a984(char *a, char *b) __asm__("FUN_0863a984");
void f0860a938(char *self) __asm__("FUN_0860a938");

void f0860a938(char *self)
{
    CHBTrace trace(&ti0860a938);
    a086306c8(self + 40);
    b0863a984(*(char **)(self + 0x720), self + 0x724);
}

int a086a5950(char *a) __asm__("FUN_086a5950");
int b0860b934(char *a) __asm__("FUN_0860b934");
struct S0860b998 {
    char m_pad[0x608];
    char m_608;
};
int f0860b998(S0860b998 *self) __asm__("FUN_0860b998");

int f0860b998(S0860b998 *self)
{
    int r = 0;
    if (self->m_608 == 2) {
        if (a086a5950((char *)self + 0x468) == 2) {
            if (b0860b934((char *)self))
                r = 1;
        }
    }
    return r;
}

void delArr0807e79c(char *p) __asm__("FUN_0807e79c");
void del0807e414(char *p) __asm__("FUN_0807e414");
struct S0860cae4 {
    char *m_0;
    char *m_4;
};
void f0860cae4(S0860cae4 *s) __asm__("FUN_0860cae4");

void f0860cae4(S0860cae4 *s)
{
    char *n = s->m_4;
    char *p = s->m_0;
    if (n) {
        if (p) {
            delArr0807e79c(p);
            s->m_0 = 0;
        }
    } else {
        if (p) {
            del0807e414(p);
            s->m_0 = n;
        }
    }
}

int a0860e960(char *a) __asm__("FUN_0860e960");
void b08631078(char *a, int b) __asm__("FUN_08631078");
extern int flag0860e99c __asm__("d_09a38424");
void f0860e99c(char *self, int a) __asm__("FUN_0860e99c");

void f0860e99c(char *self, int a)
{
    char *s = self + 40;
    flag0860e99c = a0860e960(s + 0x90) ^ 1;
    b08631078(s, a);
}

int cmp0804b44c(const void *a, const void *b, int n) __asm__("FUN_0804b44c");
int f08609a84(const int *a, const int *b, int n) __asm__("FUN_08609a84");

int f08609a84(const int *a, const int *b, int n)
{
    int r = a == b;
    if (!r) {
        int ok = (a != 0) & (b != 0);
        if (ok) {
            if (n >= 0) {
                r = 1;
                if (n > 0)
                    r = cmp0804b44c(a, b, n * 4) == 0;
            }
        }
    }
    return r;
}

int base0806d7e8(char *a, char *b) __asm__("FUN_0806d7e8");
int eq0881d7d04(char *a, char *b) __asm__("FUN_081d7d04");
int f08607cc4(char *a, char *b) __asm__("FUN_08607cc4");

int f08607cc4(char *a, char *b)
{
    int r = 1;
    if (a != b) {
        r = base0806d7e8(a, b);
        if (r) {
            r = eq0881d7d04(a + 4, b + 4);
            if (r)
                r = eq0881d7d04(a + 20, b + 20);
        }
    }
    return r;
}

int base080641d0(char *a, char *b) __asm__("FUN_080641d0");
void assign080b1208(char *a, char *b) __asm__("FUN_080b1208");
char *f08607d54(char *a, char *b) __asm__("FUN_08607d54");

char *f08607d54(char *a, char *b)
{
    if (b != a) {
        base080641d0(a, b);
        assign080b1208(a + 4, b + 4);
        assign080b1208(a + 20, b + 20);
    }
    return a;
}

struct L0860b934 {
    char m_a[200];
    char m_b[12];
};
void a086e6200(L0860b934 *l) __asm__("FUN_086e6200");
void b08609af8(char *l, const char *s) __asm__("FUN_08609af8");
int c086e732c(L0860b934 *l, char *b, int z) __asm__("FUN_086e732c");
void d08609ae0(char *l) __asm__("FUN_08609ae0");
void e086e6554(L0860b934 *l) __asm__("FUN_086e6554");
extern const char s0860b934[] __asm__("s_095a5b9c");
int f0860b934(char *self) __asm__("FUN_0860b934");

int f0860b934(char *self)
{
    L0860b934 l;
    a086e6200(&l);
    b08609af8(l.m_b, s0860b934);
    int r = c086e732c(&l, l.m_b, 0);
    d08609ae0(l.m_b);
    e086e6554(&l);
    return r;
}

extern const CHBTraceInfo ti08605d1c __asm__("d_09ce3044");
extern const char fmt08605d1c[] __asm__("s_095a3564");
extern const char err08605d1c[] __asm__("s_095a35b0");
void f08605d1c(char *self, char **ev, int *st) __asm__("FUN_08605d1c");

void f08605d1c(char *self, char **ev, int *st)
{
    CHBTrace trace(&ti08605d1c);
    int v = *st;
    if (v == 2) {
        if (trace.isEnabled(64)) {
            char *e = *ev;
            trace.debug(fmt08605d1c, e + 17, *(int *)(e + 12));
        }
    } else {
        trace.error(err08605d1c, v);
    }
}

extern const CHBTraceInfo ti08606000 __asm__("d_09ce3068");
extern const char fmt08606000[] __asm__("s_095a36b0");
extern const char err08606000[] __asm__("s_095a3704");
void a0807a1cc(char *m) __asm__("FUN_0807a1cc");
int b0805e9f6(char *m, int *a) __asm__("FUN_0805e9f6");
void c08605e08(char *m) __asm__("FUN_08605e08");
void f08606000(char *self, int *a, int *st) __asm__("FUN_08606000");

void f08606000(char *self, int *a, int *st)
{
    CHBTrace trace(&ti08606000);
    int v = *st;
    if (v == 2) {
        trace.info(fmt08606000, *a);
        char *m = self + 0x164;
        a0807a1cc(m);
        b0805e9f6(m + 4, a);
        c08605e08(m);
    } else {
        trace.error(err08606000, v);
    }
}

int *a0804d424() __asm__("FUN_0804d424");
void f0860a4a4(char *self) __asm__("FUN_0860a4a4");

void f0860a4a4(char *self)
{
    CHBTrace trace(&ti0860a938);
    int l;
    int *lp = &l;
    ctor08078040(lp, *a0804d424());
    use085273bc(self + 0x268, lp);
    dtor08077774(lp);
}

extern const CHBTraceInfo ti08605b10 __asm__("d_09ce30a4");
extern const char fmt08605b10[] __asm__("s_095a34c0");
extern const char wrn08605b10[] __asm__("s_095a350c");
void use08527458(char *a, int *l) __asm__("FUN_08527458");
void f08605b10(char *self, char *x) __asm__("FUN_08605b10");

void f08605b10(char *self, char *x)
{
    CHBTrace trace(&ti08605b10);
    if (*(int *)(x + 28) == (int)0x80000000) {
        trace.info(fmt08605b10);
        int l;
        int *lp = &l;
        char *q = self + 0x9c;
        ctor08078040(lp, *(int *)(self + 0x11c));
        use08527458(q, lp);
        dtor08077774(lp);
    } else {
        trace.warning(wrn08605b10);
    }
}
