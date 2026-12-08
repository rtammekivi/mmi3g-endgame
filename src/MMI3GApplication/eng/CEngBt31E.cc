/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i0891fa9c __asm__("d_09d041ec");
extern const char f_0891fa9c[] __asm__("s_096ce11c");
extern int g_0891fa9c __asm__("d_09a50340");
void g1_0891fa9c(char *, int) __asm__("FUN_091bdc80");

void f0891fa9c(char *self, long long *key) __asm__("FUN_0891fa9c");
void f0891fa9c(char *self, long long *key)
{
    CHBTrace t(&i0891fa9c);
    int *sp = (int *)self;
    char *o = *(char **)(self + 116);
    sp[16] = 0;
    if (o) {
        if (*key == 0x1f0010) {
            g1_0891fa9c(o, 0xffff);
        } else {
            t.warning(f_0891fa9c, g_0891fa9c);
            sp[16] = 2;
        }
    } else {
        sp[16] = 6;
    }
    if (sp[16]) {
        char *p = *(char **)(self + 4);
        char *vt = *(char **)p + 64;
        int v = 1;
        (*(void (**)(char *, int *, long long *, int *))(vt + 40))(p, &v, key, sp + 16);
    }
}
