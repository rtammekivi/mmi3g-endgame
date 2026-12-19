/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9E083df25cC1Eixx=0x083e8170 _Znwj=0x0807e738 _ZN9E083df488C1Eixx=0x083e8170 _Znwj=0x0807e738 _ZN9E083df874C1Eixx=0x083e8170 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct E083df25c {
    E083df25c(int a, long long b, long long c);
    char m[40];
};
extern const CHBTraceInfo ti083df25c __asm__("d_09cda754");
extern const char m083df25c[] __asm__("s_094fc5ec");
void post083df25c(int o, E083df25c *e) __asm__("FUN_083dd82c");
void f083df25c(char *self, const long long &v) __asm__("FUN_083df25c");
void f083df25c(char *self, const long long &v)
{
    CHBTrace t(&ti083df25c);
    t.info(m083df25c, v);
    post083df25c(*(int *)(self + 232), new E083df25c(3, v, 0));
}

struct E083df488 {
    E083df488(int a, long long b, long long c);
    char m[40];
};
extern const CHBTraceInfo ti083df488 __asm__("d_09cda754");
extern const char m083df488[] __asm__("s_094fc6f8");
void post083df488(int o, E083df488 *e) __asm__("FUN_083dd82c");
void f083df488(char *self, const long long &v) __asm__("FUN_083df488");
void f083df488(char *self, const long long &v)
{
    CHBTrace t(&ti083df488);
    t.info(m083df488, v);
    post083df488(*(int *)(self + 232), new E083df488(6, v, 0));
}

struct E083df874 {
    E083df874(int a, long long b, long long c);
    char m[40];
};
extern const CHBTraceInfo ti083df874 __asm__("d_09cda754");
extern const char m083df874[] __asm__("s_094fc824");
void post083df874(int o, E083df874 *e) __asm__("FUN_083dd82c");
void f083df874(char *self, const long long &v) __asm__("FUN_083df874");
void f083df874(char *self, const long long &v)
{
    CHBTrace t(&ti083df874);
    t.info(m083df874, v);
    post083df874(*(int *)(self + 232), new E083df874(13, v, 0));
}
