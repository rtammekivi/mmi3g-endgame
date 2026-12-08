/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo t0862e58c_0 __asm__("d_09ce33a8");
extern const char n0862e58c_0[] __asm__("s_095ab17c");
extern const CHBTraceInfo t0862e58c_1 __asm__("d_09ce339c");
extern const char n0862e58c_1[] __asm__("s_095ab1ac");
extern const CHBTraceInfo t0862e58c_2 __asm__("d_09ce3390");
extern const char n0862e58c_2[] __asm__("s_095ab1e0");
void f0862e58c(int initialize, int priority) __asm__("FUN_0862e58c");

void f0862e58c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0862e58c_0, n0862e58c_0);
    if (int c = g)
        traceInfoInit(&t0862e58c_1, n0862e58c_1);
    if (int c = g)
        traceInfoInit(&t0862e58c_2, n0862e58c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0862e58c_2);
    if (int c = g)
        traceInfoFini(&t0862e58c_1);
    if (int c = g)
        traceInfoFini(&t0862e58c_0);
}

extern const CHBTraceInfo t0862f3dc_0 __asm__("d_09ce33cc");
extern const char n0862f3dc_0[] __asm__("s_095ab824");
extern const CHBTraceInfo t0862f3dc_1 __asm__("d_09ce33c0");
extern const char n0862f3dc_1[] __asm__("s_095ab858");
extern const CHBTraceInfo t0862f3dc_2 __asm__("d_09ce33b4");
extern const char n0862f3dc_2[] __asm__("s_095ab890");
void f0862f3dc(int initialize, int priority) __asm__("FUN_0862f3dc");

void f0862f3dc(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0862f3dc_0, n0862f3dc_0);
    if (int c = g)
        traceInfoInit(&t0862f3dc_1, n0862f3dc_1);
    if (int c = g)
        traceInfoInit(&t0862f3dc_2, n0862f3dc_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0862f3dc_2);
    if (int c = g)
        traceInfoFini(&t0862f3dc_1);
    if (int c = g)
        traceInfoFini(&t0862f3dc_0);
}

extern const CHBTraceInfo t0863177c_0 __asm__("d_09ce33f0");
extern const char n0863177c_0[] __asm__("s_095ac9b8");
extern const CHBTraceInfo t0863177c_1 __asm__("d_09ce33e4");
extern const char n0863177c_1[] __asm__("s_095ac9ec");
extern const CHBTraceInfo t0863177c_2 __asm__("d_09ce33d8");
extern const char n0863177c_2[] __asm__("s_095aca28");
void f0863177c(int initialize, int priority) __asm__("FUN_0863177c");

void f0863177c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863177c_0, n0863177c_0);
    if (int c = g)
        traceInfoInit(&t0863177c_1, n0863177c_1);
    if (int c = g)
        traceInfoInit(&t0863177c_2, n0863177c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863177c_2);
    if (int c = g)
        traceInfoFini(&t0863177c_1);
    if (int c = g)
        traceInfoFini(&t0863177c_0);
}

extern const CHBTraceInfo t0863490c_0 __asm__("d_09ce34c8");
extern const char n0863490c_0[] __asm__("s_095ae1e0");
extern const CHBTraceInfo t0863490c_1 __asm__("d_09ce34bc");
extern const char n0863490c_1[] __asm__("s_095ae228");
extern const CHBTraceInfo t0863490c_2 __asm__("d_09ce34b0");
extern const char n0863490c_2[] __asm__("s_095ae268");
extern const CHBTraceInfo t0863490c_3 __asm__("d_09ce34a4");
extern const char n0863490c_3[] __asm__("s_095ae2a4");
extern const CHBTraceInfo t0863490c_4 __asm__("d_09ce3498");
extern const char n0863490c_4[] __asm__("s_095ae2e8");
extern const CHBTraceInfo t0863490c_5 __asm__("d_09ce348c");
extern const char n0863490c_5[] __asm__("s_095ae330");
extern const CHBTraceInfo t0863490c_6 __asm__("d_09ce3480");
extern const char n0863490c_6[] __asm__("s_095ae370");
extern const CHBTraceInfo t0863490c_7 __asm__("d_09ce3474");
extern const char n0863490c_7[] __asm__("s_095ae3b4");
extern const CHBTraceInfo t0863490c_8 __asm__("d_09ce3468");
extern const char n0863490c_8[] __asm__("s_095ae400");
extern const CHBTraceInfo t0863490c_9 __asm__("d_09ce345c");
extern const char n0863490c_9[] __asm__("s_095ae440");
extern const CHBTraceInfo t0863490c_10 __asm__("d_09ce3450");
extern const char n0863490c_10[] __asm__("s_095ae480");
extern const CHBTraceInfo t0863490c_11 __asm__("d_09ce3444");
extern const char n0863490c_11[] __asm__("s_095ae4c0");
extern const CHBTraceInfo t0863490c_12 __asm__("d_09ce3438");
extern const char n0863490c_12[] __asm__("s_095ae504");
extern const CHBTraceInfo t0863490c_13 __asm__("d_09ce342c");
extern const char n0863490c_13[] __asm__("s_095ae548");
extern const CHBTraceInfo t0863490c_14 __asm__("d_09ce3420");
extern const char n0863490c_14[] __asm__("s_095ae58c");
extern const CHBTraceInfo t0863490c_15 __asm__("d_09ce3414");
extern const char n0863490c_15[] __asm__("s_095ae5cc");
void f0863490c(int initialize, int priority) __asm__("FUN_0863490c");

void f0863490c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863490c_0, n0863490c_0);
    if (int c = g)
        traceInfoInit(&t0863490c_1, n0863490c_1);
    if (int c = g)
        traceInfoInit(&t0863490c_2, n0863490c_2);
    if (int c = g)
        traceInfoInit(&t0863490c_3, n0863490c_3);
    if (int c = g)
        traceInfoInit(&t0863490c_4, n0863490c_4);
    if (int c = g)
        traceInfoInit(&t0863490c_5, n0863490c_5);
    if (int c = g)
        traceInfoInit(&t0863490c_6, n0863490c_6);
    if (int c = g)
        traceInfoInit(&t0863490c_7, n0863490c_7);
    if (int c = g)
        traceInfoInit(&t0863490c_8, n0863490c_8);
    if (int c = g)
        traceInfoInit(&t0863490c_9, n0863490c_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0863490c_10, n0863490c_10);
    if (int c = g)
        traceInfoInit(&t0863490c_11, n0863490c_11);
    if (int c = g)
        traceInfoInit(&t0863490c_12, n0863490c_12);
    if (int c = g)
        traceInfoInit(&t0863490c_13, n0863490c_13);
    if (int c = g)
        traceInfoInit(&t0863490c_14, n0863490c_14);
    if (int c = g)
        traceInfoInit(&t0863490c_15, n0863490c_15);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863490c_15);
    if (int c = g)
        traceInfoFini(&t0863490c_14);
    if (int c = g)
        traceInfoFini(&t0863490c_13);
    if (int c = g)
        traceInfoFini(&t0863490c_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863490c_11);
    if (int c = g)
        traceInfoFini(&t0863490c_10);
    if (int c = g)
        traceInfoFini(&t0863490c_9);
    if (int c = g)
        traceInfoFini(&t0863490c_8);
    if (int c = g)
        traceInfoFini(&t0863490c_7);
    if (int c = g)
        traceInfoFini(&t0863490c_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863490c_5);
    if (int c = g)
        traceInfoFini(&t0863490c_4);
    if (int c = g)
        traceInfoFini(&t0863490c_3);
    if (int c = g)
        traceInfoFini(&t0863490c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0863490c_1);
    if (int c = g)
        traceInfoFini(&t0863490c_0);
}

extern const CHBTraceInfo t0865135c_0 __asm__("d_09ce3678");
extern const char n0865135c_0[] __asm__("s_095b21fc");
extern const CHBTraceInfo t0865135c_1 __asm__("d_09ce366c");
extern const char n0865135c_1[] __asm__("s_095b223c");
void f0865135c(int initialize, int priority) __asm__("FUN_0865135c");

void f0865135c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0865135c_0, n0865135c_0);
    if (int c = g)
        traceInfoInit(&t0865135c_1, n0865135c_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0865135c_1);
    if (int c = g)
        traceInfoFini(&t0865135c_0);
}

extern const CHBTraceInfo t08655ee0_0 __asm__("d_09ce36f0");
extern const char n08655ee0_0[] __asm__("s_095b2b04");
extern const CHBTraceInfo t08655ee0_1 __asm__("d_09ce36e4");
extern const char n08655ee0_1[] __asm__("s_095b2b34");
extern const CHBTraceInfo t08655ee0_2 __asm__("d_09ce36d8");
extern const char n08655ee0_2[] __asm__("s_095b2b68");
extern const CHBTraceInfo t08655ee0_3 __asm__("d_09ce36cc");
extern const char n08655ee0_3[] __asm__("s_095b2b9c");
extern const CHBTraceInfo t08655ee0_4 __asm__("d_09ce36c0");
extern const char n08655ee0_4[] __asm__("s_095b2bd0");
void f08655ee0(int initialize, int priority) __asm__("FUN_08655ee0");

void f08655ee0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08655ee0_0, n08655ee0_0);
    if (int c = g)
        traceInfoInit(&t08655ee0_1, n08655ee0_1);
    if (int c = g)
        traceInfoInit(&t08655ee0_2, n08655ee0_2);
    if (int c = g)
        traceInfoInit(&t08655ee0_3, n08655ee0_3);
    if (int c = g)
        traceInfoInit(&t08655ee0_4, n08655ee0_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08655ee0_4);
    if (int c = g)
        traceInfoFini(&t08655ee0_3);
    if (int c = g)
        traceInfoFini(&t08655ee0_2);
    if (int c = g)
        traceInfoFini(&t08655ee0_1);
    if (int c = g)
        traceInfoFini(&t08655ee0_0);
}

extern const CHBTraceInfo t08657cc0_0 __asm__("d_09ce3720");
extern const char n08657cc0_0[] __asm__("s_095b2e30");
extern const CHBTraceInfo t08657cc0_1 __asm__("d_09ce3714");
extern const char n08657cc0_1[] __asm__("s_095b2e68");
extern const CHBTraceInfo t08657cc0_2 __asm__("d_09ce3708");
extern const char n08657cc0_2[] __asm__("s_095b2ea4");
extern const CHBTraceInfo t08657cc0_3 __asm__("d_09ce36fc");
extern const char n08657cc0_3[] __asm__("s_095b2ee4");
void f08657cc0(int initialize, int priority) __asm__("FUN_08657cc0");

void f08657cc0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08657cc0_0, n08657cc0_0);
    if (int c = g)
        traceInfoInit(&t08657cc0_1, n08657cc0_1);
    if (int c = g)
        traceInfoInit(&t08657cc0_2, n08657cc0_2);
    if (int c = g)
        traceInfoInit(&t08657cc0_3, n08657cc0_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08657cc0_3);
    if (int c = g)
        traceInfoFini(&t08657cc0_2);
    if (int c = g)
        traceInfoFini(&t08657cc0_1);
    if (int c = g)
        traceInfoFini(&t08657cc0_0);
}

extern const CHBTraceInfo t08668c8c_0 __asm__("d_09ce37e0");
extern const char n08668c8c_0[] __asm__("s_095b3608");
extern const CHBTraceInfo t08668c8c_1 __asm__("d_09ce37d4");
extern const char n08668c8c_1[] __asm__("s_095b363c");
extern const CHBTraceInfo t08668c8c_2 __asm__("d_09ce37c8");
extern const char n08668c8c_2[] __asm__("s_095b3670");
extern const CHBTraceInfo t08668c8c_3 __asm__("d_09ce37bc");
extern const char n08668c8c_3[] __asm__("s_095b36ac");
extern const CHBTraceInfo t08668c8c_4 __asm__("d_09ce37b0");
extern const char n08668c8c_4[] __asm__("s_095b36e8");
extern const CHBTraceInfo t08668c8c_5 __asm__("d_09ce37a4");
extern const char n08668c8c_5[] __asm__("s_095b3738");
extern const CHBTraceInfo t08668c8c_6 __asm__("d_09ce3798");
extern const char n08668c8c_6[] __asm__("s_095b378c");
extern const CHBTraceInfo t08668c8c_7 __asm__("d_09ce378c");
extern const char n08668c8c_7[] __asm__("s_095b37dc");
extern const CHBTraceInfo t08668c8c_8 __asm__("d_09ce3780");
extern const char n08668c8c_8[] __asm__("s_095b3830");
extern const CHBTraceInfo t08668c8c_9 __asm__("d_09ce3774");
extern const char n08668c8c_9[] __asm__("s_095b3868");
extern const CHBTraceInfo t08668c8c_10 __asm__("d_09ce3768");
extern const char n08668c8c_10[] __asm__("s_095b38a0");
extern const CHBTraceInfo t08668c8c_11 __asm__("d_09ce375c");
extern const char n08668c8c_11[] __asm__("s_095b38dc");
extern const CHBTraceInfo t08668c8c_12 __asm__("d_09ce3750");
extern const char n08668c8c_12[] __asm__("s_095b391c");
extern const CHBTraceInfo t08668c8c_13 __asm__("d_09ce3744");
extern const char n08668c8c_13[] __asm__("s_095b394c");
extern const CHBTraceInfo t08668c8c_14 __asm__("d_09ce3738");
extern const char n08668c8c_14[] __asm__("s_095b3980");
void f08668c8c(int initialize, int priority) __asm__("FUN_08668c8c");

void f08668c8c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08668c8c_0, n08668c8c_0);
    if (int c = g)
        traceInfoInit(&t08668c8c_1, n08668c8c_1);
    if (int c = g)
        traceInfoInit(&t08668c8c_2, n08668c8c_2);
    if (int c = g)
        traceInfoInit(&t08668c8c_3, n08668c8c_3);
    if (int c = g)
        traceInfoInit(&t08668c8c_4, n08668c8c_4);
    if (int c = g)
        traceInfoInit(&t08668c8c_5, n08668c8c_5);
    if (int c = g)
        traceInfoInit(&t08668c8c_6, n08668c8c_6);
    if (int c = g)
        traceInfoInit(&t08668c8c_7, n08668c8c_7);
    if (int c = g)
        traceInfoInit(&t08668c8c_8, n08668c8c_8);
    if (int c = g)
        traceInfoInit(&t08668c8c_9, n08668c8c_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08668c8c_10, n08668c8c_10);
    if (int c = g)
        traceInfoInit(&t08668c8c_11, n08668c8c_11);
    if (int c = g)
        traceInfoInit(&t08668c8c_12, n08668c8c_12);
    if (int c = g)
        traceInfoInit(&t08668c8c_13, n08668c8c_13);
    if (int c = g)
        traceInfoInit(&t08668c8c_14, n08668c8c_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08668c8c_14);
    if (int c = g)
        traceInfoFini(&t08668c8c_13);
    if (int c = g)
        traceInfoFini(&t08668c8c_12);
    if (int c = g)
        traceInfoFini(&t08668c8c_11);
    if (int c = g)
        traceInfoFini(&t08668c8c_10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08668c8c_9);
    if (int c = g)
        traceInfoFini(&t08668c8c_8);
    if (int c = g)
        traceInfoFini(&t08668c8c_7);
    if (int c = g)
        traceInfoFini(&t08668c8c_6);
    if (int c = g)
        traceInfoFini(&t08668c8c_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08668c8c_4);
    if (int c = g)
        traceInfoFini(&t08668c8c_3);
    if (int c = g)
        traceInfoFini(&t08668c8c_2);
    if (int c = g)
        traceInfoFini(&t08668c8c_1);
    if (int c = g)
        traceInfoFini(&t08668c8c_0);
}

