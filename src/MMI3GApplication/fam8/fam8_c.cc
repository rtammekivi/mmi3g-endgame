/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN3T32D1Ev=0x08f51538 _ZN2RaC1EPKv=0x0855d078 _ZN2RbC1EPKv=0x08d65b88 _ZN2RcC1EPKv=0x08609b84 */
#include "CHBTrace.h"
void *opnew(unsigned) __asm__("FUN_0807e738");
struct T32 { int a[8]; ~T32(); };
struct Ra { Ra(const void *); ~Ra(); int m_; };
struct Rb { Rb(const void *); ~Rb(); int m_; };
struct Rc { Rc(const void *); ~Rc(); int m_; };
struct R5 { int a[4]; };
int * g108519b58() __asm__("FUN_085165c8");
int g208519b58(int *) __asm__("FUN_08516618");
int f08519b58(void) __asm__("FUN_08519b58");
int f08519b58(void)
{
    return g208519b58(g108519b58()) == 2;
}
void g10851d4d8(char *) __asm__("FUN_0851d47c");
void g20851d4d8(char *) __asm__("FUN_085191dc");
void g30851d4d8(char *) __asm__("FUN_0851923c");
void g40851d4d8(char *) __asm__("FUN_0851b124");
void f0851d4d8(char *s) __asm__("FUN_0851d4d8");
void f0851d4d8(char *s)
{
    g10851d4d8(s);
    g20851d4d8(s + 28);
    g30851d4d8(s + 28);
    g40851d4d8(s);
}
struct O08541528 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual T32 get(); };
void f08541528(char *s) __asm__("FUN_08541528");
void f08541528(char *s)
{
    T32 t = (*(O08541528 **)(s + 124))->get();
}
struct O08541428 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual T32 get(); };
struct P08541428 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void h(const T32 &); };
void f08541428(char *s) __asm__("FUN_08541428");
void f08541428(char *s)
{
    T32 t = (*(O08541428 **)(s + 124))->get();
    ((P08541428 *)s)->h(t);
}
extern const CHBTraceInfo ti0854fe9c __asm__("d_09cdff68");
void f0854fe9c(char *s, int b) __asm__("FUN_0854fe9c");
void f0854fe9c(char *s, int b)
{
    CHBTrace t(&ti0854fe9c);
    *(int *)(s + 12) = b;
}
extern const CHBTraceInfo ti0854a178 __asm__("d_09cdfe90");
void g10854a178(char *, int) __asm__("FUN_0854a0f4");
void g20854a178(char *) __asm__("FUN_08547f60");
void f0854a178(char *s, int b) __asm__("FUN_0854a178");
void f0854a178(char *s, int b)
{
    CHBTrace t(&ti0854a178);
    g10854a178(s, b);
    g20854a178(s);
}
extern const CHBTraceInfo ti08570ea0 __asm__("d_09ce09a8");
void g08570ea0(char *, int) __asm__("FUN_08585a58");
void f08570ea0(char *s, int b) __asm__("FUN_08570ea0");
void f08570ea0(char *s, int b)
{
    CHBTrace t(&ti08570ea0);
    g08570ea0(s + 0x930, b);
}
void g1085749c8(char *, int) __asm__("FUN_08574968");
void g2085749c8(char *, char *) __asm__("FUN_0858e6d4");
void g3085749c8(char *) __asm__("FUN_085741c4");
void f085749c8(char *s, int a) __asm__("FUN_085749c8");
void f085749c8(char *s, int a)
{
    char t[48];
    g1085749c8(t, a + 20);
    g2085749c8(s + 0x1340, t);
    g3085749c8(t);
}
int g08574314(int *, int) __asm__("FUN_080c0d7c");
int f08574314(int *s, int a) __asm__("FUN_08574314");
int f08574314(int *s, int a)
{
    if (a >= *s)
        return 0;
    return g08574314(s, a);
}
void g08557d38(void *, int, int) __asm__("FUN_08d20960");
void * f08557d38(int, int a) __asm__("FUN_08557d38");
void * f08557d38(int, int a)
{
    void *p = opnew(0xb0);
    if (p)
        g08557d38(p, a, 0xc8);
    return p;
}
void g0856f168(void *, int, int, int) __asm__("FUN_0856ef08");
char * f0856f168(int, int a) __asm__("FUN_0856f168");
char * f0856f168(int, int a)
{
    char *p = (char *)opnew(68);
    if (!p)
        return 0;
    g0856f168(p, a, 0, 0);
    return p + 8;
}
extern void *inst085165c8 __asm__("d_09a3798c");
void g085165c8(void *) __asm__("FUN_085165b4");
void * f085165c8(void) __asm__("FUN_085165c8");
void * f085165c8(void)
{
    if (!inst085165c8) {
        void *p = opnew(4);
        if (p)
            g085165c8(p);
        inst085165c8 = p;
    }
    return inst085165c8;
}
extern void *inst0855b984 __asm__("d_09a37a60");
void g0855b984(void *) __asm__("FUN_0855ad70");
void * f0855b984(void) __asm__("FUN_0855b984");
void * f0855b984(void)
{
    if (!inst0855b984) {
        void *p = opnew(24);
        if (p)
            g0855b984(p);
        inst0855b984 = p;
    }
    return inst0855b984;
}
int * g0085569f4() __asm__("FUN_08681224");
R5 g1085569f4(int *) __asm__("FUN_0867b730");
R5 f085569f4(void) __asm__("FUN_085569f4");
R5 f085569f4(void)
{
    return g1085569f4(g0085569f4());
}
Ra f0856a310(char *s) __asm__("FUN_0856a310");
Ra f0856a310(char *s)
{
    return Ra(s + 208);
}
Rb f0856cbf4(char *s) __asm__("FUN_0856cbf4");
Rb f0856cbf4(char *s)
{
    return Rb(s + 168);
}
Rc f0868d2d0(char *s) __asm__("FUN_0868d2d0");
Rc f0868d2d0(char *s)
{
    return Rc(s + 200);
}
extern char vt0856f578[] __asm__("d_09563944");
void g0856f578(int *) __asm__("FUN_08150df8");
void f0856f578(int *s) __asm__("FUN_0856f578");
void f0856f578(int *s)
{
    s[0] = (int)vt0856f578;
    s[2] = (int)vt0856f578 + 48;
    s[3] = (int)vt0856f578 + 76;
    g0856f578(s);
}
extern char vt0856f2f8[] __asm__("d_09563874");
void g0856f2f8(int *) __asm__("FUN_08145098");
void f0856f2f8(int *s) __asm__("FUN_0856f2f8");
void f0856f2f8(int *s)
{
    s[0] = (int)vt0856f2f8;
    s[2] = (int)vt0856f2f8 + 76;
    s[3] = (int)vt0856f2f8 + 104;
    s[7] = (int)vt0856f2f8 + 124;
    g0856f2f8(s);
}
extern char va0856f6f8[] __asm__("d_09563bc0");
extern char vb0856f6f8[] __asm__("d_09563c5c");
extern char vc0856f6f8[] __asm__("d_09563cb4");
void g0856f6f8(int *) __asm__("FUN_08140008");
void f0856f6f8(int *s) __asm__("FUN_0856f6f8");
void f0856f6f8(int *s)
{
    s[0] = (int)va0856f6f8;
    s[2] = (int)vb0856f6f8;
    s[3] = (int)vc0856f6f8;
    g0856f6f8(s);
}
