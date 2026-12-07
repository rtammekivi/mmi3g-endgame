/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo i08903b6c __asm__("d_09d034fc");
extern const char s08903b6c[] __asm__("s_096bd420");
char *g08903b6c(char *x) __asm__("FUN_08754f1c");
int x08903b6c(char *x) __asm__("FUN_08c5d65c");
void h08903b6c(char *x, char *y) __asm__("FUN_08c6dc20");
void f08903b6c(char *self) __asm__("FUN_08903b6c");
void f08903b6c(char *self)
{
    CHBTrace trace(&i08903b6c);
    trace.info(s08903b6c);
    x08903b6c(g08903b6c(*(char **)(self + 40)));
    h08903b6c(g08903b6c(*(char **)(self + 40)), self + 20);
    *(int *)(self + 44) = 1;
}

extern const CHBTraceInfo i08904634 __asm__("d_09d0358c");
extern const char s08904634[] __asm__("s_096bdd9c");
char *g08904634(char *x) __asm__("FUN_08754f30");
int x08904634(char *x) __asm__("FUN_08c5d65c");
void h08904634(char *x, char *y) __asm__("FUN_08c6dc20");
void f08904634(char *self) __asm__("FUN_08904634");
void f08904634(char *self)
{
    CHBTrace trace(&i08904634);
    trace.info(s08904634);
    x08904634(g08904634(*(char **)(self + 40)));
    h08904634(g08904634(*(char **)(self + 40)), self + 20);
    *(int *)(self + 44) = 1;
}
