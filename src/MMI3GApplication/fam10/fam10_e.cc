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
extern const CHBTraceInfo ti085ff714 __asm__("d_09ce2c14");
extern const char s085ff714[] __asm__("s_0959d960");
void f085ff714(char *self, int *a) __asm__("FUN_085ff714");
void f085ff714(char *self, int *a)
{
    CHBTrace t(&ti085ff714);
    t.info(s085ff714, *a);
    (*(void (**)(char *, int))(*(char **)(self + 20) + 64))(self + 20, *a);
}
extern const CHBTraceInfo ti08561524 __asm__("d_09ce0608");
extern const char s08561524[] __asm__("s_0955e394");
void g08561524(char *) __asm__("FUN_08094a38");
void h08561524(int) __asm__("FUN_08d2b060");
void f08561524(char *self) __asm__("FUN_08561524");
void f08561524(char *self)
{
    CHBTrace t(&ti08561524);
    t.info(s08561524);
    g08561524(self + 0x710);
    *(short *)(self + 0x752) = 0;
    h08561524(*(int *)(self + 0x2f0));
}
extern const CHBTraceInfo ti08523db4 __asm__("d_09cdf5e4");
extern const char s08523db4[] __asm__("s_0954ed6c");
void g08523db4(char *, char *) __asm__("FUN_08523c2c");
void f08523db4(char *self, char *a) __asm__("FUN_08523db4");
void f08523db4(char *self, char *a)
{
    CHBTrace t(&ti08523db4);
    g08523db4(self, a);
    if (*(int *)(a + 28) == 1 && *(int *)(a + 24) == 0x205)
        t.warning(s08523db4);
}
extern const CHBTraceInfo ti08561c98 __asm__("d_09ce0554");
extern const char s08561c98[] __asm__("s_0955e828");
void g08561c98(char *) __asm__("FUN_0856c3d8");
void f08561c98(char *self) __asm__("FUN_08561c98");
void f08561c98(char *self)
{
    CHBTrace t(&ti08561c98);
    if (t.isEnabled(64))
        t.debug(s08561c98, *(int *)(self + 0x77c));
    g08561c98(self + 0x2f4);
}
extern const CHBTraceInfo ti0856437c __asm__("d_09ce0650");
extern const char s0856437c[] __asm__("s_0955f344");
void g0856437c(char *, int *, unsigned char *) __asm__("FUN_08564154");
void f0856437c(char *self, int *a, unsigned char *b) __asm__("FUN_0856437c");
void f0856437c(char *self, int *a, unsigned char *b)
{
    CHBTrace t(&ti0856437c);
    t.info(s0856437c, *a, *b);
    g0856437c(self, a, b);
}
extern const CHBTraceInfo ti0859c45c __asm__("d_09ce13f0");
extern const char s0859c45c[] __asm__("s_095766ac");
void f0859c45c(char *self, int *a) __asm__("FUN_0859c45c");
void f0859c45c(char *self, int *a)
{
    CHBTrace t(&ti0859c45c);
    if (t.isEnabled(64))
        t.debug(s0859c45c, *a);
    *(int *)(*(char **)(self + 16) + 124 + 8) = *a;
}
extern const CHBTraceInfo ti085fefdc __asm__("d_09ce2ca4");
extern const char s085fefdc[] __asm__("s_0959d578");
void g085fefdc(char *, int) __asm__("FUN_085fdd98");
void h085fefdc(unsigned char, int, int) __asm__("FUN_090278a4");
void f085fefdc(char *self) __asm__("FUN_085fefdc");
void f085fefdc(char *self)
{
    CHBTrace t(&ti085fefdc);
    t.info(s085fefdc);
    g085fefdc(self, 0);
    h085fefdc(self[0x147], 0, 0);
    *(int *)(self + 0x130) = 0;
}
extern const CHBTraceInfo ti08550338 __asm__("d_09cdff7c");
extern const char s08550338[] __asm__("s_09559994");
int g08550338(int, int) __asm__("FUN_085475a4");
void h08550338(int, char *) __asm__("FUN_0854a1c8");
void f08550338(char *self, char *a) __asm__("FUN_08550338");
void f08550338(char *self, char *a)
{
    CHBTrace t(&ti08550338);
    if (!g08550338(*(int *)(self + 8), 17))
        t.warning(s08550338);
    else
        h08550338(*(int *)(self + 8), a);
}
extern const CHBTraceInfo ti085f03c8 __asm__("d_09ce2730");
int f085f03c8(int *a) __asm__("FUN_085f03c8");
int f085f03c8(int *a)
{
    CHBTrace t(&ti085f03c8);
    return *a / 255 * 100;
}
extern const CHBTraceInfo ti0851671c __asm__("d_09cdf4a4");
extern const char s0851671c[] __asm__("s_09549d24");
int f0851671c(char *self, int a) __asm__("FUN_0851671c");
int f0851671c(char *self, int a)
{
    CHBTrace t(&ti0851671c);
    t.info(s0851671c);
    int r = 0;
    char *p = *(char **)(self + 28);
    if (p)
        r = (*(int (**)(char *, int))(*(char **)p + 64 + 12))(p, a);
    return r;
}
extern const CHBTraceInfo ti085615ec __asm__("d_09ce05e4");
extern const char s085615ec[] __asm__("s_0955e3fc");
void g085615ec(char *, int, int, int, int) __asm__("FUN_0856083c");
void f085615ec(char *self, int *a) __asm__("FUN_085615ec");
void f085615ec(char *self, int *a)
{
    CHBTrace t(&ti085615ec);
    t.info(s085615ec, *a);
    g085615ec(self + 0x290, *a, 15, 0, -1);
}
extern const CHBTraceInfo ti08560e7c __asm__("d_09ce06f8");
extern const char s08560e7c[] __asm__("s_0955dfb4");
void g08560e7c(char *, unsigned char, int) __asm__("FUN_085602e0");
void f08560e7c(char *self, unsigned char *a, int *b) __asm__("FUN_08560e7c");
void f08560e7c(char *self, unsigned char *a, int *b)
{
    CHBTrace t(&ti08560e7c);
    t.info(s08560e7c, *a, *b);
    g08560e7c(self + 0x290, *a, *b);
}
extern const CHBTraceInfo ti08561a98 __asm__("d_09ce0590");
extern const char s08561a98[] __asm__("s_0955e6f4");
void g08561a98(char *, int *) __asm__("FUN_08560978");
void f08561a98(char *self, int *a) __asm__("FUN_08561a98");
void f08561a98(char *self, int *a)
{
    CHBTrace t(&ti08561a98);
    if (t.isEnabled(64))
        t.debug(s08561a98, *a + 17);
    g08561a98(self + 0x290, a);
}
extern const CHBTraceInfo ti085241c4 __asm__("d_09cdf5f0");
extern const char s085241c4[] __asm__("s_0954eeec");
void f085241c4(char *self) __asm__("FUN_085241c4");
void f085241c4(char *self)
{
    CHBTrace t(&ti085241c4);
    char *r = self + 112;
    t.info(s085241c4, *(int *)r + 17);
    char *p = *(char **)(self + 64 + 44);
    (*(void (**)(char *))(*(char **)p + 24))(p);
    (*(void (**)(char *, char *))(*(char **)self + 32))(self, r);
}
extern const char s0852422c[] __asm__("s_0954ef10");
void f0852422c(char *self) __asm__("FUN_0852422c");
void f0852422c(char *self)
{
    CHBTrace t(&ti085241c4);
    char *r = self + 112;
    t.info(s0852422c, *(int *)r + 17);
    char *p = *(char **)(self + 64 + 44);
    (*(void (**)(char *))(*(char **)p + 20))(p);
    (*(void (**)(char *, char *))(*(char **)self + 36))(self, r);
}
extern const CHBTraceInfo ti0859d030 __asm__("d_09ce1408");
extern const char s0859d030[] __asm__("s_09576ba0");
int g0859d030(int, int, int) __asm__("FUN_08dcc6e0");
void f0859d030(char *self, int *b, int *c) __asm__("FUN_0859d030");
void f0859d030(char *self, int *b, int *c)
{
    CHBTrace t(&ti0859d030);
    if (t.isEnabled(64))
        t.debug(s0859d030, *c);
    g0859d030(*b, *(int *)(self + 4), *c);
}
extern const char s0859d0a0[] __asm__("s_09576bd0");
int g0859d0a0(int, int, int) __asm__("FUN_08dcc77c");
void f0859d0a0(char *self, int *b, int *c) __asm__("FUN_0859d0a0");
void f0859d0a0(char *self, int *b, int *c)
{
    CHBTrace t(&ti0859d030);
    if (t.isEnabled(64))
        t.debug(s0859d0a0, *c);
    g0859d0a0(*b, *(int *)(self + 4), *c);
}
extern const CHBTraceInfo ti08591b48 __asm__("d_09ce1244");
extern const char s08591b48[] __asm__("s_095736fc");
void g08591b48(char *) __asm__("FUN_085ab528");
void f08591b48(char *self, int *a) __asm__("FUN_08591b48");
void f08591b48(char *self, int *a)
{
    CHBTrace t(&ti08591b48);
    if (t.isEnabled(64))
        t.debug(s08591b48);
    *(int *)(*(char **)(self + 44) + 64 + 12) = *a;
    g08591b48(*(char **)(self + 44));
}
