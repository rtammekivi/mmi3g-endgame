/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo traceControlStatus __asm__("d_09cf8ba4");
extern const char nameControlStatus[] __asm__("s_095f6af0");

void staticInitControlStatus(int initialize, int priority) __asm__("FUN_0878f520");

void staticInitControlStatus(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceControlStatus, nameControlStatus);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceControlStatus);
}

extern const CHBTraceInfo trace085e5ed0 __asm__("d_09ce1f6c");
extern const char name085e5ed0[] __asm__("s_09594ff0");

void staticInit085e5ed0(int initialize, int priority) __asm__("FUN_085e5ecc");

void staticInit085e5ed0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace085e5ed0, name085e5ed0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace085e5ed0);
}

extern const CHBTraceInfo trace085e603c __asm__("d_09ce1f70");
extern const char name085e603c[] __asm__("s_09595080");

void staticInit085e603c(int initialize, int priority) __asm__("FUN_085e6038");

void staticInit085e603c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace085e603c, name085e603c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace085e603c);
}
