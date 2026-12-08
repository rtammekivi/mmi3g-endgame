/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void traceInfoInitB(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void traceInfoFiniB(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo t08407130_9cdb40c __asm__("d_09cdb40c");
extern const char n08407130_9506470[] __asm__("s_09506470");
extern const CHBTraceInfo t08407130_9cdb400 __asm__("d_09cdb400");
extern const char n08407130_95064b0[] __asm__("s_095064b0");
void f08407130(int initialize, int priority) __asm__("FUN_08407130");

void f08407130(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08407130_9cdb40c, n08407130_9506470);
    if (int c = g)
        traceInfoInit(&t08407130_9cdb400, n08407130_95064b0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08407130_9cdb400);
    if (int c = g)
        traceInfoFini(&t08407130_9cdb40c);
}

