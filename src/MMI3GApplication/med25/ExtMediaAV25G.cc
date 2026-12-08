/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t085d2ca0 __asm__("d_09ce1be8");
extern const char m1_085d2ca0[] __asm__("s_0958c8cc");
extern const char m2_085d2ca0[] __asm__("s_0958c90c");
extern const char m3_085d2ca0[] __asm__("s_0958c930");
extern const char m4_085d2ca0[] __asm__("s_0958c970");
extern const char m5_085d2ca0[] __asm__("s_0958c9cc");
extern const char m6_085d2ca0[] __asm__("s_0958ca20");
extern const char m7_085d2ca0[] __asm__("s_0958ca40");
extern const char m8_085d2ca0[] __asm__("s_0958ca68");
char *g1_085d2ca0(void *p) __asm__("FUN_0874fe12");
char *g2_085d2ca0(void *p) __asm__("FUN_0874fec6");
int k0_085d2ca0(char *p, unsigned v) __asm__("FUN_085d1ef4");
int h1_085d2ca0(char *p, unsigned v) __asm__("FUN_085d215c");
int h2_085d2ca0(char *p, unsigned v) __asm__("FUN_085d21b4");
int h3_085d2ca0(char *p, unsigned v) __asm__("FUN_085d220c");
int h4_085d2ca0(char *p) __asm__("FUN_08c6d43a");

int f085d2ca0(char *self, unsigned *a) __asm__("FUN_085d2ca0");

int f085d2ca0(char *self, unsigned *a)
{
    CHBTrace trace(&t085d2ca0);
    if (*(int *)(self + 44)) {
        char *base = self + 0xfc;
        if (*(int *)(base + 32)) {
            trace.info(m1_085d2ca0, a[0], a[1]);
            if (!(k0_085d2ca0(g1_085d2ca0(*(void **)(self + 44)), (unsigned short)a[0]) &&
                  h4_085d2ca0(g1_085d2ca0(*(void **)(self + 44))))) {
                trace.error(m2_085d2ca0);
                return 70;
            }
        } else if (!*(int *)(base + 56)) {
            trace.info(m3_085d2ca0);
            return 0;
        } else if (*(int *)(self + 0x13c) == 1) {
            trace.info(m4_085d2ca0);
            return (*(int (**)(char *))(*(char **)self + 64 + 12))(self);
        } else {
            unsigned v = a[0];
            unsigned hi = v >> 16;
            unsigned lo = (unsigned short)v;
            trace.info(m5_085d2ca0, hi, lo, a[1]);
            if ((*(int (**)(char *))(*(char **)self + 64 + 8))(self)) {
                trace.error(m6_085d2ca0);
                return 70;
            }
            if (!(h1_085d2ca0(g2_085d2ca0(*(void **)(self + 44)), hi) &&
                  h2_085d2ca0(g2_085d2ca0(*(void **)(self + 44)), lo) &&
                  h3_085d2ca0(g2_085d2ca0(*(void **)(self + 44)), a[1]) &&
                  h4_085d2ca0(g2_085d2ca0(*(void **)(self + 44))))) {
                trace.error(m7_085d2ca0);
                return 70;
            }
            if ((*(int (**)(char *))(*(char **)self + 64 + 4))(self)) {
                trace.error(m8_085d2ca0);
                return 70;
            }
        }
        return 0;
    }
    return 70;
}
