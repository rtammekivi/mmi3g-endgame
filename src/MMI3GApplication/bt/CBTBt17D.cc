/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*VFn2)(int, int);
typedef void (*VFn3)(int, int, int);
typedef int (*VFnR)(int);
extern const CHBTraceInfo t09cde244 __asm__("d_09cde244");

void FUN_084bbeac(int a, const int *b) __asm__("FUN_084bbeac");
void FUN_084bbeac(int a, const int *b)
{
    CHBTrace trace(&t09cde244);
    int e;
    int z;
    if ((unsigned)(*b - 1) > 0x3ff) {
        char *vt = *(char **)(a + 20);
        e = 6;
        (*(VFn2 *)(vt + 40))(a + 20, (int)&e);
    } else {
        (*(VFn3 *)(*(char **)a + 24))(a, (int)b, a + 0x12c);
        int r = (*(VFnR *)(*(char **)a + 28))(a);
        if (r == 0) {
            char *vt = *(char **)(a + 20);
            z = r;
            (*(VFn2 *)(vt + 40))(a + 20, (int)&z);
        }
    }
}
