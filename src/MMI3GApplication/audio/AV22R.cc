/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN3B22C1Ev=0x0907c9a8 _ZN5Sub22C1Ev=0x0907c556 _ZN9C0907cae0C1Ev=0x0907caf0 */
#include "CHBString.h"

extern const char str0907caf0[] __asm__("s_0998dea8");

struct B22 {
    int pad[4];
    B22();
};
struct Sub22 {
    char c[2];
    Sub22();
};
struct C0907cae0 {
    B22 base;
    CHBString s16;
    int m20;
    char c24;
    int m28, m32, m36, m40, m44, m48, m52, m56, m60, m64;
    char c68, c69;
    Sub22 s70, s72;
    CHBString s76;
    C0907cae0();
};

C0907cae0::C0907cae0() : s16(str0907caf0), m20(0), c24(0), m28(0), m32(1), m36(1), m40(1), m44(1), m48(1), m52(0), m56(0), m60(0), m64(0), c68(0), c69(0), s76(str0907caf0) {}
