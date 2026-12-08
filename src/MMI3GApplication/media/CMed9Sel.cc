/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087ac810 __asm__("d_09cf9900");
extern const char fmt087ac810a[] __asm__("s_09607a9c");
extern const char fmt087ac810b[] __asm__("s_09607ad8");
extern const char fmt087ac810c[] __asm__("s_09607b14");
void a087ac810(char *self, char *p) __asm__("FUN_087ac5ec");
void b087ac810(char *self, char *p) __asm__("FUN_0879cea0");
void c087ac810(char *self, char *p) __asm__("FUN_087d4790");
void f087ac810(char *self, char *p) __asm__("FUN_087ac810");

void f087ac810(char *self, char *p)
{
    CHBTrace trace(&trace087ac810);
    if (p == 0) {
        trace.warning(fmt087ac810a);
        return;
    }
    if (*(char **)(self + 0x21c) == p) {
        trace.info(fmt087ac810b);
        a087ac810(self, p);
        b087ac810(self, self + 0x21c);
        return;
    }
    trace.info(fmt087ac810c);
    c087ac810(self, p);
}
