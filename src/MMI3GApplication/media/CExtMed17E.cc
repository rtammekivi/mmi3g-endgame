/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t085d2e80 __asm__("d_09ce1bdc");
extern const char m085d2e80a[] __asm__("s_0958ca88");
extern const char m085d2e80b[] __asm__("s_0958cac8");
extern const char m085d2e80c[] __asm__("s_0958cb08");
extern const char m085d2e80d[] __asm__("s_0958ca40");
char *g085d2e80(void *p) __asm__("FUN_0874fec6");
int h1085d2e80(char *p, unsigned v) __asm__("FUN_085d215c");
int h2085d2e80(char *p, unsigned v) __asm__("FUN_085d21b4");
int h3085d2e80(char *p, unsigned v) __asm__("FUN_085d220c");
int h4085d2e80(char *p) __asm__("FUN_08c6d43a");

int f085d2e80(char *self, unsigned *a) __asm__("FUN_085d2e80");

int f085d2e80(char *self, unsigned *a)
{
    CHBTrace trace(&t085d2e80);
    char *base = self + 0xfc;
    int busy = *(int *)(base + 32);
    if (busy) {
        trace.error(m085d2e80a);
        return 89;
    }
    if (*(int *)(self + 44)) {
        if (!*(int *)(base + 56)) {
            trace.info(m085d2e80b);
            return 0;
        }
        unsigned v = a[0];
        unsigned hi = v >> 16;
        unsigned lo = (unsigned short)v;
        trace.info(m085d2e80c, hi, lo, a[1]);
        if (!(h1085d2e80(g085d2e80(*(void **)(self + 44)), hi) && h2085d2e80(g085d2e80(*(void **)(self + 44)), lo) &&
              h3085d2e80(g085d2e80(*(void **)(self + 44)), a[1]) && h4085d2e80(g085d2e80(*(void **)(self + 44))))) {
            trace.error(m085d2e80d);
            return 70;
        }
        *(int *)(self + 0x13c) = busy;
        return 0;
    }
    return 70;
}
