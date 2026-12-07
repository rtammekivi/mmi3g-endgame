/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i089228a8 __asm__("d_09d042b8");
extern const char sA089228a8[] __asm__("s_096cfc40");
extern const char sB089228a8[] __asm__("s_096cfc54");
int *at089228a8(int *, int) __asm__("FUN_080a0610");
void add089228a8(char *, int *) __asm__("FUN_09078fa0");
void fin089228a8(char *) __asm__("FUN_09078e58");

void f089228a8(char *self, int *list, char *out) __asm__("FUN_089228a8");
void f089228a8(char *self, int *list, char *out)
{
    CHBTrace t(&i089228a8);
    t.info(sA089228a8);
    for (int i = 0; i < *list; i++) {
        add089228a8(out, at089228a8(list, i));
        t.info(sB089228a8, i);
    }
    fin089228a8(out);
}
