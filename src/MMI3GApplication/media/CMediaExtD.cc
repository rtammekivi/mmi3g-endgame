/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo trace085d1640_0 __asm__("d_09ce17a4");
extern const char name085d1640_0[] __asm__("s_0958bca0");
extern const CHBTraceInfo trace085d1640_1 __asm__("d_09ce1798");
extern const char name085d1640_1[] __asm__("s_0958bce0");
void staticInit085d1640(int initialize, int priority) __asm__("FUN_085d1640");

void staticInit085d1640(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace085d1640_0, name085d1640_0);
    if (int c = g)
        traceInfoInit(&trace085d1640_1, name085d1640_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace085d1640_1);
    if (int c = g)
        traceInfoFini(&trace085d1640_0);
}

extern const CHBTraceInfo trace085df814_0 __asm__("d_09ce1d4c");
extern const char name085df814_0[] __asm__("s_09592ec4");
extern const CHBTraceInfo trace085df814_1 __asm__("d_09ce1d40");
extern const char name085df814_1[] __asm__("s_09592f14");
void staticInit085df814(int initialize, int priority) __asm__("FUN_085df814");

void staticInit085df814(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace085df814_0, name085df814_0);
    if (int c = g)
        traceInfoInit(&trace085df814_1, name085df814_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace085df814_1);
    if (int c = g)
        traceInfoFini(&trace085df814_0);
}

extern const CHBTraceInfo trace085d1d74_0 __asm__("d_09ce17e0");
extern const char name085d1d74_0[] __asm__("s_0958c030");
extern const CHBTraceInfo trace085d1d74_1 __asm__("d_09ce17d4");
extern const char name085d1d74_1[] __asm__("s_0958c088");
extern const CHBTraceInfo trace085d1d74_2 __asm__("d_09ce17c8");
extern const char name085d1d74_2[] __asm__("s_0958c0f0");
void staticInit085d1d74(int initialize, int priority) __asm__("FUN_085d1d74");

void staticInit085d1d74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace085d1d74_0, name085d1d74_0);
    if (int c = g)
        traceInfoInit(&trace085d1d74_1, name085d1d74_1);
    if (int c = g)
        traceInfoInit(&trace085d1d74_2, name085d1d74_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace085d1d74_2);
    if (int c = g)
        traceInfoFini(&trace085d1d74_1);
    if (int c = g)
        traceInfoFini(&trace085d1d74_0);
}

extern const CHBTraceInfo trace085d0da0_0 __asm__("d_09ce1780");
extern const char name085d0da0_0[] __asm__("s_0958b858");
extern const CHBTraceInfo trace085d0da0_1 __asm__("d_09ce1774");
extern const char name085d0da0_1[] __asm__("s_0958b87c");
extern const CHBTraceInfo trace085d0da0_2 __asm__("d_09ce1768");
extern const char name085d0da0_2[] __asm__("s_0958b8a0");
extern const CHBTraceInfo trace085d0da0_3 __asm__("d_09ce175c");
extern const char name085d0da0_3[] __asm__("s_0958b8c4");
extern const CHBTraceInfo trace085d0da0_4 __asm__("d_09ce1750");
extern const char name085d0da0_4[] __asm__("s_0958b8e8");
void staticInit085d0da0(int initialize, int priority) __asm__("FUN_085d0da0");

void staticInit085d0da0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace085d0da0_0, name085d0da0_0);
    if (int c = g)
        traceInfoInit(&trace085d0da0_1, name085d0da0_1);
    if (int c = g)
        traceInfoInit(&trace085d0da0_2, name085d0da0_2);
    if (int c = g)
        traceInfoInit(&trace085d0da0_3, name085d0da0_3);
    if (int c = g)
        traceInfoInit(&trace085d0da0_4, name085d0da0_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace085d0da0_4);
    if (int c = g)
        traceInfoFini(&trace085d0da0_3);
    if (int c = g)
        traceInfoFini(&trace085d0da0_2);
    if (int c = g)
        traceInfoFini(&trace085d0da0_1);
    if (int c = g)
        traceInfoFini(&trace085d0da0_0);
}

