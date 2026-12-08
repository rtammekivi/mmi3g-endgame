/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti085612b0 __asm__("d_09ce0674");
extern const char s085612b0[] __asm__("s_0955e194");
void g085612b0(char *, short) __asm__("FUN_085605b8");
void f085612b0(char *self, short *a) __asm__("FUN_085612b0");
void f085612b0(char *self, short *a)
{
    CHBTrace t(&ti085612b0);
    t.info(s085612b0, *a);
    g085612b0(self + 0x290, *a);
}
extern const CHBTraceInfo ti085ac35c __asm__("d_09ce1630");
extern const char s085ac35c[] __asm__("s_0957b150");
void f085ac35c(char *self, int *a) __asm__("FUN_085ac35c");
void f085ac35c(char *self, int *a)
{
    CHBTrace t(&ti085ac35c);
    t.info(s085ac35c, *a);
    (*(void (**)(char *, int))(*(char **)(self + 48) + 36))(self + 48, *a);
}
extern const CHBTraceInfo ti0856c7dc __asm__("d_09ce0828");
extern const char s0856c7dc[] __asm__("s_095627cc");
void g0856c7dc(char *, int) __asm__("FUN_0856c790");
void f0856c7dc(char *self, int a) __asm__("FUN_0856c7dc");
void f0856c7dc(char *self, int a)
{
    CHBTrace t(&ti0856c7dc);
    t.info(s0856c7dc, a);
    if (*(int *)(self + 56))
        g0856c7dc(self, 1);
}
extern const CHBTraceInfo ti0856c8bc __asm__("d_09ce0870");
extern const char s0856c8bc[] __asm__("s_09562884");
void f0856c8bc(char *self, int *a) __asm__("FUN_0856c8bc");
void f0856c8bc(char *self, int *a)
{
    CHBTrace t(&ti0856c8bc);
    t.info(s0856c8bc, *a);
    if (!*(int *)(self + 56))
        g0856c7dc(self, 1);
}
extern const CHBTraceInfo ti085ff888 __asm__("d_09ce2bd8");
void g085ff888(char *, int) __asm__("FUN_085fe5d8");
void f085ff888(char *self, int *a) __asm__("FUN_085ff888");
void f085ff888(char *self, int *a)
{
    CHBTrace t(&ti085ff888);
    if (*a)
        g085ff888(self, 13);
    else
        g085ff888(self, 12);
}
extern const CHBTraceInfo ti085eeb60 __asm__("d_09ce2628");
int g085eeb60(char *, int) __asm__("FUN_085eeaf8");
int h085eeb60(int *) __asm__("FUN_085f03c8");
int f085eeb60(char *self, int a) __asm__("FUN_085eeb60");
int f085eeb60(char *self, int a)
{
    CHBTrace t(&ti085eeb60);
    int v = g085eeb60(self, a);
    return h085eeb60(&v);
}
extern const CHBTraceInfo ti085ff830 __asm__("d_09ce2be4");
void g085ff830(char *, int) __asm__("FUN_085fe620");
void f085ff830(char *self) __asm__("FUN_085ff830");
void f085ff830(char *self)
{
    CHBTrace t(&ti085ff830);
    *(int *)(self + 0x134) = 1;
    self[0x134 + 23] = 13;
    g085ff830(self, 2);
}
extern const CHBTraceInfo ti0856c3d8 __asm__("d_09ce081c");
int g0856c3d8(char *, int, int) __asm__("FUN_0856c064");
void f0856c3d8(char *self) __asm__("FUN_0856c3d8");
void f0856c3d8(char *self)
{
    CHBTrace t(&ti0856c3d8);
    *(int *)(self + 56) = 1;
    if (*(int *)(self + 52) == 1) {
        char *p = *(char **)(self + 20) + 116;
        g0856c3d8(self, *(int *)p, 1);
    }
}
extern const CHBTraceInfo ti085fe668 __asm__("d_09ce2bb4");
extern const char s085fe668[] __asm__("s_0959cdcc");
char *g085fe668() __asm__("FUN_090287f8");
int h085fe668(char *) __asm__("FUN_09028860");
void f085fe668() __asm__("FUN_085fe668");
void f085fe668()
{
    CHBTrace t(&ti085fe668);
    char *p = g085fe668();
    h085fe668(p);
    t.info(s085fe668, p);
}
extern const CHBTraceInfo ti0854bd28 __asm__("d_09cdff00");
extern const char s0854bd28[] __asm__("s_0955735c");
void f0854bd28(char *self) __asm__("FUN_0854bd28");
void f0854bd28(char *self)
{
    CHBTrace t(&ti0854bd28);
    *(int *)(self + 12) = 0;
    if (*(int *)(self + 4) == 1) {
        *(int *)(self + 4) = 0;
        t.warning(s0854bd28, (unsigned char)self[0x1b4]);
    }
}
extern const CHBTraceInfo ti0854feec __asm__("d_09cdff68");
extern const char s0854feec[] __asm__("s_095597bc");
void f0854feec(char *self) __asm__("FUN_0854feec");
void f0854feec(char *self)
{
    CHBTrace t(&ti0854feec);
    char *p = *(char **)(self + 12);
    if (!p)
        t.warning(s0854feec);
    else
        (*(void (**)(char *))(*(char **)p + 48))(p);
}
extern const CHBTraceInfo ti0855099c __asm__("d_09cdff90");
extern const char s0855099c[] __asm__("s_09559f4c");
void f0855099c(char *self) __asm__("FUN_0855099c");
void f0855099c(char *self)
{
    CHBTrace t(&ti0855099c);
    char *p = *(char **)(self + 12);
    if (!p)
        t.warning(s0855099c);
    else
        (*(void (**)(char *))(*(char **)p + 48))(p);
}
extern const CHBTraceInfo ti08561fb4 __asm__("d_09ce0500");
extern const char s08561fb4[] __asm__("s_0955ea70");
void g08561fb4(char *, unsigned char, int) __asm__("FUN_085602e0");
void f08561fb4(char *self) __asm__("FUN_08561fb4");
void f08561fb4(char *self)
{
    CHBTrace t(&ti08561fb4);
    t.info(s08561fb4);
    g08561fb4(self + 0x290, *(int *)(self + 0x6fc), 0);
}
extern const CHBTraceInfo ti085ac714 __asm__("d_09ce15f4");
extern const char s085ac714[] __asm__("s_0957b340");
void g085ac714(char *, int) __asm__("FUN_080ef9e4");
void f085ac714(char *self, int a) __asm__("FUN_085ac714");
void f085ac714(char *self, int a)
{
    CHBTrace t(&ti085ac714);
    t.info(s085ac714);
    g085ac714(self + 0x3d4, a);
}
extern const char s085ac780[] __asm__("s_0957b384");
void f085ac780(char *self) __asm__("FUN_085ac780");
void f085ac780(char *self)
{
    CHBTrace t(&ti085ac714);
    t.info(s085ac780);
    char *vt = *(char **)self + 124;
    int v = 1;
    (*(void (**)(char *, int *))(vt + 48))(self, &v);
}
extern const CHBTraceInfo ti085ead14 __asm__("d_09ce2484");
void g085ead14(char *, int, int, int *) __asm__("FUN_085eacf4");
void f085ead14(char *self, int a, int b) __asm__("FUN_085ead14");
void f085ead14(char *self, int a, int b)
{
    CHBTrace t(&ti085ead14);
    int v = 1;
    g085ead14(self, a, b, &v);
}
