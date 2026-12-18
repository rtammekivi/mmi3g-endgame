/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo t08f8d31c_0 __asm__("d_09d771c8");
extern const char n08f8d31c_0[] __asm__("s_0993ded0");
extern const CHBTraceInfo t08f8d31c_1 __asm__("d_09d771bc");
extern const char n08f8d31c_1[] __asm__("s_0993df18");
extern const CHBTraceInfo t08f8d31c_2 __asm__("d_09d771b0");
extern const char n08f8d31c_2[] __asm__("s_0993df60");
extern const CHBTraceInfo t08f8d31c_3 __asm__("d_09d771a4");
extern const char n08f8d31c_3[] __asm__("s_0993dfb0");
extern const CHBTraceInfo t08f8d31c_4 __asm__("d_09d77198");
extern const char n08f8d31c_4[] __asm__("s_0993e000");
extern const CHBTraceInfo t08f8d31c_5 __asm__("d_09d7718c");
extern const char n08f8d31c_5[] __asm__("s_0993e048");
void f08f8d31c(int initialize, int priority) __asm__("FUN_08f8d31c");

void f08f8d31c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08f8d31c_0, n08f8d31c_0);
    if (int c = g)
        traceInfoInit(&t08f8d31c_1, n08f8d31c_1);
    if (int c = g)
        traceInfoInit(&t08f8d31c_2, n08f8d31c_2);
    if (int c = g)
        traceInfoInit(&t08f8d31c_3, n08f8d31c_3);
    if (int c = g)
        traceInfoInit(&t08f8d31c_4, n08f8d31c_4);
    if (int c = g)
        traceInfoInit(&t08f8d31c_5, n08f8d31c_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08f8d31c_5);
    if (int c = g)
        traceInfoFini(&t08f8d31c_4);
    if (int c = g)
        traceInfoFini(&t08f8d31c_3);
    if (int c = g)
        traceInfoFini(&t08f8d31c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08f8d31c_1);
    if (int c = g)
        traceInfoFini(&t08f8d31c_0);
}
extern const CHBTraceInfo t08f8e3c4_0 __asm__("d_09d771ec");
extern const char n08f8e3c4_0[] __asm__("s_0993e1b0");
extern const CHBTraceInfo t08f8e3c4_1 __asm__("d_09d771e0");
extern const char n08f8e3c4_1[] __asm__("s_0993e208");
extern const CHBTraceInfo t08f8e3c4_2 __asm__("d_09d771d4");
extern const char n08f8e3c4_2[] __asm__("s_0993e270");
void f08f8e3c4(int initialize, int priority) __asm__("FUN_08f8e3c4");

void f08f8e3c4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08f8e3c4_0, n08f8e3c4_0);
    if (int c = g)
        traceInfoInit(&t08f8e3c4_1, n08f8e3c4_1);
    if (int c = g)
        traceInfoInit(&t08f8e3c4_2, n08f8e3c4_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08f8e3c4_2);
    if (int c = g)
        traceInfoFini(&t08f8e3c4_1);
    if (int c = g)
        traceInfoFini(&t08f8e3c4_0);
}
