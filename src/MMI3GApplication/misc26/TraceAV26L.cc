/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti089b6d9c __asm__("d_09d087c0");
extern const char f1_089b6d9c[] __asm__("s_09718748");
extern const char f2_089b6d9c[] __asm__("s_0971877c");
extern const char f3_089b6d9c[] __asm__("s_097187d4");
extern const char f4_089b6d9c[] __asm__("s_09718810");
extern const char f5_089b6d9c[] __asm__("s_09718844");
int g_089b6d9c(char *, int *) __asm__("FUN_089b5d34");
void h_089b6d9c(char *, int, int *) __asm__("FUN_08478374");
void f089b6d9c(char *self, int *a, int *b) __asm__("FUN_089b6d9c");

void f089b6d9c(char *self, int *a, int *b)
{
    CHBTrace t(&ti089b6d9c);
    t.info(f1_089b6d9c, *a, *b);
    int r = g_089b6d9c(self, b);
    int v = r;
    int k = 27;
    if (((int *)self)[k] == 3) {
        if (r != 0xff) {
            t.info(f2_089b6d9c);
            h_089b6d9c(*(char **)(self + 0x36c), *a, &v);
        } else {
            t.info(f3_089b6d9c);
            t.info(f4_089b6d9c);
            int z = 0;
            (*(void (**)(char *, int *))(*(char **)self + 0xcc))(self, &z);
        }
    } else {
        t.info(f5_089b6d9c);
        t.info(f4_089b6d9c);
        int z = 0;
        (*(void (**)(char *, int *))(*(char **)self + 0xcc))(self, &z);
    }
}
