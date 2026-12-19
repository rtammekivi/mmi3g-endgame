/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9E083df518C1Eiiix=0x083e8170 _Znwj=0x0807e738 _ZN9E083df62cC1Eiiix=0x083e8170 _Znwj=0x0807e738 _ZN9E083df6b0C1Eiiix=0x083e8170 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct E083df518 {
    E083df518(int a, int b, int c, long long d);
    char m[40];
};
extern const CHBTraceInfo ti083df518 __asm__("d_09cda754");
extern const char m083df518[] __asm__("s_094fc724");
void post083df518(int o, E083df518 *e) __asm__("FUN_083dd82c");
void f083df518(char *self) __asm__("FUN_083df518");
void f083df518(char *self)
{
    CHBTrace t(&ti083df518);
    t.info(m083df518);
    post083df518(*(int *)(self + 232), new E083df518(8, 0, 0, 0));
}

struct E083df62c {
    E083df62c(int a, int b, int c, long long d);
    char m[40];
};
extern const CHBTraceInfo ti083df62c __asm__("d_09cda754");
extern const char m083df62c[] __asm__("s_094fc780");
void post083df62c(int o, E083df62c *e) __asm__("FUN_083dd82c");
void f083df62c(char *self) __asm__("FUN_083df62c");
void f083df62c(char *self)
{
    CHBTrace t(&ti083df62c);
    t.info(m083df62c);
    post083df62c(*(int *)(self + 232), new E083df62c(9, 0, 0, 0));
}

struct E083df6b0 {
    E083df6b0(int a, int b, int c, long long d);
    char m[40];
};
extern const CHBTraceInfo ti083df6b0 __asm__("d_09cda754");
extern const char m083df6b0[] __asm__("s_094fc7a4");
void post083df6b0(int o, E083df6b0 *e) __asm__("FUN_083dd82c");
void f083df6b0(char *self) __asm__("FUN_083df6b0");
void f083df6b0(char *self)
{
    CHBTrace t(&ti083df6b0);
    t.info(m083df6b0);
    post083df6b0(*(int *)(self + 232), new E083df6b0(10, 0, 0, 0));
}
