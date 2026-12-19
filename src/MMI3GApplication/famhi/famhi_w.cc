/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN9S08e29c90C1Ei=0x0807d454 _ZN9S08e29c90D1Ev=0x0807d524 _ZN9S08e29dccC1Ei=0x0807d454 _ZN9S08e29dccD1Ev=0x0807d524 _ZN9S08e29f08C1Ei=0x0807d454 _ZN9S08e29f08D1Ev=0x0807d524 _ZN9S08e29f9cC1Ei=0x0807d454 _ZN9S08e29f9cD1Ev=0x0807d524 _ZN9S08e2ac3cC1Ei=0x0807d454 _ZN9S08e2ac3cD1Ev=0x0807d524 _ZN9S08e2d6b8C1Ei=0x0807d454 _ZN9S08e2d6b8D1Ev=0x0807d524 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct S08e29c90 {
    S08e29c90(int);
    ~S08e29c90();
    char d[24];
};
extern const CHBTraceInfo trace08e29c90 __asm__("d_09d10bfc");
extern const char fmt08e29c90[] __asm__("s_09865f48");
int h08e29c90(int) __asm__("FUN_081a8a60");
int k08e29c90(int) __asm__("FUN_0809baa4");
int m08e29c90(int, const S08e29c90 &) __asm__("FUN_08e3bdfc");
int f08e29c90(char *self, int a) __asm__("FUN_08e29c90");
int f08e29c90(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e29c90);
    int x = k08e29c90(h08e29c90(*(int *)(p + 20)) + 424);
    int r = m08e29c90(a, S08e29c90(x));
    if (!r)
        trace.info(fmt08e29c90);
    return r;
}

struct S08e29dcc {
    S08e29dcc(int);
    ~S08e29dcc();
    char d[24];
};
extern const CHBTraceInfo trace08e29dcc __asm__("d_09d10be4");
extern const char fmt08e29dcc[] __asm__("s_09865f98");
int h08e29dcc(int) __asm__("FUN_081a8a88");
int k08e29dcc(int) __asm__("FUN_0809baa4");
int m08e29dcc(int, const S08e29dcc &) __asm__("FUN_08e3bdfc");
int f08e29dcc(char *self, int a) __asm__("FUN_08e29dcc");
int f08e29dcc(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e29dcc);
    int x = k08e29dcc(h08e29dcc(*(int *)(p + 20)) + 424);
    int r = m08e29dcc(a, S08e29dcc(x));
    if (!r)
        trace.info(fmt08e29dcc);
    return r;
}

struct S08e29f08 {
    S08e29f08(int);
    ~S08e29f08();
    char d[24];
};
extern const CHBTraceInfo trace08e29f08 __asm__("d_09d10bcc");
extern const char fmt08e29f08[] __asm__("s_09865fe4");
int h08e29f08(int) __asm__("FUN_081a8ab0");
int k08e29f08(int) __asm__("FUN_0809baa4");
int m08e29f08(int, const S08e29f08 &) __asm__("FUN_08e3f52c");
int f08e29f08(char *self, int a) __asm__("FUN_08e29f08");
int f08e29f08(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e29f08);
    int x = k08e29f08(h08e29f08(*(int *)(p + 20)) + 424);
    int r = m08e29f08(a, S08e29f08(x));
    if (!r)
        trace.info(fmt08e29f08);
    return r;
}

struct S08e29f9c {
    S08e29f9c(int);
    ~S08e29f9c();
    char d[24];
};
extern const CHBTraceInfo trace08e29f9c __asm__("d_09d10bc0");
extern const char fmt08e29f9c[] __asm__("s_0986602c");
int h08e29f9c(int) __asm__("FUN_081a8ad8");
int k08e29f9c(int) __asm__("FUN_0809baa4");
int m08e29f9c(int, const S08e29f9c &) __asm__("FUN_08e38ba8");
int f08e29f9c(char *self, int a) __asm__("FUN_08e29f9c");
int f08e29f9c(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e29f9c);
    int x = k08e29f9c(h08e29f9c(*(int *)(p + 20)) + 424);
    int r = m08e29f9c(a, S08e29f9c(x));
    if (!r)
        trace.info(fmt08e29f9c);
    return r;
}

struct S08e2ac3c {
    S08e2ac3c(int);
    ~S08e2ac3c();
    char d[24];
};
extern const CHBTraceInfo trace08e2ac3c __asm__("d_09d10ca4");
extern const char fmt08e2ac3c[] __asm__("s_098668b8");
int h08e2ac3c(int) __asm__("FUN_081a8f7c");
int k08e2ac3c(int) __asm__("FUN_0809baa4");
int m08e2ac3c(int, const S08e2ac3c &) __asm__("FUN_08e3bdfc");
int f08e2ac3c(char *self, int a) __asm__("FUN_08e2ac3c");
int f08e2ac3c(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e2ac3c);
    int x = k08e2ac3c(h08e2ac3c(*(int *)(p + 20)) + 424);
    int r = m08e2ac3c(a, S08e2ac3c(x));
    if (!r)
        trace.info(fmt08e2ac3c);
    return r;
}

struct S08e2d6b8 {
    S08e2d6b8(int);
    ~S08e2d6b8();
    char d[24];
};
extern const CHBTraceInfo trace08e2d6b8 __asm__("d_09d10e00");
extern const char fmt08e2d6b8[] __asm__("s_098678dc");
int h08e2d6b8(int) __asm__("FUN_081a8c04");
int k08e2d6b8(int) __asm__("FUN_0809baa4");
int m08e2d6b8(int, const S08e2d6b8 &) __asm__("FUN_08e3b020");
int f08e2d6b8(char *self, int a) __asm__("FUN_08e2d6b8");
int f08e2d6b8(char *self, int a)
{
    char *p = self + 124;
    CHBTrace trace(&trace08e2d6b8);
    int x = k08e2d6b8(h08e2d6b8(*(int *)(p + 20)) + 432);
    int r = m08e2d6b8(a, S08e2d6b8(x));
    if (!r)
        trace.info(fmt08e2d6b8);
    return r;
}
