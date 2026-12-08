/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*VFn2)(int, int);
extern const CHBTraceInfo t09cddca4 __asm__("d_09cddca4");
extern const char m09530864[] __asm__("s_09530864");
void F84a7360(int *) __asm__("FUN_084a7360");
void F84ac1f4(int *, const int *) __asm__("FUN_084ac1f4");
void F84aae68(int *) __asm__("FUN_084aae68");

void FUN_084ac2bc(int a, const int *b, const int *c, int d) __asm__("FUN_084ac2bc");
void FUN_084ac2bc(int a, const int *b, const int *c, int d)
{
    CHBTrace trace(&t09cddca4);
    int loc[4];
    int two;
    trace.info(m09530864, *b, *c, d);
    F84a7360(loc);
    if (*c == 0 && d == 0) {
        F84ac1f4(loc, b);
    } else {
        two = 2;
        F84ac1f4(loc, &two);
    }
    (*(VFn2 *)(*(char **)(a + 20) + 20))(a + 20, (int)loc);
    F84aae68(loc);
}
