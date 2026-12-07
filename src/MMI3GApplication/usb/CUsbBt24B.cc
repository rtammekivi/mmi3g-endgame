/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089c6b88 __asm__("d_09d08c64");
extern const char msgA089c6b88[] __asm__("s_0971d210");
extern const char msgB089c6b88[] __asm__("s_0971d250");
extern const char msgA089c6fc8[] __asm__("s_0971d308");
extern const char msgB089c6fc8[] __asm__("s_0971d34c");

class CUsb24B {
public:
    void f089c6b88(int a) __asm__("FUN_089c6b88");
    void f089c6fc8(int a) __asm__("FUN_089c6fc8");
    void h089c6a68() __asm__("FUN_089c6a68");
    void h089c6ac8() __asm__("FUN_089c6ac8");
    void h089c6b28() __asm__("FUN_089c6b28");
    void h089c6c34() __asm__("FUN_089c6c34");
    void h089c6cac() __asm__("FUN_089c6cac");
    void h089c6f00() __asm__("FUN_089c6f00");
};

void CUsb24B::f089c6b88(int a)
{
    CHBTrace trace(&trace089c6b88);
    trace.info(msgA089c6b88, a);
    switch (a) {
    case 0x113:
        h089c6a68();
        break;
    case 0xc00:
        h089c6ac8();
        break;
    case 0xc21:
        h089c6b28();
        break;
    default:
        trace.warning(msgB089c6b88, a);
        break;
    }
}

void CUsb24B::f089c6fc8(int a)
{
    CHBTrace trace(&trace089c6b88);
    trace.info(msgA089c6fc8, a);
    switch (a) {
    case 0x113:
        h089c6c34();
        break;
    case 0xc00:
        h089c6cac();
        break;
    case 0xc21:
        h089c6f00();
        break;
    default:
        trace.warning(msgB089c6fc8, a);
        break;
    }
}
