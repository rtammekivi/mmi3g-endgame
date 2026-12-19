/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace __asm__("d_09d83528");
struct E;
int lookup(const char *s, int def, const E *t, int n, int *found) __asm__("FUN_0922951c");
int getStr(void *m, const char *name, const char **v) __asm__("FUN_0804beb0");
extern const char s7e74[] __asm__("s_099e7e74");
extern const char s7e7c[] __asm__("s_099e7e7c");
extern const char s7ec4[] __asm__("s_099e7ec4");
extern const E tb8a0c[] __asm__("d_099e8a0c");
void f09229784(void *m, int *out) __asm__("FUN_09229784");
void f09229784(void *m, int *out)
{
    const char *s = 0;
    CHBTrace t(&trace);
    int found;
    int r = getStr(m, s7e74, &s);
    if (!r) {
        *out = lookup(s, 1, tb8a0c, 6, &found);
        if (!found)
            t.warning(s7e7c, s);
    } else {
        t.warning(s7ec4, r);
        *out = 1;
    }
}
