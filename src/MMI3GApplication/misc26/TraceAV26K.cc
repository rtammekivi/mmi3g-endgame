/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti089b6580 __asm__("d_09d08850");
extern const char f1_089b6580[] __asm__("s_0971807c");
extern const char f2_089b6580[] __asm__("s_097180b0");
extern const char f3_089b6580[] __asm__("s_097180fc");
extern const char f4_089b6580[] __asm__("s_09718138");
extern const char f5_089b6580[] __asm__("s_09718168");
int g_089b6580(char *, int *) __asm__("FUN_089b5d34");
void h_089b6580(char *, int, int *) __asm__("FUN_08478164");
void f089b6580(char *self, int *a, int *b) __asm__("FUN_089b6580");

void f089b6580(char *self, int *a, int *b)
{
    CHBTrace t(&ti089b6580);
    t.info(f1_089b6580, *a, *b);
    int r = g_089b6580(self, b);
    int v = r;
    int k = 27;
    if (((int *)self)[k] == 3) {
        if (r) {
            t.info(f2_089b6580);
            h_089b6580(*(char **)(self + 0x36c), *a, &v);
        } else {
            t.info(f3_089b6580);
            t.info(f4_089b6580);
            int z = r;
            (*(void (**)(char *, int *))(*(char **)self + 0xc0))(self, &z);
        }
    } else {
        t.info(f5_089b6580);
        t.info(f4_089b6580);
        int z = 0;
        (*(void (**)(char *, int *))(*(char **)self + 0xc0))(self, &z);
    }
}
