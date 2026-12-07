/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0843d6cc[] __asm__("d_09cdc24c");
extern char s0843d6cc[] __asm__("d_09519d28");
extern char e0843d6cc[] __asm__("d_09519d6c");
void *newObj(int size) __asm__("FUN_0807e738");
void init0843d6cc(void *) __asm__("FUN_0843d358");
int run0843d6cc(char *, int, int) __asm__("FUN_0843d3b8");
int f0843d6cc(char *self, int a, int b) __asm__("FUN_0843d6cc");

int f0843d6cc(char *self, int a, int b)
{
    CHBTrace t(ti0843d6cc);
    t.info(s0843d6cc, *(unsigned short *)(self + 20), a, b);
    int r = 0;
    if (*(int *)(self + 44))
        t.error(e0843d6cc);
    else {
        char *p = (char *)newObj(2);
        if (p)
            init0843d6cc(p);
        *(char **)(self + 44) = p;
        if (p) {
            *p = a;
            (*(char **)(self + 44))[1] = b;
            *(int *)(self + 40) = 0;
            r = run0843d6cc(self, a, b);
        }
    }
    return r;
}
