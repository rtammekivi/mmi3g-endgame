/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace84 __asm__("d_09d83584");
extern const char s9f30[] __asm__("s_099e9f30");
extern const char s9f94[] __asm__("s_099e9f94");
int lock(char *m, int t) __asm__("FUN_080804bc");
void unlock(char *m) __asm__("FUN_08080678");
int f0922fc18(char *self, int *out) __asm__("FUN_0922fc18");
int f0922fc18(char *self, int *out)
{
    CHBTrace t(&trace84);
    if (!out)
        return 0;
    lock(self + 148, -1);
    if (*(int *)(self + 124 + 20) == 0 && *(int *)(self + 124 + 60) == 0)
        t.info(s9f30);
    else if (*(int *)(self + 124 + 20) == 0 && *(int *)(self + 124 + 60) == 1)
        t.info(s9f94);
    *out = *(int *)(self + 124 + 56);
    int r = *(int *)(self + 124 + 20);
    unlock(self + 148);
    return r;
}
