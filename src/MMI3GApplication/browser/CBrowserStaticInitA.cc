/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo trace083a29b0_0 __asm__("d_09cd97e4");
extern const char name083a29b0_0[] __asm__("s_094ea28c");
extern const CHBTraceInfo trace083a29b0_1 __asm__("d_09cd97d8");
extern const char name083a29b0_1[] __asm__("s_094ea2d8");
void staticInit083a29b0(int initialize, int priority) __asm__("FUN_083a29b0");

void staticInit083a29b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace083a29b0_0, name083a29b0_0);
    if (int c = g)
        traceInfoInit(&trace083a29b0_1, name083a29b0_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083a29b0_1);
    if (int c = g)
        traceInfoFini(&trace083a29b0_0);
}

extern const CHBTraceInfo trace083a3118_0 __asm__("d_09cd97fc");
extern const char name083a3118_0[] __asm__("s_094ea7bc");
extern const CHBTraceInfo trace083a3118_1 __asm__("d_09cd97f0");
extern const char name083a3118_1[] __asm__("s_094ea804");
void staticInit083a3118(int initialize, int priority) __asm__("FUN_083a3118");

void staticInit083a3118(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace083a3118_0, name083a3118_0);
    if (int c = g)
        traceInfoInit(&trace083a3118_1, name083a3118_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083a3118_1);
    if (int c = g)
        traceInfoFini(&trace083a3118_0);
}

extern const CHBTraceInfo trace083a369c_0 __asm__("d_09cd9814");
extern const char name083a369c_0[] __asm__("s_094eaa10");
extern const CHBTraceInfo trace083a369c_1 __asm__("d_09cd9808");
extern const char name083a369c_1[] __asm__("s_094eaa48");
void staticInit083a369c(int initialize, int priority) __asm__("FUN_083a369c");

void staticInit083a369c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace083a369c_0, name083a369c_0);
    if (int c = g)
        traceInfoInit(&trace083a369c_1, name083a369c_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083a369c_1);
    if (int c = g)
        traceInfoFini(&trace083a369c_0);
}

extern const CHBTraceInfo trace083aa6bc_0 __asm__("d_09cd9918");
extern const char name083aa6bc_0[] __asm__("s_094ec030");
extern const CHBTraceInfo trace083aa6bc_1 __asm__("d_09cd990c");
extern const char name083aa6bc_1[] __asm__("s_094ec05c");
extern const CHBTraceInfo trace083aa6bc_2 __asm__("d_09cd9900");
extern const char name083aa6bc_2[] __asm__("s_094ec0a0");
void staticInit083aa6bc(int initialize, int priority) __asm__("FUN_083aa6bc");

void staticInit083aa6bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace083aa6bc_0, name083aa6bc_0);
    if (int c = g)
        traceInfoInit(&trace083aa6bc_1, name083aa6bc_1);
    if (int c = g)
        traceInfoInit(&trace083aa6bc_2, name083aa6bc_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083aa6bc_2);
    if (int c = g)
        traceInfoFini(&trace083aa6bc_1);
    if (int c = g)
        traceInfoFini(&trace083aa6bc_0);
}

extern const CHBTraceInfo trace083aba14_0 __asm__("d_09cd993c");
extern const char name083aba14_0[] __asm__("s_094ec42c");
extern const CHBTraceInfo trace083aba14_1 __asm__("d_09cd9930");
extern const char name083aba14_1[] __asm__("s_094ec45c");
extern const CHBTraceInfo trace083aba14_2 __asm__("d_09cd9924");
extern const char name083aba14_2[] __asm__("s_094ec490");
void staticInit083aba14(int initialize, int priority) __asm__("FUN_083aba14");

void staticInit083aba14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace083aba14_0, name083aba14_0);
    if (int c = g)
        traceInfoInit(&trace083aba14_1, name083aba14_1);
    if (int c = g)
        traceInfoInit(&trace083aba14_2, name083aba14_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083aba14_2);
    if (int c = g)
        traceInfoFini(&trace083aba14_1);
    if (int c = g)
        traceInfoFini(&trace083aba14_0);
}

extern const CHBTraceInfo trace08787d1c_0 __asm__("d_09cf88fc");
extern const char name08787d1c_0[] __asm__("s_095f3038");
extern const CHBTraceInfo trace08787d1c_1 __asm__("d_09cf88f0");
extern const char name08787d1c_1[] __asm__("s_095f3084");
extern const CHBTraceInfo trace08787d1c_2 __asm__("d_09cf88e4");
extern const char name08787d1c_2[] __asm__("s_095f30c4");
void staticInit08787d1c(int initialize, int priority) __asm__("FUN_08787d1c");

void staticInit08787d1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace08787d1c_0, name08787d1c_0);
    if (int c = g)
        traceInfoInit(&trace08787d1c_1, name08787d1c_1);
    if (int c = g)
        traceInfoInit(&trace08787d1c_2, name08787d1c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace08787d1c_2);
    if (int c = g)
        traceInfoFini(&trace08787d1c_1);
    if (int c = g)
        traceInfoFini(&trace08787d1c_0);
}

extern const CHBTraceInfo trace087aa1c4_0 __asm__("d_09cf98dc");
extern const char name087aa1c4_0[] __asm__("s_09605ae0");
extern const CHBTraceInfo trace087aa1c4_1 __asm__("d_09cf98d0");
extern const char name087aa1c4_1[] __asm__("s_09605b18");
extern const CHBTraceInfo trace087aa1c4_2 __asm__("d_09cf98c4");
extern const char name087aa1c4_2[] __asm__("s_09605b58");
extern const CHBTraceInfo trace087aa1c4_3 __asm__("d_09cf98b8");
extern const char name087aa1c4_3[] __asm__("s_09605b90");
extern const CHBTraceInfo trace087aa1c4_4 __asm__("d_09cf98ac");
extern const char name087aa1c4_4[] __asm__("s_09605bcc");
extern const CHBTraceInfo trace087aa1c4_5 __asm__("d_09cf98a0");
extern const char name087aa1c4_5[] __asm__("s_09605c18");
extern const CHBTraceInfo trace087aa1c4_6 __asm__("d_09cf9894");
extern const char name087aa1c4_6[] __asm__("s_09605c5c");
extern const CHBTraceInfo trace087aa1c4_7 __asm__("d_09cf9888");
extern const char name087aa1c4_7[] __asm__("s_09605ca8");
extern const CHBTraceInfo trace087aa1c4_8 __asm__("d_09cf987c");
extern const char name087aa1c4_8[] __asm__("s_09605cf4");
extern const CHBTraceInfo trace087aa1c4_9 __asm__("d_09cf9870");
extern const char name087aa1c4_9[] __asm__("s_09605d34");
void staticInit087aa1c4(int initialize, int priority) __asm__("FUN_087aa1c4");

void staticInit087aa1c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace087aa1c4_0, name087aa1c4_0);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_1, name087aa1c4_1);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_2, name087aa1c4_2);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_3, name087aa1c4_3);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_4, name087aa1c4_4);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_5, name087aa1c4_5);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_6, name087aa1c4_6);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_7, name087aa1c4_7);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_8, name087aa1c4_8);
    if (int c = g)
        traceInfoInit(&trace087aa1c4_9, name087aa1c4_9);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace087aa1c4_9);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_8);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_7);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_6);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_5);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_4);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_3);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_2);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_1);
    if (int c = g)
        traceInfoFini(&trace087aa1c4_0);
}

extern const CHBTraceInfo trace087ccc30_0 __asm__("d_09cfa330");
extern const char name087ccc30_0[] __asm__("s_0962533c");
extern const CHBTraceInfo trace087ccc30_1 __asm__("d_09cfa324");
extern const char name087ccc30_1[] __asm__("s_09625380");
extern const CHBTraceInfo trace087ccc30_2 __asm__("d_09cfa318");
extern const char name087ccc30_2[] __asm__("s_096253c8");
extern const CHBTraceInfo trace087ccc30_3 __asm__("d_09cfa30c");
extern const char name087ccc30_3[] __asm__("s_0962540c");
extern const CHBTraceInfo trace087ccc30_4 __asm__("d_09cfa300");
extern const char name087ccc30_4[] __asm__("s_09625454");
extern const CHBTraceInfo trace087ccc30_5 __asm__("d_09cfa2f4");
extern const char name087ccc30_5[] __asm__("s_0962549c");
extern const CHBTraceInfo trace087ccc30_6 __asm__("d_09cfa2e8");
extern const char name087ccc30_6[] __asm__("s_096254f0");
extern const CHBTraceInfo trace087ccc30_7 __asm__("d_09cfa2dc");
extern const char name087ccc30_7[] __asm__("s_09625548");
extern const CHBTraceInfo trace087ccc30_8 __asm__("d_09cfa2d0");
extern const char name087ccc30_8[] __asm__("s_09625590");
extern const CHBTraceInfo trace087ccc30_9 __asm__("d_09cfa2c4");
extern const char name087ccc30_9[] __asm__("s_096255d8");
void staticInit087ccc30(int initialize, int priority) __asm__("FUN_087ccc30");

void staticInit087ccc30(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace087ccc30_0, name087ccc30_0);
    if (int c = g)
        traceInfoInit(&trace087ccc30_1, name087ccc30_1);
    if (int c = g)
        traceInfoInit(&trace087ccc30_2, name087ccc30_2);
    if (int c = g)
        traceInfoInit(&trace087ccc30_3, name087ccc30_3);
    if (int c = g)
        traceInfoInit(&trace087ccc30_4, name087ccc30_4);
    if (int c = g)
        traceInfoInit(&trace087ccc30_5, name087ccc30_5);
    if (int c = g)
        traceInfoInit(&trace087ccc30_6, name087ccc30_6);
    if (int c = g)
        traceInfoInit(&trace087ccc30_7, name087ccc30_7);
    if (int c = g)
        traceInfoInit(&trace087ccc30_8, name087ccc30_8);
    if (int c = g)
        traceInfoInit(&trace087ccc30_9, name087ccc30_9);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace087ccc30_9);
    if (int c = g)
        traceInfoFini(&trace087ccc30_8);
    if (int c = g)
        traceInfoFini(&trace087ccc30_7);
    if (int c = g)
        traceInfoFini(&trace087ccc30_6);
    if (int c = g)
        traceInfoFini(&trace087ccc30_5);
    if (int c = g)
        traceInfoFini(&trace087ccc30_4);
    if (int c = g)
        traceInfoFini(&trace087ccc30_3);
    if (int c = g)
        traceInfoFini(&trace087ccc30_2);
    if (int c = g)
        traceInfoFini(&trace087ccc30_1);
    if (int c = g)
        traceInfoFini(&trace087ccc30_0);
}

extern const CHBTraceInfo trace087d20dc_0 __asm__("d_09cfa4ec");
extern const char name087d20dc_0[] __asm__("s_09627d80");
extern const CHBTraceInfo trace087d20dc_1 __asm__("d_09cfa4e0");
extern const char name087d20dc_1[] __asm__("s_09627db8");
extern const CHBTraceInfo trace087d20dc_2 __asm__("d_09cfa4d4");
extern const char name087d20dc_2[] __asm__("s_09627df4");
void staticInit087d20dc(int initialize, int priority) __asm__("FUN_087d20dc");

void staticInit087d20dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace087d20dc_0, name087d20dc_0);
    if (int c = g)
        traceInfoInit(&trace087d20dc_1, name087d20dc_1);
    if (int c = g)
        traceInfoInit(&trace087d20dc_2, name087d20dc_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace087d20dc_2);
    if (int c = g)
        traceInfoFini(&trace087d20dc_1);
    if (int c = g)
        traceInfoFini(&trace087d20dc_0);
}

