/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo t086218b8_0 __asm__("d_09ce31a4");
extern const char n086218b8_0[] __asm__("s_095a8284");
extern const CHBTraceInfo t086218b8_1 __asm__("d_09ce3198");
extern const char n086218b8_1[] __asm__("s_095a82c0");
extern const CHBTraceInfo t086218b8_2 __asm__("d_09ce318c");
extern const char n086218b8_2[] __asm__("s_095a82fc");
extern const CHBTraceInfo t086218b8_3 __asm__("d_09ce3180");
extern const char n086218b8_3[] __asm__("s_095a8340");
extern const CHBTraceInfo t086218b8_4 __asm__("d_09ce3174");
extern const char n086218b8_4[] __asm__("s_095a8384");
extern const CHBTraceInfo t086218b8_5 __asm__("d_09ce3168");
extern const char n086218b8_5[] __asm__("s_095a83b8");
extern const CHBTraceInfo t086218b8_6 __asm__("d_09ce315c");
extern const char n086218b8_6[] __asm__("s_095a83f0");
extern const CHBTraceInfo t086218b8_7 __asm__("d_09ce3150");
extern const char n086218b8_7[] __asm__("s_095a8424");
extern const CHBTraceInfo t086218b8_8 __asm__("d_09ce3144");
extern const char n086218b8_8[] __asm__("s_095a8464");
void f086218b8(int initialize, int priority) __asm__("FUN_086218b8");

void f086218b8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_0, n086218b8_0);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_1, n086218b8_1);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_2, n086218b8_2);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_3, n086218b8_3);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_4, n086218b8_4);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_5, n086218b8_5);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_6, n086218b8_6);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_7, n086218b8_7);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086218b8_8, n086218b8_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086218b8_0);
}

extern const CHBTraceInfo t0863b52c_0 __asm__("d_09ce35f8");
extern const char n0863b52c_0[] __asm__("s_095af7e8");
extern const CHBTraceInfo t0863b52c_1 __asm__("d_09ce35ec");
extern const char n0863b52c_1[] __asm__("s_095af828");
extern const CHBTraceInfo t0863b52c_2 __asm__("d_09ce35e0");
extern const char n0863b52c_2[] __asm__("s_095af864");
extern const CHBTraceInfo t0863b52c_3 __asm__("d_09ce35d4");
extern const char n0863b52c_3[] __asm__("s_095af8a0");
extern const CHBTraceInfo t0863b52c_4 __asm__("d_09ce35c8");
extern const char n0863b52c_4[] __asm__("s_095af8e0");
extern const CHBTraceInfo t0863b52c_5 __asm__("d_09ce35bc");
extern const char n0863b52c_5[] __asm__("s_095af91c");
extern const CHBTraceInfo t0863b52c_6 __asm__("d_09ce35b0");
extern const char n0863b52c_6[] __asm__("s_095af960");
extern const CHBTraceInfo t0863b52c_7 __asm__("d_09ce35a4");
extern const char n0863b52c_7[] __asm__("s_095af9a0");
extern const CHBTraceInfo t0863b52c_8 __asm__("d_09ce3598");
extern const char n0863b52c_8[] __asm__("s_095af9e4");
extern const CHBTraceInfo t0863b52c_9 __asm__("d_09ce358c");
extern const char n0863b52c_9[] __asm__("s_095afa2c");
extern const CHBTraceInfo t0863b52c_10 __asm__("d_09ce3580");
extern const char n0863b52c_10[] __asm__("s_095afa64");
extern const CHBTraceInfo t0863b52c_11 __asm__("d_09ce3574");
extern const char n0863b52c_11[] __asm__("s_095afaa4");
extern const CHBTraceInfo t0863b52c_12 __asm__("d_09ce3568");
extern const char n0863b52c_12[] __asm__("s_095afad8");
extern const CHBTraceInfo t0863b52c_13 __asm__("d_09ce355c");
extern const char n0863b52c_13[] __asm__("s_095afb1c");
extern const CHBTraceInfo t0863b52c_14 __asm__("d_09ce3550");
extern const char n0863b52c_14[] __asm__("s_095afb58");
extern const CHBTraceInfo t0863b52c_15 __asm__("d_09ce3544");
extern const char n0863b52c_15[] __asm__("s_095afb94");
extern const CHBTraceInfo t0863b52c_16 __asm__("d_09ce3538");
extern const char n0863b52c_16[] __asm__("s_095afbd0");
extern const CHBTraceInfo t0863b52c_17 __asm__("d_09ce352c");
extern const char n0863b52c_17[] __asm__("s_095afc10");
extern const CHBTraceInfo t0863b52c_18 __asm__("d_09ce3520");
extern const char n0863b52c_18[] __asm__("s_095afc50");
extern const CHBTraceInfo t0863b52c_19 __asm__("d_09ce3514");
extern const char n0863b52c_19[] __asm__("s_095afc8c");
extern const CHBTraceInfo t0863b52c_20 __asm__("d_09ce3508");
extern const char n0863b52c_20[] __asm__("s_095afcd0");
void f0863b52c(int initialize, int priority) __asm__("FUN_0863b52c");

void f0863b52c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_0, n0863b52c_0);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_1, n0863b52c_1);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_2, n0863b52c_2);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_3, n0863b52c_3);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_4, n0863b52c_4);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_5, n0863b52c_5);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_6, n0863b52c_6);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_7, n0863b52c_7);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_8, n0863b52c_8);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_9, n0863b52c_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_10, n0863b52c_10);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_11, n0863b52c_11);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_12, n0863b52c_12);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_13, n0863b52c_13);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_14, n0863b52c_14);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_15, n0863b52c_15);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_16, n0863b52c_16);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_17, n0863b52c_17);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_18, n0863b52c_18);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_19, n0863b52c_19);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863b52c_20, n0863b52c_20);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_20);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_19);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_18);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_17);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_15);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_13);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_11);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_9);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863b52c_0);
}

