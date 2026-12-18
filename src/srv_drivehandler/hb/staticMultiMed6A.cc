/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms:  */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080507d4");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08050870");


extern const CHBTraceInfo t080649e0_0 __asm__("d_08080a3c");
extern const char n080649e0_0[] __asm__("s_08079bf4");
extern const CHBTraceInfo t080649e0_1 __asm__("d_08080a30");
extern const char n080649e0_1[] __asm__("s_08079c30");
extern const CHBTraceInfo t080649e0_2 __asm__("d_08080a24");
extern const char n080649e0_2[] __asm__("s_08079c6c");
extern const CHBTraceInfo t080649e0_3 __asm__("d_08080a18");
extern const char n080649e0_3[] __asm__("s_08079ca8");
extern const CHBTraceInfo t080649e0_4 __asm__("d_08080a0c");
extern const char n080649e0_4[] __asm__("s_08079cdc");
extern const CHBTraceInfo t080649e0_5 __asm__("d_08080a00");
extern const char n080649e0_5[] __asm__("s_08079d14");
extern const CHBTraceInfo t080649e0_6 __asm__("d_080809f4");
extern const char n080649e0_6[] __asm__("s_08079d4c");
extern const CHBTraceInfo t080649e0_7 __asm__("d_080809e8");
extern const char n080649e0_7[] __asm__("s_08079d84");
extern const CHBTraceInfo t080649e0_8 __asm__("d_080809dc");
extern const char n080649e0_8[] __asm__("s_08079dbc");
extern const CHBTraceInfo t080649e0_9 __asm__("d_080809d0");
extern const char n080649e0_9[] __asm__("s_08079df0");
extern const CHBTraceInfo t080649e0_10 __asm__("d_080809c4");
extern const char n080649e0_10[] __asm__("s_08079e2c");
extern const CHBTraceInfo t080649e0_11 __asm__("d_080809b8");
extern const char n080649e0_11[] __asm__("s_08079e68");
extern const CHBTraceInfo t080649e0_12 __asm__("d_080809ac");
extern const char n080649e0_12[] __asm__("s_08079ea4");
extern const CHBTraceInfo t080649e0_13 __asm__("d_080809a0");
extern const char n080649e0_13[] __asm__("s_08079ee4");
extern const CHBTraceInfo t080649e0_14 __asm__("d_08080994");
extern const char n080649e0_14[] __asm__("s_08079f24");
void f080649e0(int initialize, int priority) __asm__("FUN_080649e0");

void f080649e0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t080649e0_0, n080649e0_0);
    if (int c = g)
        traceInfoInit(&t080649e0_1, n080649e0_1);
    if (int c = g)
        traceInfoInit(&t080649e0_2, n080649e0_2);
    if (int c = g)
        traceInfoInit(&t080649e0_3, n080649e0_3);
    if (int c = g)
        traceInfoInit(&t080649e0_4, n080649e0_4);
    if (int c = g)
        traceInfoInit(&t080649e0_5, n080649e0_5);
    if (int c = g)
        traceInfoInit(&t080649e0_6, n080649e0_6);
    if (int c = g)
        traceInfoInit(&t080649e0_7, n080649e0_7);
    if (int c = g)
        traceInfoInit(&t080649e0_8, n080649e0_8);
    if (int c = g)
        traceInfoInit(&t080649e0_9, n080649e0_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t080649e0_10, n080649e0_10);
    if (int c = g)
        traceInfoInit(&t080649e0_11, n080649e0_11);
    if (int c = g)
        traceInfoInit(&t080649e0_12, n080649e0_12);
    if (int c = g)
        traceInfoInit(&t080649e0_13, n080649e0_13);
    if (int c = g)
        traceInfoInit(&t080649e0_14, n080649e0_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t080649e0_14);
    if (int c = g)
        traceInfoFini(&t080649e0_13);
    if (int c = g)
        traceInfoFini(&t080649e0_12);
    if (int c = g)
        traceInfoFini(&t080649e0_11);
    if (int c = g)
        traceInfoFini(&t080649e0_10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t080649e0_9);
    if (int c = g)
        traceInfoFini(&t080649e0_8);
    if (int c = g)
        traceInfoFini(&t080649e0_7);
    if (int c = g)
        traceInfoFini(&t080649e0_6);
    if (int c = g)
        traceInfoFini(&t080649e0_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t080649e0_4);
    if (int c = g)
        traceInfoFini(&t080649e0_3);
    if (int c = g)
        traceInfoFini(&t080649e0_2);
    if (int c = g)
        traceInfoFini(&t080649e0_1);
    if (int c = g)
        traceInfoFini(&t080649e0_0);
}
