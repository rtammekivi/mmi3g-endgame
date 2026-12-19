/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int cmp0804b44c(const void *a, const void *b, int n) __asm__("FUN_0804b44c");
int f08146e58(const int *a, const int *b, int n) __asm__("FUN_08146e58");

int f08146e58(const int *a, const int *b, int n)
{
    int r = a == b;
    if (!r) {
        int ok = (a != 0) & (b != 0);
        if (ok) {
            if (n >= 0) {
                r = 1;
                if (n > 0)
                    r = cmp0804b44c(a, b, n * 4) == 0;
            }
        }
    }
    return r;
}
