/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
typedef unsigned char U;
typedef const U &R;
extern const CHBTraceInfo ti08437308 __asm__("d_09cdc23c");
extern const char m08437308[] __asm__("s_095181d8");
typedef void (*VF08437308)(char *, R, R, R, R, R, int);
void f08437308(char *self, U a, U b, U c, U d, U e, int f) __asm__("FUN_08437308");

void f08437308(char *self, U a, U b, U c, U d, U e, int f)
{
    CHBTrace t(&ti08437308);
    t.info(m08437308, a, b, c, d, e);
    (*(VF08437308 *)(*(char **)(self + 20) + 44))(self + 20, c, d, a, b, e, f);
}

extern const char m08437550[] __asm__("s_095182dc");
typedef void (*VF08437550)(char *, R, R, R, R, R, R);
void f08437550(char *self, U a, U b, U c, U d, U e, U f) __asm__("FUN_08437550");

void f08437550(char *self, U a, U b, U c, U d, U e, U f)
{
    CHBTrace t(&ti08437308);
    t.info(m08437550, a, b, c, d, e, f);
    (*(VF08437550 *)(*(char **)(self + 20) + 64 + 0))(self + 20, d, e, f, a, b, c);
}

extern const char m0843761c[] __asm__("s_09518330");
typedef void (*VF0843761c)(char *, R, R, R, R, R, R, R, int);
void f0843761c(char *self, U a, U b, U c, U d, U e, U f, U g, int h) __asm__("FUN_0843761c");

void f0843761c(char *self, U a, U b, U c, U d, U e, U f, U g, int h)
{
    CHBTrace t(&ti08437308);
    t.info(m0843761c, a, b, c, d, e, f, g);
    (*(VF0843761c *)(*(char **)(self + 20) + 60))(self + 20, d, e, f, a, b, c, g, h);
}
