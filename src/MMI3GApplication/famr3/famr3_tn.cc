/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08570954 __asm__("d_09ce09fc");
extern const char fmt08570954[] __asm__("s_09564998");
struct X08570954 { char pad[336]; int v; void upd() __asm__("FUN_085a65f4"); };
struct P08570954 { char pad[24]; X08570954 *x; };
struct T08570954 {
    char pad[2684];
    P08570954 p;
    void set(const int &v) __asm__("FUN_08570954");
};
void T08570954::set(const int &v)
{
    CHBTrace t(&ti08570954);
    if (t.isEnabled(64))
        t.debug(fmt08570954, v);
    p.x->v = v;
    p.x->upd();
}

extern const CHBTraceInfo ti08570e28 __asm__("d_09ce09e4");
extern const char fmt08570e28[] __asm__("s_09564b20");
struct X08570e28 { char pad[336]; int v; void upd() __asm__("FUN_085a4f60"); };
struct P08570e28 { char pad[24]; X08570e28 *x; };
struct T08570e28 {
    char pad[2684];
    P08570e28 p;
    void set(const int &v) __asm__("FUN_08570e28");
};
void T08570e28::set(const int &v)
{
    CHBTrace t(&ti08570e28);
    if (t.isEnabled(64))
        t.debug(fmt08570e28, v);
    p.x->v = v;
    p.x->upd();
}
