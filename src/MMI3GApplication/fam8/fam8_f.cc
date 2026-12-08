/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN3R12D1Ev=0x08609ae0 */
#include "CHBString.h"
#include "CHBTrace.h"
struct R12 { int a[3]; ~R12(); };
extern const char s086549b0[] __asm__("s_095b2598");
void g086549b0(char *, const CHBString &, const CHBString &) __asm__("FUN_08632c64");
void f086549b0(char *self) __asm__("FUN_086549b0");
void f086549b0(char *self)
{
    char *o = *(char **)(self + 4) + 20;
    CHBString a(s086549b0);
    CHBString b(s086549b0);
    g086549b0(o, a, b);
}
extern const char s08654254[] __asm__("s_095b2524");
void g08654254(char *, const CHBString &, const CHBString &) __asm__("FUN_08632c64");
void f08654254(char *self) __asm__("FUN_08654254");
void f08654254(char *self)
{
    char *o = *(char **)(self + 4) + 20;
    CHBString a(s08654254);
    CHBString b(s08654254);
    g08654254(o, a, b);
}
extern const CHBTraceInfo ti085588c0 __asm__("d_09ce0238");
void g085588c0(char *, const CHBString &) __asm__("FUN_085273bc");
void f085588c0(char *self) __asm__("FUN_085588c0");
void f085588c0(char *self)
{
    CHBTrace t(&ti085588c0);
    char *o = self + 0x9c;
    CHBString s(*(const char **)(self + 0x10c));
    g085588c0(o, s);
}
extern const CHBTraceInfo ti085e3ba8 __asm__("d_09ce1e94");
extern const char s085e3ba8[] __asm__("s_09594430");
extern const char t085e3ba8[] __asm__("s_095941a0");
struct V085e3ba8 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(const CHBString &); };
void f085e3ba8(char *self) __asm__("FUN_085e3ba8");
void f085e3ba8(char *self)
{
    CHBTrace t(&ti085e3ba8);
    t.info(s085e3ba8);
    char *o = self + 0x128;
    char *vt = *(char **)o;
    CHBString s(t085e3ba8);
    (*(void (**)(char *, const CHBString &))(vt + 36))(o, s);
}
extern const CHBTraceInfo ti086f9518 __asm__("d_09cf5d30");
extern const char t086f9518[] __asm__("s_095d3160");
void g086f9518(const CHBString &, char *) __asm__("FUN_0806d688");
void f086f9518(char *self) __asm__("FUN_086f9518");
void f086f9518(char *self)
{
    CHBTrace t(&ti086f9518);
    CHBString s(t086f9518);
    g086f9518(s, self + 0x130);
}
extern const char s0869f0e0[] __asm__("s_095bf7f8");
extern CHBString gobj0869f0e0 __asm__("d_09ce4994");
void f0869f0e0(char *self, const CHBString &b) __asm__("FUN_0869f0e0");
void f0869f0e0(char *self, const CHBString &b)
{
    gobj0869f0e0.append(CHBString(s0869f0e0) + b);
}
const char * g1086d901c(int) __asm__("FUN_08609c86");
int g2086d901c(char *, const CHBString &) __asm__("FUN_080af8b8");
int f086d901c(char *self, int, int c) __asm__("FUN_086d901c");
int f086d901c(char *self, int, int c)
{
    char *o = self + 64;
    CHBString s(g1086d901c(c));
    return g2086d901c(o, s) != -1;
}
extern const char s086ea6b0[] __asm__("s_095ceca8");
void g086ea6b0(char *, char *, const CHBString &, int, int) __asm__("FUN_086ea680");
void f086ea6b0(char *self) __asm__("FUN_086ea6b0");
void f086ea6b0(char *self)
{
    char *o = self + 28;
    g086ea6b0(self, o, CHBString(s086ea6b0), 5000, -1);
}
extern const char s086ea75c[] __asm__("s_095ceccc");
void g086ea75c(char *, char *, const CHBString &, int, int) __asm__("FUN_086ea680");
void f086ea75c(char *self) __asm__("FUN_086ea75c");
void f086ea75c(char *self)
{
    char *o = self + 32;
    g086ea75c(self, o, CHBString(s086ea75c), 10000, -1);
}
extern const char s086ea7b0[] __asm__("s_095cece4");
void g086ea7b0(char *, char *, const CHBString &, int, int) __asm__("FUN_086ea680");
void f086ea7b0(char *self) __asm__("FUN_086ea7b0");
void f086ea7b0(char *self)
{
    char *o = self + 64;
    g086ea7b0(self, o, CHBString(s086ea7b0), 45000, -1);
}
extern const char s086ea704[] __asm__("s_095cecbc");
void g086ea704(char *, char *, const CHBString &, int, int) __asm__("FUN_086ea680");
void f086ea704(char *self, int a) __asm__("FUN_086ea704");
void f086ea704(char *self, int a)
{
    char *o = self + 24;
    g086ea704(self, o, CHBString(s086ea704), a, -1);
}
void g108623eb0(char *) __asm__("FUN_0862d92c");
R12 g208623eb0() __asm__("FUN_08623cd8");
const char * g308623eb0(R12 *) __asm__("FUN_08609c86");
void g408623eb0(char *, const CHBString &) __asm__("FUN_0862dd50");
void f08623eb0(char *self) __asm__("FUN_08623eb0");
void f08623eb0(char *self)
{
    char *o = self + 0x1f0;
    g108623eb0(o);
    R12 r = g208623eb0();
    CHBString s(g308623eb0(&r));
    g408623eb0(o, s);
}
int cnt086524b0(char *) __asm__("FUN_0860cfc8");
char * at086524b0(char *, int) __asm__("FUN_08652434");
int g086524b0(char *, char *, int) __asm__("FUN_086e36d8");
int f086524b0(char *self, char *a) __asm__("FUN_086524b0");
int f086524b0(char *self, char *a)
{
    char *l = self + 8;
    int n = cnt086524b0(l);
    for (int i = 0; i < n; i++)
        if (!g086524b0(at086524b0(l, i), a, 1))
            return 1;
    return 0;
}

const char *g1086997e0(int) __asm__("FUN_08609c86");
int g2086997e0(char *, const CHBString &) __asm__("FUN_0875fda0");
bool f086997e0(char *self, int a) __asm__("FUN_086997e0");
bool f086997e0(char *self, int a)
{
    char *o = *(char **)(self + 64 + 28) + 0x1634;
    int r;
    {
        CHBString s(g1086997e0(a));
        r = g2086997e0(o, s) ^ 1;
    }
    return r == 0;
}
