/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo t0869d6d8_0 __asm__("d_09ce4908");
extern const char n0869d6d8_0[] __asm__("s_095bee64");
extern const CHBTraceInfo t0869d6d8_1 __asm__("d_09ce48fc");
extern const char n0869d6d8_1[] __asm__("s_095beeb0");
extern const CHBTraceInfo t0869d6d8_2 __asm__("d_09ce48f0");
extern const char n0869d6d8_2[] __asm__("s_095bef00");
extern const CHBTraceInfo t0869d6d8_3 __asm__("d_09ce48e4");
extern const char n0869d6d8_3[] __asm__("s_095bef44");
extern const CHBTraceInfo t0869d6d8_4 __asm__("d_09ce48d8");
extern const char n0869d6d8_4[] __asm__("s_095bef84");
extern const CHBTraceInfo t0869d6d8_5 __asm__("d_09ce48cc");
extern const char n0869d6d8_5[] __asm__("s_095befc8");
extern const CHBTraceInfo t0869d6d8_6 __asm__("d_09ce48c0");
extern const char n0869d6d8_6[] __asm__("s_095bf008");
extern const CHBTraceInfo t0869d6d8_7 __asm__("d_09ce48b4");
extern const char n0869d6d8_7[] __asm__("s_095bf044");
extern const CHBTraceInfo t0869d6d8_8 __asm__("d_09ce48a8");
extern const char n0869d6d8_8[] __asm__("s_095bf084");
extern const CHBTraceInfo t0869d6d8_9 __asm__("d_09ce489c");
extern const char n0869d6d8_9[] __asm__("s_095bf0c0");
extern const CHBTraceInfo t0869d6d8_10 __asm__("d_09ce4890");
extern const char n0869d6d8_10[] __asm__("s_095bf104");
extern const CHBTraceInfo t0869d6d8_11 __asm__("d_09ce4884");
extern const char n0869d6d8_11[] __asm__("s_095bf154");
extern const CHBTraceInfo t0869d6d8_12 __asm__("d_09ce4878");
extern const char n0869d6d8_12[] __asm__("s_095bf194");
extern const CHBTraceInfo t0869d6d8_13 __asm__("d_09ce486c");
extern const char n0869d6d8_13[] __asm__("s_095bf1dc");
extern const CHBTraceInfo t0869d6d8_14 __asm__("d_09ce4860");
extern const char n0869d6d8_14[] __asm__("s_095bf224");
void f0869d6d8(int initialize, int priority) __asm__("FUN_0869d6d8");

void f0869d6d8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0869d6d8_0, n0869d6d8_0);
    if (int c = g)
        traceInfoInit(&t0869d6d8_1, n0869d6d8_1);
    if (int c = g)
        traceInfoInit(&t0869d6d8_2, n0869d6d8_2);
    if (int c = g)
        traceInfoInit(&t0869d6d8_3, n0869d6d8_3);
    if (int c = g)
        traceInfoInit(&t0869d6d8_4, n0869d6d8_4);
    if (int c = g)
        traceInfoInit(&t0869d6d8_5, n0869d6d8_5);
    if (int c = g)
        traceInfoInit(&t0869d6d8_6, n0869d6d8_6);
    if (int c = g)
        traceInfoInit(&t0869d6d8_7, n0869d6d8_7);
    if (int c = g)
        traceInfoInit(&t0869d6d8_8, n0869d6d8_8);
    if (int c = g)
        traceInfoInit(&t0869d6d8_9, n0869d6d8_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0869d6d8_10, n0869d6d8_10);
    if (int c = g)
        traceInfoInit(&t0869d6d8_11, n0869d6d8_11);
    if (int c = g)
        traceInfoInit(&t0869d6d8_12, n0869d6d8_12);
    if (int c = g)
        traceInfoInit(&t0869d6d8_13, n0869d6d8_13);
    if (int c = g)
        traceInfoInit(&t0869d6d8_14, n0869d6d8_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0869d6d8_14);
    if (int c = g)
        traceInfoFini(&t0869d6d8_13);
    if (int c = g)
        traceInfoFini(&t0869d6d8_12);
    if (int c = g)
        traceInfoFini(&t0869d6d8_11);
    if (int c = g)
        traceInfoFini(&t0869d6d8_10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0869d6d8_9);
    if (int c = g)
        traceInfoFini(&t0869d6d8_8);
    if (int c = g)
        traceInfoFini(&t0869d6d8_7);
    if (int c = g)
        traceInfoFini(&t0869d6d8_6);
    if (int c = g)
        traceInfoFini(&t0869d6d8_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0869d6d8_4);
    if (int c = g)
        traceInfoFini(&t0869d6d8_3);
    if (int c = g)
        traceInfoFini(&t0869d6d8_2);
    if (int c = g)
        traceInfoFini(&t0869d6d8_1);
    if (int c = g)
        traceInfoFini(&t0869d6d8_0);
}

extern const CHBTraceInfo t0869eb38_0 __asm__("d_09ce4970");
extern const char n0869eb38_0[] __asm__("s_095bf558");
extern const CHBTraceInfo t0869eb38_1 __asm__("d_09ce4964");
extern const char n0869eb38_1[] __asm__("s_095bf5a4");
extern const CHBTraceInfo t0869eb38_2 __asm__("d_09ce4958");
extern const char n0869eb38_2[] __asm__("s_095bf5f4");
extern const CHBTraceInfo t0869eb38_3 __asm__("d_09ce494c");
extern const char n0869eb38_3[] __asm__("s_095bf62c");
extern const CHBTraceInfo t0869eb38_4 __asm__("d_09ce4940");
extern const char n0869eb38_4[] __asm__("s_095bf670");
extern const CHBTraceInfo t0869eb38_5 __asm__("d_09ce4934");
extern const char n0869eb38_5[] __asm__("s_095bf6b0");
extern const CHBTraceInfo t0869eb38_6 __asm__("d_09ce4928");
extern const char n0869eb38_6[] __asm__("s_095bf6f0");
extern const CHBTraceInfo t0869eb38_7 __asm__("d_09ce491c");
extern const char n0869eb38_7[] __asm__("s_095bf744");
void f0869eb38(int initialize, int priority) __asm__("FUN_0869eb38");

void f0869eb38(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0869eb38_0, n0869eb38_0);
    if (int c = g)
        traceInfoInit(&t0869eb38_1, n0869eb38_1);
    if (int c = g)
        traceInfoInit(&t0869eb38_2, n0869eb38_2);
    if (int c = g)
        traceInfoInit(&t0869eb38_3, n0869eb38_3);
    if (int c = g)
        traceInfoInit(&t0869eb38_4, n0869eb38_4);
    if (int c = g)
        traceInfoInit(&t0869eb38_5, n0869eb38_5);
    if (int c = g)
        traceInfoInit(&t0869eb38_6, n0869eb38_6);
    if (int c = g)
        traceInfoInit(&t0869eb38_7, n0869eb38_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0869eb38_7);
    if (int c = g)
        traceInfoFini(&t0869eb38_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0869eb38_5);
    if (int c = g)
        traceInfoFini(&t0869eb38_4);
    if (int c = g)
        traceInfoFini(&t0869eb38_3);
    if (int c = g)
        traceInfoFini(&t0869eb38_2);
    if (int c = g)
        traceInfoFini(&t0869eb38_1);
    if (int c = g)
        traceInfoFini(&t0869eb38_0);
}

extern const CHBTraceInfo t086a9d4c_0 __asm__("d_09ce4bfc");
extern const char n086a9d4c_0[] __asm__("s_095c1e30");
extern const CHBTraceInfo t086a9d4c_1 __asm__("d_09ce4bf0");
extern const char n086a9d4c_1[] __asm__("s_095c1e68");
extern const CHBTraceInfo t086a9d4c_2 __asm__("d_09ce4be4");
extern const char n086a9d4c_2[] __asm__("s_095c1ea0");
extern const CHBTraceInfo t086a9d4c_3 __asm__("d_09ce4bd8");
extern const char n086a9d4c_3[] __asm__("s_095c1ee0");
void f086a9d4c(int initialize, int priority) __asm__("FUN_086a9d4c");

void f086a9d4c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086a9d4c_0, n086a9d4c_0);
    if (int c = g)
        traceInfoInit(&t086a9d4c_1, n086a9d4c_1);
    if (int c = g)
        traceInfoInit(&t086a9d4c_2, n086a9d4c_2);
    if (int c = g)
        traceInfoInit(&t086a9d4c_3, n086a9d4c_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086a9d4c_3);
    if (int c = g)
        traceInfoFini(&t086a9d4c_2);
    if (int c = g)
        traceInfoFini(&t086a9d4c_1);
    if (int c = g)
        traceInfoFini(&t086a9d4c_0);
}

extern const CHBTraceInfo t086acec8_0 __asm__("d_09ce4cfc");
extern const char n086acec8_0[] __asm__("s_095c2b64");
extern const CHBTraceInfo t086acec8_1 __asm__("d_09ce4cf0");
extern const char n086acec8_1[] __asm__("s_095c2b94");
extern const CHBTraceInfo t086acec8_2 __asm__("d_09ce4ce4");
extern const char n086acec8_2[] __asm__("s_095c2bc4");
extern const CHBTraceInfo t086acec8_3 __asm__("d_09ce4cd8");
extern const char n086acec8_3[] __asm__("s_095c2c08");
extern const CHBTraceInfo t086acec8_4 __asm__("d_09ce4ccc");
extern const char n086acec8_4[] __asm__("s_095c2c44");
extern const CHBTraceInfo t086acec8_5 __asm__("d_09ce4cc0");
extern const char n086acec8_5[] __asm__("s_095c2c94");
extern const CHBTraceInfo t086acec8_6 __asm__("d_09ce4cb4");
extern const char n086acec8_6[] __asm__("s_095c2cd0");
extern const CHBTraceInfo t086acec8_7 __asm__("d_09ce4ca8");
extern const char n086acec8_7[] __asm__("s_095c2d00");
extern const CHBTraceInfo t086acec8_8 __asm__("d_09ce4c9c");
extern const char n086acec8_8[] __asm__("s_095c2d38");
extern const CHBTraceInfo t086acec8_9 __asm__("d_09ce4c90");
extern const char n086acec8_9[] __asm__("s_095c2d70");
extern const CHBTraceInfo t086acec8_10 __asm__("d_09ce4c84");
extern const char n086acec8_10[] __asm__("s_095c2da8");
extern const CHBTraceInfo t086acec8_11 __asm__("d_09ce4c78");
extern const char n086acec8_11[] __asm__("s_095c2df4");
extern const CHBTraceInfo t086acec8_12 __asm__("d_09ce4c6c");
extern const char n086acec8_12[] __asm__("s_095c2e34");
extern const CHBTraceInfo t086acec8_13 __asm__("d_09ce4c60");
extern const char n086acec8_13[] __asm__("s_095c2e6c");
void f086acec8(int initialize, int priority) __asm__("FUN_086acec8");

void f086acec8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086acec8_0, n086acec8_0);
    if (int c = g)
        traceInfoInit(&t086acec8_1, n086acec8_1);
    if (int c = g)
        traceInfoInit(&t086acec8_2, n086acec8_2);
    if (int c = g)
        traceInfoInit(&t086acec8_3, n086acec8_3);
    if (int c = g)
        traceInfoInit(&t086acec8_4, n086acec8_4);
    if (int c = g)
        traceInfoInit(&t086acec8_5, n086acec8_5);
    if (int c = g)
        traceInfoInit(&t086acec8_6, n086acec8_6);
    if (int c = g)
        traceInfoInit(&t086acec8_7, n086acec8_7);
    if (int c = g)
        traceInfoInit(&t086acec8_8, n086acec8_8);
    if (int c = g)
        traceInfoInit(&t086acec8_9, n086acec8_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086acec8_10, n086acec8_10);
    if (int c = g)
        traceInfoInit(&t086acec8_11, n086acec8_11);
    if (int c = g)
        traceInfoInit(&t086acec8_12, n086acec8_12);
    if (int c = g)
        traceInfoInit(&t086acec8_13, n086acec8_13);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086acec8_13);
    if (int c = g)
        traceInfoFini(&t086acec8_12);
    if (int c = g)
        traceInfoFini(&t086acec8_11);
    if (int c = g)
        traceInfoFini(&t086acec8_10);
    if (int c = g)
        traceInfoFini(&t086acec8_9);
    if (int c = g)
        traceInfoFini(&t086acec8_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086acec8_7);
    if (int c = g)
        traceInfoFini(&t086acec8_6);
    if (int c = g)
        traceInfoFini(&t086acec8_5);
    if (int c = g)
        traceInfoFini(&t086acec8_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086acec8_3);
    if (int c = g)
        traceInfoFini(&t086acec8_2);
    if (int c = g)
        traceInfoFini(&t086acec8_1);
    if (int c = g)
        traceInfoFini(&t086acec8_0);
}

extern const CHBTraceInfo t086afa44_0 __asm__("d_09ce4e10");
extern const char n086afa44_0[] __asm__("s_095c3fd4");
extern const CHBTraceInfo t086afa44_1 __asm__("d_09ce4e04");
extern const char n086afa44_1[] __asm__("s_095c3ff8");
extern const CHBTraceInfo t086afa44_2 __asm__("d_09ce4df8");
extern const char n086afa44_2[] __asm__("s_095c402c");
void f086afa44(int initialize, int priority) __asm__("FUN_086afa44");

void f086afa44(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086afa44_0, n086afa44_0);
    if (int c = g)
        traceInfoInit(&t086afa44_1, n086afa44_1);
    if (int c = g)
        traceInfoInit(&t086afa44_2, n086afa44_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086afa44_2);
    if (int c = g)
        traceInfoFini(&t086afa44_1);
    if (int c = g)
        traceInfoFini(&t086afa44_0);
}

extern const CHBTraceInfo t086b1268_0 __asm__("d_09ce4e98");
extern const char n086b1268_0[] __asm__("s_095c489c");
extern const CHBTraceInfo t086b1268_1 __asm__("d_09ce4e8c");
extern const char n086b1268_1[] __asm__("s_095c48cc");
extern const CHBTraceInfo t086b1268_2 __asm__("d_09ce4e80");
extern const char n086b1268_2[] __asm__("s_095c48f8");
void f086b1268(int initialize, int priority) __asm__("FUN_086b1268");

void f086b1268(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086b1268_0, n086b1268_0);
    if (int c = g)
        traceInfoInit(&t086b1268_1, n086b1268_1);
    if (int c = g)
        traceInfoInit(&t086b1268_2, n086b1268_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086b1268_2);
    if (int c = g)
        traceInfoFini(&t086b1268_1);
    if (int c = g)
        traceInfoFini(&t086b1268_0);
}

extern const CHBTraceInfo t086b5ff4_0 __asm__("d_09ce5098");
extern const char n086b5ff4_0[] __asm__("s_095c59b4");
extern const CHBTraceInfo t086b5ff4_1 __asm__("d_09ce508c");
extern const char n086b5ff4_1[] __asm__("s_095c59f0");
extern const CHBTraceInfo t086b5ff4_2 __asm__("d_09ce5080");
extern const char n086b5ff4_2[] __asm__("s_095c5a2c");
void f086b5ff4(int initialize, int priority) __asm__("FUN_086b5ff4");

void f086b5ff4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086b5ff4_0, n086b5ff4_0);
    if (int c = g)
        traceInfoInit(&t086b5ff4_1, n086b5ff4_1);
    if (int c = g)
        traceInfoInit(&t086b5ff4_2, n086b5ff4_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086b5ff4_2);
    if (int c = g)
        traceInfoFini(&t086b5ff4_1);
    if (int c = g)
        traceInfoFini(&t086b5ff4_0);
}

extern const CHBTraceInfo t086b6d70_0 __asm__("d_09ce50bc");
extern const char n086b6d70_0[] __asm__("s_095c5bb0");
extern const CHBTraceInfo t086b6d70_1 __asm__("d_09ce50b0");
extern const char n086b6d70_1[] __asm__("s_095c5bec");
extern const CHBTraceInfo t086b6d70_2 __asm__("d_09ce50a4");
extern const char n086b6d70_2[] __asm__("s_095c5c28");
void f086b6d70(int initialize, int priority) __asm__("FUN_086b6d70");

void f086b6d70(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086b6d70_0, n086b6d70_0);
    if (int c = g)
        traceInfoInit(&t086b6d70_1, n086b6d70_1);
    if (int c = g)
        traceInfoInit(&t086b6d70_2, n086b6d70_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086b6d70_2);
    if (int c = g)
        traceInfoFini(&t086b6d70_1);
    if (int c = g)
        traceInfoFini(&t086b6d70_0);
}

extern const CHBTraceInfo t086ba1cc_0 __asm__("d_09ce50e0");
extern const char n086ba1cc_0[] __asm__("s_095c5e90");
extern const CHBTraceInfo t086ba1cc_1 __asm__("d_09ce50d4");
extern const char n086ba1cc_1[] __asm__("s_095c5ed0");
extern const CHBTraceInfo t086ba1cc_2 __asm__("d_09ce50c8");
extern const char n086ba1cc_2[] __asm__("s_095c5f10");
void f086ba1cc(int initialize, int priority) __asm__("FUN_086ba1cc");

void f086ba1cc(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086ba1cc_0, n086ba1cc_0);
    if (int c = g)
        traceInfoInit(&t086ba1cc_1, n086ba1cc_1);
    if (int c = g)
        traceInfoInit(&t086ba1cc_2, n086ba1cc_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086ba1cc_2);
    if (int c = g)
        traceInfoFini(&t086ba1cc_1);
    if (int c = g)
        traceInfoFini(&t086ba1cc_0);
}

extern const CHBTraceInfo t086bb068_0 __asm__("d_09ce5104");
extern const char n086bb068_0[] __asm__("s_095c60a0");
extern const CHBTraceInfo t086bb068_1 __asm__("d_09ce50f8");
extern const char n086bb068_1[] __asm__("s_095c60dc");
extern const CHBTraceInfo t086bb068_2 __asm__("d_09ce50ec");
extern const char n086bb068_2[] __asm__("s_095c611c");
void f086bb068(int initialize, int priority) __asm__("FUN_086bb068");

void f086bb068(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086bb068_0, n086bb068_0);
    if (int c = g)
        traceInfoInit(&t086bb068_1, n086bb068_1);
    if (int c = g)
        traceInfoInit(&t086bb068_2, n086bb068_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086bb068_2);
    if (int c = g)
        traceInfoFini(&t086bb068_1);
    if (int c = g)
        traceInfoFini(&t086bb068_0);
}

extern const CHBTraceInfo t086bcb04_0 __asm__("d_09ce5128");
extern const char n086bcb04_0[] __asm__("s_095c6338");
extern const CHBTraceInfo t086bcb04_1 __asm__("d_09ce511c");
extern const char n086bcb04_1[] __asm__("s_095c6378");
extern const CHBTraceInfo t086bcb04_2 __asm__("d_09ce5110");
extern const char n086bcb04_2[] __asm__("s_095c63b8");
void f086bcb04(int initialize, int priority) __asm__("FUN_086bcb04");

void f086bcb04(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086bcb04_0, n086bcb04_0);
    if (int c = g)
        traceInfoInit(&t086bcb04_1, n086bcb04_1);
    if (int c = g)
        traceInfoInit(&t086bcb04_2, n086bcb04_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086bcb04_2);
    if (int c = g)
        traceInfoFini(&t086bcb04_1);
    if (int c = g)
        traceInfoFini(&t086bcb04_0);
}

extern const CHBTraceInfo t086c98ec_0 __asm__("d_09ce5354");
extern const char n086c98ec_0[] __asm__("s_095c7f4c");
extern const CHBTraceInfo t086c98ec_1 __asm__("d_09ce5348");
extern const char n086c98ec_1[] __asm__("s_095c7f88");
extern const CHBTraceInfo t086c98ec_2 __asm__("d_09ce533c");
extern const char n086c98ec_2[] __asm__("s_095c7fc4");
extern const CHBTraceInfo t086c98ec_3 __asm__("d_09ce5330");
extern const char n086c98ec_3[] __asm__("s_095c8000");
extern const CHBTraceInfo t086c98ec_4 __asm__("d_09ce5324");
extern const char n086c98ec_4[] __asm__("s_095c803c");
extern const CHBTraceInfo t086c98ec_5 __asm__("d_09ce5318");
extern const char n086c98ec_5[] __asm__("s_095c807c");
extern const CHBTraceInfo t086c98ec_6 __asm__("d_09ce530c");
extern const char n086c98ec_6[] __asm__("s_095c80bc");
extern const CHBTraceInfo t086c98ec_7 __asm__("d_09ce5300");
extern const char n086c98ec_7[] __asm__("s_095c8100");
extern const CHBTraceInfo t086c98ec_8 __asm__("d_09ce52f4");
extern const char n086c98ec_8[] __asm__("s_095c8148");
extern const CHBTraceInfo t086c98ec_9 __asm__("d_09ce52e8");
extern const char n086c98ec_9[] __asm__("s_095c8198");
extern const CHBTraceInfo t086c98ec_10 __asm__("d_09ce52dc");
extern const char n086c98ec_10[] __asm__("s_095c81dc");
extern const CHBTraceInfo t086c98ec_11 __asm__("d_09ce52d0");
extern const char n086c98ec_11[] __asm__("s_095c8224");
extern const CHBTraceInfo t086c98ec_12 __asm__("d_09ce52c4");
extern const char n086c98ec_12[] __asm__("s_095c826c");
extern const CHBTraceInfo t086c98ec_13 __asm__("d_09ce52b8");
extern const char n086c98ec_13[] __asm__("s_095c82b0");
extern const CHBTraceInfo t086c98ec_14 __asm__("d_09ce52ac");
extern const char n086c98ec_14[] __asm__("s_095c82f8");
extern const CHBTraceInfo t086c98ec_15 __asm__("d_09ce52a0");
extern const char n086c98ec_15[] __asm__("s_095c8340");
void f086c98ec(int initialize, int priority) __asm__("FUN_086c98ec");

void f086c98ec(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086c98ec_0, n086c98ec_0);
    if (int c = g)
        traceInfoInit(&t086c98ec_1, n086c98ec_1);
    if (int c = g)
        traceInfoInit(&t086c98ec_2, n086c98ec_2);
    if (int c = g)
        traceInfoInit(&t086c98ec_3, n086c98ec_3);
    if (int c = g)
        traceInfoInit(&t086c98ec_4, n086c98ec_4);
    if (int c = g)
        traceInfoInit(&t086c98ec_5, n086c98ec_5);
    if (int c = g)
        traceInfoInit(&t086c98ec_6, n086c98ec_6);
    if (int c = g)
        traceInfoInit(&t086c98ec_7, n086c98ec_7);
    if (int c = g)
        traceInfoInit(&t086c98ec_8, n086c98ec_8);
    if (int c = g)
        traceInfoInit(&t086c98ec_9, n086c98ec_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086c98ec_10, n086c98ec_10);
    if (int c = g)
        traceInfoInit(&t086c98ec_11, n086c98ec_11);
    if (int c = g)
        traceInfoInit(&t086c98ec_12, n086c98ec_12);
    if (int c = g)
        traceInfoInit(&t086c98ec_13, n086c98ec_13);
    if (int c = g)
        traceInfoInit(&t086c98ec_14, n086c98ec_14);
    if (int c = g)
        traceInfoInit(&t086c98ec_15, n086c98ec_15);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086c98ec_15);
    if (int c = g)
        traceInfoFini(&t086c98ec_14);
    if (int c = g)
        traceInfoFini(&t086c98ec_13);
    if (int c = g)
        traceInfoFini(&t086c98ec_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086c98ec_11);
    if (int c = g)
        traceInfoFini(&t086c98ec_10);
    if (int c = g)
        traceInfoFini(&t086c98ec_9);
    if (int c = g)
        traceInfoFini(&t086c98ec_8);
    if (int c = g)
        traceInfoFini(&t086c98ec_7);
    if (int c = g)
        traceInfoFini(&t086c98ec_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086c98ec_5);
    if (int c = g)
        traceInfoFini(&t086c98ec_4);
    if (int c = g)
        traceInfoFini(&t086c98ec_3);
    if (int c = g)
        traceInfoFini(&t086c98ec_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086c98ec_1);
    if (int c = g)
        traceInfoFini(&t086c98ec_0);
}

extern const CHBTraceInfo t086cae68_0 __asm__("d_09ce53f0");
extern const char n086cae68_0[] __asm__("s_095c86c8");
extern const CHBTraceInfo t086cae68_1 __asm__("d_09ce53e4");
extern const char n086cae68_1[] __asm__("s_095c86fc");
extern const CHBTraceInfo t086cae68_2 __asm__("d_09ce53d8");
extern const char n086cae68_2[] __asm__("s_095c8740");
extern const CHBTraceInfo t086cae68_3 __asm__("d_09ce53cc");
extern const char n086cae68_3[] __asm__("s_095c8788");
extern const CHBTraceInfo t086cae68_4 __asm__("d_09ce53c0");
extern const char n086cae68_4[] __asm__("s_095c87c4");
extern const CHBTraceInfo t086cae68_5 __asm__("d_09ce53b4");
extern const char n086cae68_5[] __asm__("s_095c8804");
extern const CHBTraceInfo t086cae68_6 __asm__("d_09ce53a8");
extern const char n086cae68_6[] __asm__("s_095c8838");
extern const CHBTraceInfo t086cae68_7 __asm__("d_09ce539c");
extern const char n086cae68_7[] __asm__("s_095c8870");
extern const CHBTraceInfo t086cae68_8 __asm__("d_09ce5390");
extern const char n086cae68_8[] __asm__("s_095c88a8");
extern const CHBTraceInfo t086cae68_9 __asm__("d_09ce5384");
extern const char n086cae68_9[] __asm__("s_095c88dc");
extern const CHBTraceInfo t086cae68_10 __asm__("d_09ce5378");
extern const char n086cae68_10[] __asm__("s_095c8914");
extern const CHBTraceInfo t086cae68_11 __asm__("d_09ce536c");
extern const char n086cae68_11[] __asm__("s_095c8954");
extern const CHBTraceInfo t086cae68_12 __asm__("d_09ce5360");
extern const char n086cae68_12[] __asm__("s_095c899c");
void f086cae68(int initialize, int priority) __asm__("FUN_086cae68");

void f086cae68(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086cae68_0, n086cae68_0);
    if (int c = g)
        traceInfoInit(&t086cae68_1, n086cae68_1);
    if (int c = g)
        traceInfoInit(&t086cae68_2, n086cae68_2);
    if (int c = g)
        traceInfoInit(&t086cae68_3, n086cae68_3);
    if (int c = g)
        traceInfoInit(&t086cae68_4, n086cae68_4);
    if (int c = g)
        traceInfoInit(&t086cae68_5, n086cae68_5);
    if (int c = g)
        traceInfoInit(&t086cae68_6, n086cae68_6);
    if (int c = g)
        traceInfoInit(&t086cae68_7, n086cae68_7);
    if (int c = g)
        traceInfoInit(&t086cae68_8, n086cae68_8);
    if (int c = g)
        traceInfoInit(&t086cae68_9, n086cae68_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086cae68_10, n086cae68_10);
    if (int c = g)
        traceInfoInit(&t086cae68_11, n086cae68_11);
    if (int c = g)
        traceInfoInit(&t086cae68_12, n086cae68_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086cae68_12);
    if (int c = g)
        traceInfoFini(&t086cae68_11);
    if (int c = g)
        traceInfoFini(&t086cae68_10);
    if (int c = g)
        traceInfoFini(&t086cae68_9);
    if (int c = g)
        traceInfoFini(&t086cae68_8);
    if (int c = g)
        traceInfoFini(&t086cae68_7);
    if (int c = g)
        traceInfoFini(&t086cae68_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086cae68_5);
    if (int c = g)
        traceInfoFini(&t086cae68_4);
    if (int c = g)
        traceInfoFini(&t086cae68_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086cae68_2);
    if (int c = g)
        traceInfoFini(&t086cae68_1);
    if (int c = g)
        traceInfoFini(&t086cae68_0);
}

extern const CHBTraceInfo t086cd300_0 __asm__("d_09ce5450");
extern const char n086cd300_0[] __asm__("s_095c8e30");
extern const CHBTraceInfo t086cd300_1 __asm__("d_09ce5444");
extern const char n086cd300_1[] __asm__("s_095c8e6c");
extern const CHBTraceInfo t086cd300_2 __asm__("d_09ce5438");
extern const char n086cd300_2[] __asm__("s_095c8ea0");
extern const CHBTraceInfo t086cd300_3 __asm__("d_09ce542c");
extern const char n086cd300_3[] __asm__("s_095c8ee0");
extern const CHBTraceInfo t086cd300_4 __asm__("d_09ce5420");
extern const char n086cd300_4[] __asm__("s_095c8f28");
extern const CHBTraceInfo t086cd300_5 __asm__("d_09ce5414");
extern const char n086cd300_5[] __asm__("s_095c8f64");
extern const CHBTraceInfo t086cd300_6 __asm__("d_09ce5408");
extern const char n086cd300_6[] __asm__("s_095c8fa0");
extern const CHBTraceInfo t086cd300_7 __asm__("d_09ce53fc");
extern const char n086cd300_7[] __asm__("s_095c8fdc");
void f086cd300(int initialize, int priority) __asm__("FUN_086cd300");

void f086cd300(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086cd300_0, n086cd300_0);
    if (int c = g)
        traceInfoInit(&t086cd300_1, n086cd300_1);
    if (int c = g)
        traceInfoInit(&t086cd300_2, n086cd300_2);
    if (int c = g)
        traceInfoInit(&t086cd300_3, n086cd300_3);
    if (int c = g)
        traceInfoInit(&t086cd300_4, n086cd300_4);
    if (int c = g)
        traceInfoInit(&t086cd300_5, n086cd300_5);
    if (int c = g)
        traceInfoInit(&t086cd300_6, n086cd300_6);
    if (int c = g)
        traceInfoInit(&t086cd300_7, n086cd300_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086cd300_7);
    if (int c = g)
        traceInfoFini(&t086cd300_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086cd300_5);
    if (int c = g)
        traceInfoFini(&t086cd300_4);
    if (int c = g)
        traceInfoFini(&t086cd300_3);
    if (int c = g)
        traceInfoFini(&t086cd300_2);
    if (int c = g)
        traceInfoFini(&t086cd300_1);
    if (int c = g)
        traceInfoFini(&t086cd300_0);
}

extern const CHBTraceInfo t086d5fd4_0 __asm__("d_09ce5628");
extern const char n086d5fd4_0[] __asm__("s_095cb168");
extern const CHBTraceInfo t086d5fd4_1 __asm__("d_09ce561c");
extern const char n086d5fd4_1[] __asm__("s_095cb1a4");
extern const CHBTraceInfo t086d5fd4_2 __asm__("d_09ce5610");
extern const char n086d5fd4_2[] __asm__("s_095cb1d4");
extern const CHBTraceInfo t086d5fd4_3 __asm__("d_09ce5604");
extern const char n086d5fd4_3[] __asm__("s_095cb20c");
void f086d5fd4(int initialize, int priority) __asm__("FUN_086d5fd4");

void f086d5fd4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086d5fd4_0, n086d5fd4_0);
    if (int c = g)
        traceInfoInit(&t086d5fd4_1, n086d5fd4_1);
    if (int c = g)
        traceInfoInit(&t086d5fd4_2, n086d5fd4_2);
    if (int c = g)
        traceInfoInit(&t086d5fd4_3, n086d5fd4_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086d5fd4_3);
    if (int c = g)
        traceInfoFini(&t086d5fd4_2);
    if (int c = g)
        traceInfoFini(&t086d5fd4_1);
    if (int c = g)
        traceInfoFini(&t086d5fd4_0);
}

extern const CHBTraceInfo t086d7564_0 __asm__("d_09ce56c4");
extern const char n086d7564_0[] __asm__("s_095cb7c0");
extern const CHBTraceInfo t086d7564_1 __asm__("d_09ce56b8");
extern const char n086d7564_1[] __asm__("s_095cb800");
extern const CHBTraceInfo t086d7564_2 __asm__("d_09ce56ac");
extern const char n086d7564_2[] __asm__("s_095cb83c");
extern const CHBTraceInfo t086d7564_3 __asm__("d_09ce56a0");
extern const char n086d7564_3[] __asm__("s_095cb878");
extern const CHBTraceInfo t086d7564_4 __asm__("d_09ce5694");
extern const char n086d7564_4[] __asm__("s_095cb8b8");
extern const CHBTraceInfo t086d7564_5 __asm__("d_09ce5688");
extern const char n086d7564_5[] __asm__("s_095cb8fc");
extern const CHBTraceInfo t086d7564_6 __asm__("d_09ce567c");
extern const char n086d7564_6[] __asm__("s_095cb934");
extern const CHBTraceInfo t086d7564_7 __asm__("d_09ce5670");
extern const char n086d7564_7[] __asm__("s_095cb96c");
extern const CHBTraceInfo t086d7564_8 __asm__("d_09ce5664");
extern const char n086d7564_8[] __asm__("s_095cb9a8");
extern const CHBTraceInfo t086d7564_9 __asm__("d_09ce5658");
extern const char n086d7564_9[] __asm__("s_095cb9e8");
extern const CHBTraceInfo t086d7564_10 __asm__("d_09ce564c");
extern const char n086d7564_10[] __asm__("s_095cba20");
extern const CHBTraceInfo t086d7564_11 __asm__("d_09ce5640");
extern const char n086d7564_11[] __asm__("s_095cba60");
extern const CHBTraceInfo t086d7564_12 __asm__("d_09ce5634");
extern const char n086d7564_12[] __asm__("s_095cba9c");
void f086d7564(int initialize, int priority) __asm__("FUN_086d7564");

void f086d7564(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086d7564_0, n086d7564_0);
    if (int c = g)
        traceInfoInit(&t086d7564_1, n086d7564_1);
    if (int c = g)
        traceInfoInit(&t086d7564_2, n086d7564_2);
    if (int c = g)
        traceInfoInit(&t086d7564_3, n086d7564_3);
    if (int c = g)
        traceInfoInit(&t086d7564_4, n086d7564_4);
    if (int c = g)
        traceInfoInit(&t086d7564_5, n086d7564_5);
    if (int c = g)
        traceInfoInit(&t086d7564_6, n086d7564_6);
    if (int c = g)
        traceInfoInit(&t086d7564_7, n086d7564_7);
    if (int c = g)
        traceInfoInit(&t086d7564_8, n086d7564_8);
    if (int c = g)
        traceInfoInit(&t086d7564_9, n086d7564_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086d7564_10, n086d7564_10);
    if (int c = g)
        traceInfoInit(&t086d7564_11, n086d7564_11);
    if (int c = g)
        traceInfoInit(&t086d7564_12, n086d7564_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086d7564_12);
    if (int c = g)
        traceInfoFini(&t086d7564_11);
    if (int c = g)
        traceInfoFini(&t086d7564_10);
    if (int c = g)
        traceInfoFini(&t086d7564_9);
    if (int c = g)
        traceInfoFini(&t086d7564_8);
    if (int c = g)
        traceInfoFini(&t086d7564_7);
    if (int c = g)
        traceInfoFini(&t086d7564_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086d7564_5);
    if (int c = g)
        traceInfoFini(&t086d7564_4);
    if (int c = g)
        traceInfoFini(&t086d7564_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086d7564_2);
    if (int c = g)
        traceInfoFini(&t086d7564_1);
    if (int c = g)
        traceInfoFini(&t086d7564_0);
}

extern const CHBTraceInfo t086d7aa8_0 __asm__("d_09ce56dc");
extern const char n086d7aa8_0[] __asm__("s_095cbc90");
extern const CHBTraceInfo t086d7aa8_1 __asm__("d_09ce56d0");
extern const char n086d7aa8_1[] __asm__("s_095cbcd4");
void f086d7aa8(int initialize, int priority) __asm__("FUN_086d7aa8");

void f086d7aa8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086d7aa8_0, n086d7aa8_0);
    if (int c = g)
        traceInfoInit(&t086d7aa8_1, n086d7aa8_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086d7aa8_1);
    if (int c = g)
        traceInfoFini(&t086d7aa8_0);
}

extern const CHBTraceInfo t086dd894_0 __asm__("d_09ce57a0");
extern const char n086dd894_0[] __asm__("s_095cccf4");
extern const CHBTraceInfo t086dd894_1 __asm__("d_09ce5794");
extern const char n086dd894_1[] __asm__("s_095ccd2c");
extern const CHBTraceInfo t086dd894_2 __asm__("d_09ce5788");
extern const char n086dd894_2[] __asm__("s_095ccd68");
extern const CHBTraceInfo t086dd894_3 __asm__("d_09ce577c");
extern const char n086dd894_3[] __asm__("s_095ccda0");
extern const CHBTraceInfo t086dd894_4 __asm__("d_09ce5770");
extern const char n086dd894_4[] __asm__("s_095ccddc");
extern const CHBTraceInfo t086dd894_5 __asm__("d_09ce5764");
extern const char n086dd894_5[] __asm__("s_095cce24");
extern const CHBTraceInfo t086dd894_6 __asm__("d_09ce5758");
extern const char n086dd894_6[] __asm__("s_095cce58");
extern const CHBTraceInfo t086dd894_7 __asm__("d_09ce574c");
extern const char n086dd894_7[] __asm__("s_095cce94");
extern const CHBTraceInfo t086dd894_8 __asm__("d_09ce5740");
extern const char n086dd894_8[] __asm__("s_095cced0");
extern const CHBTraceInfo t086dd894_9 __asm__("d_09ce5734");
extern const char n086dd894_9[] __asm__("s_095ccf08");
extern const CHBTraceInfo t086dd894_10 __asm__("d_09ce5728");
extern const char n086dd894_10[] __asm__("s_095ccf40");
extern const CHBTraceInfo t086dd894_11 __asm__("d_09ce571c");
extern const char n086dd894_11[] __asm__("s_095ccf7c");
extern const CHBTraceInfo t086dd894_12 __asm__("d_09ce5710");
extern const char n086dd894_12[] __asm__("s_095ccfb8");
void f086dd894(int initialize, int priority) __asm__("FUN_086dd894");

void f086dd894(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086dd894_0, n086dd894_0);
    if (int c = g)
        traceInfoInit(&t086dd894_1, n086dd894_1);
    if (int c = g)
        traceInfoInit(&t086dd894_2, n086dd894_2);
    if (int c = g)
        traceInfoInit(&t086dd894_3, n086dd894_3);
    if (int c = g)
        traceInfoInit(&t086dd894_4, n086dd894_4);
    if (int c = g)
        traceInfoInit(&t086dd894_5, n086dd894_5);
    if (int c = g)
        traceInfoInit(&t086dd894_6, n086dd894_6);
    if (int c = g)
        traceInfoInit(&t086dd894_7, n086dd894_7);
    if (int c = g)
        traceInfoInit(&t086dd894_8, n086dd894_8);
    if (int c = g)
        traceInfoInit(&t086dd894_9, n086dd894_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086dd894_10, n086dd894_10);
    if (int c = g)
        traceInfoInit(&t086dd894_11, n086dd894_11);
    if (int c = g)
        traceInfoInit(&t086dd894_12, n086dd894_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086dd894_12);
    if (int c = g)
        traceInfoFini(&t086dd894_11);
    if (int c = g)
        traceInfoFini(&t086dd894_10);
    if (int c = g)
        traceInfoFini(&t086dd894_9);
    if (int c = g)
        traceInfoFini(&t086dd894_8);
    if (int c = g)
        traceInfoFini(&t086dd894_7);
    if (int c = g)
        traceInfoFini(&t086dd894_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086dd894_5);
    if (int c = g)
        traceInfoFini(&t086dd894_4);
    if (int c = g)
        traceInfoFini(&t086dd894_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086dd894_2);
    if (int c = g)
        traceInfoFini(&t086dd894_1);
    if (int c = g)
        traceInfoFini(&t086dd894_0);
}

extern const CHBTraceInfo t086ddf4c_0 __asm__("d_09ce57bc");
extern const char n086ddf4c_0[] __asm__("s_095cd128");
extern const CHBTraceInfo t086ddf4c_1 __asm__("d_09ce57b0");
extern const char n086ddf4c_1[] __asm__("s_095cd150");
void f086ddf4c(int initialize, int priority) __asm__("FUN_086ddf4c");

void f086ddf4c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086ddf4c_0, n086ddf4c_0);
    if (int c = g)
        traceInfoInit(&t086ddf4c_1, n086ddf4c_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086ddf4c_1);
    if (int c = g)
        traceInfoFini(&t086ddf4c_0);
}

extern const CHBTraceInfo t086ebfb8_0 __asm__("d_09cf58fc");
extern const char n086ebfb8_0[] __asm__("s_095cf154");
extern const CHBTraceInfo t086ebfb8_1 __asm__("d_09cf58f0");
extern const char n086ebfb8_1[] __asm__("s_095cf184");
extern const CHBTraceInfo t086ebfb8_2 __asm__("d_09cf58e4");
extern const char n086ebfb8_2[] __asm__("s_095cf1b8");
extern const CHBTraceInfo t086ebfb8_3 __asm__("d_09cf58d8");
extern const char n086ebfb8_3[] __asm__("s_095cf1ec");
extern const CHBTraceInfo t086ebfb8_4 __asm__("d_09cf58cc");
extern const char n086ebfb8_4[] __asm__("s_095cf220");
extern const CHBTraceInfo t086ebfb8_5 __asm__("d_09cf58c0");
extern const char n086ebfb8_5[] __asm__("s_095cf258");
extern const CHBTraceInfo t086ebfb8_6 __asm__("d_09cf58b4");
extern const char n086ebfb8_6[] __asm__("s_095cf288");
void f086ebfb8(int initialize, int priority) __asm__("FUN_086ebfb8");

void f086ebfb8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086ebfb8_0, n086ebfb8_0);
    if (int c = g)
        traceInfoInit(&t086ebfb8_1, n086ebfb8_1);
    if (int c = g)
        traceInfoInit(&t086ebfb8_2, n086ebfb8_2);
    if (int c = g)
        traceInfoInit(&t086ebfb8_3, n086ebfb8_3);
    if (int c = g)
        traceInfoInit(&t086ebfb8_4, n086ebfb8_4);
    if (int c = g)
        traceInfoInit(&t086ebfb8_5, n086ebfb8_5);
    if (int c = g)
        traceInfoInit(&t086ebfb8_6, n086ebfb8_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086ebfb8_6);
    if (int c = g)
        traceInfoFini(&t086ebfb8_5);
    if (int c = g)
        traceInfoFini(&t086ebfb8_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086ebfb8_3);
    if (int c = g)
        traceInfoFini(&t086ebfb8_2);
    if (int c = g)
        traceInfoFini(&t086ebfb8_1);
    if (int c = g)
        traceInfoFini(&t086ebfb8_0);
}

extern const CHBTraceInfo t086edd44_0 __asm__("d_09cf5944");
extern const char n086edd44_0[] __asm__("s_095cf848");
extern const CHBTraceInfo t086edd44_1 __asm__("d_09cf5938");
extern const char n086edd44_1[] __asm__("s_095cf87c");
extern const CHBTraceInfo t086edd44_2 __asm__("d_09cf592c");
extern const char n086edd44_2[] __asm__("s_095cf8ac");
extern const CHBTraceInfo t086edd44_3 __asm__("d_09cf5920");
extern const char n086edd44_3[] __asm__("s_095cf8dc");
void f086edd44(int initialize, int priority) __asm__("FUN_086edd44");

void f086edd44(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086edd44_0, n086edd44_0);
    if (int c = g)
        traceInfoInit(&t086edd44_1, n086edd44_1);
    if (int c = g)
        traceInfoInit(&t086edd44_2, n086edd44_2);
    if (int c = g)
        traceInfoInit(&t086edd44_3, n086edd44_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086edd44_3);
    if (int c = g)
        traceInfoFini(&t086edd44_2);
    if (int c = g)
        traceInfoFini(&t086edd44_1);
    if (int c = g)
        traceInfoFini(&t086edd44_0);
}

extern const CHBTraceInfo t086ee7bc_0 __asm__("d_09cf595c");
extern const char n086ee7bc_0[] __asm__("s_095cfb90");
extern const CHBTraceInfo t086ee7bc_1 __asm__("d_09cf5950");
extern const char n086ee7bc_1[] __asm__("s_095cfbc8");
void f086ee7bc(int initialize, int priority) __asm__("FUN_086ee7bc");

void f086ee7bc(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086ee7bc_0, n086ee7bc_0);
    if (int c = g)
        traceInfoInit(&t086ee7bc_1, n086ee7bc_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086ee7bc_1);
    if (int c = g)
        traceInfoFini(&t086ee7bc_0);
}

extern const CHBTraceInfo t086eec1c_0 __asm__("d_09cf5980");
extern const char n086eec1c_0[] __asm__("s_095cfd48");
extern const CHBTraceInfo t086eec1c_1 __asm__("d_09cf5974");
extern const char n086eec1c_1[] __asm__("s_095cfd74");
extern const CHBTraceInfo t086eec1c_2 __asm__("d_09cf5968");
extern const char n086eec1c_2[] __asm__("s_095cfda4");
void f086eec1c(int initialize, int priority) __asm__("FUN_086eec1c");

void f086eec1c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086eec1c_0, n086eec1c_0);
    if (int c = g)
        traceInfoInit(&t086eec1c_1, n086eec1c_1);
    if (int c = g)
        traceInfoInit(&t086eec1c_2, n086eec1c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086eec1c_2);
    if (int c = g)
        traceInfoFini(&t086eec1c_1);
    if (int c = g)
        traceInfoFini(&t086eec1c_0);
}

extern const CHBTraceInfo t086ef138_0 __asm__("d_09cf59a4");
extern const char n086ef138_0[] __asm__("s_095cff98");
extern const CHBTraceInfo t086ef138_1 __asm__("d_09cf5998");
extern const char n086ef138_1[] __asm__("s_095cffcc");
extern const CHBTraceInfo t086ef138_2 __asm__("d_09cf598c");
extern const char n086ef138_2[] __asm__("s_095cfffc");
void f086ef138(int initialize, int priority) __asm__("FUN_086ef138");

void f086ef138(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086ef138_0, n086ef138_0);
    if (int c = g)
        traceInfoInit(&t086ef138_1, n086ef138_1);
    if (int c = g)
        traceInfoInit(&t086ef138_2, n086ef138_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086ef138_2);
    if (int c = g)
        traceInfoFini(&t086ef138_1);
    if (int c = g)
        traceInfoFini(&t086ef138_0);
}

extern const CHBTraceInfo t086f1058_0 __asm__("d_09cf5b74");
extern const char n086f1058_0[] __asm__("s_095d0b40");
extern const CHBTraceInfo t086f1058_1 __asm__("d_09cf5b68");
extern const char n086f1058_1[] __asm__("s_095d0b80");
extern const CHBTraceInfo t086f1058_2 __asm__("d_09cf5b5c");
extern const char n086f1058_2[] __asm__("s_095d0bc4");
extern const CHBTraceInfo t086f1058_3 __asm__("d_09cf5b50");
extern const char n086f1058_3[] __asm__("s_095d0c0c");
extern const CHBTraceInfo t086f1058_4 __asm__("d_09cf5b44");
extern const char n086f1058_4[] __asm__("s_095d0c60");
extern const CHBTraceInfo t086f1058_5 __asm__("d_09cf5b38");
extern const char n086f1058_5[] __asm__("s_095d0ca8");
void f086f1058(int initialize, int priority) __asm__("FUN_086f1058");

void f086f1058(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086f1058_0, n086f1058_0);
    if (int c = g)
        traceInfoInit(&t086f1058_1, n086f1058_1);
    if (int c = g)
        traceInfoInit(&t086f1058_2, n086f1058_2);
    if (int c = g)
        traceInfoInit(&t086f1058_3, n086f1058_3);
    if (int c = g)
        traceInfoInit(&t086f1058_4, n086f1058_4);
    if (int c = g)
        traceInfoInit(&t086f1058_5, n086f1058_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086f1058_5);
    if (int c = g)
        traceInfoFini(&t086f1058_4);
    if (int c = g)
        traceInfoFini(&t086f1058_3);
    if (int c = g)
        traceInfoFini(&t086f1058_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086f1058_1);
    if (int c = g)
        traceInfoFini(&t086f1058_0);
}

extern const CHBTraceInfo t086f4228_0 __asm__("d_09cf5bbc");
extern const char n086f4228_0[] __asm__("s_095d1c90");
extern const CHBTraceInfo t086f4228_1 __asm__("d_09cf5bb0");
extern const char n086f4228_1[] __asm__("s_095d1cc0");
extern const CHBTraceInfo t086f4228_2 __asm__("d_09cf5ba4");
extern const char n086f4228_2[] __asm__("s_095d1cf0");
extern const CHBTraceInfo t086f4228_3 __asm__("d_09cf5b98");
extern const char n086f4228_3[] __asm__("s_095d1d2c");
extern const CHBTraceInfo t086f4228_4 __asm__("d_09cf5b8c");
extern const char n086f4228_4[] __asm__("s_095d1d5c");
extern const CHBTraceInfo t086f4228_5 __asm__("d_09cf5b80");
extern const char n086f4228_5[] __asm__("s_095d1d90");
void f086f4228(int initialize, int priority) __asm__("FUN_086f4228");

void f086f4228(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086f4228_0, n086f4228_0);
    if (int c = g)
        traceInfoInit(&t086f4228_1, n086f4228_1);
    if (int c = g)
        traceInfoInit(&t086f4228_2, n086f4228_2);
    if (int c = g)
        traceInfoInit(&t086f4228_3, n086f4228_3);
    if (int c = g)
        traceInfoInit(&t086f4228_4, n086f4228_4);
    if (int c = g)
        traceInfoInit(&t086f4228_5, n086f4228_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086f4228_5);
    if (int c = g)
        traceInfoFini(&t086f4228_4);
    if (int c = g)
        traceInfoFini(&t086f4228_3);
    if (int c = g)
        traceInfoFini(&t086f4228_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086f4228_1);
    if (int c = g)
        traceInfoFini(&t086f4228_0);
}

extern const CHBTraceInfo t086fc270_0 __asm__("d_09cf5f74");
extern const char n086fc270_0[] __asm__("s_095d4800");
extern const CHBTraceInfo t086fc270_1 __asm__("d_09cf5f68");
extern const char n086fc270_1[] __asm__("s_095d4824");
extern const CHBTraceInfo t086fc270_2 __asm__("d_09cf5f5c");
extern const char n086fc270_2[] __asm__("s_095d4850");
extern const CHBTraceInfo t086fc270_3 __asm__("d_09cf5f50");
extern const char n086fc270_3[] __asm__("s_095d4888");
extern const CHBTraceInfo t086fc270_4 __asm__("d_09cf5f44");
extern const char n086fc270_4[] __asm__("s_095d48bc");
void f086fc270(int initialize, int priority) __asm__("FUN_086fc270");

void f086fc270(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086fc270_0, n086fc270_0);
    if (int c = g)
        traceInfoInit(&t086fc270_1, n086fc270_1);
    if (int c = g)
        traceInfoInit(&t086fc270_2, n086fc270_2);
    if (int c = g)
        traceInfoInit(&t086fc270_3, n086fc270_3);
    if (int c = g)
        traceInfoInit(&t086fc270_4, n086fc270_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086fc270_4);
    if (int c = g)
        traceInfoFini(&t086fc270_3);
    if (int c = g)
        traceInfoFini(&t086fc270_2);
    if (int c = g)
        traceInfoFini(&t086fc270_1);
    if (int c = g)
        traceInfoFini(&t086fc270_0);
}

extern const CHBTraceInfo t086fec44_0 __asm__("d_09cf60a0");
extern const char n086fec44_0[] __asm__("s_095d529c");
extern const CHBTraceInfo t086fec44_1 __asm__("d_09cf6094");
extern const char n086fec44_1[] __asm__("s_095d52c8");
extern const CHBTraceInfo t086fec44_2 __asm__("d_09cf6088");
extern const char n086fec44_2[] __asm__("s_095d52f4");
extern const CHBTraceInfo t086fec44_3 __asm__("d_09cf607c");
extern const char n086fec44_3[] __asm__("s_095d5324");
extern const CHBTraceInfo t086fec44_4 __asm__("d_09cf6070");
extern const char n086fec44_4[] __asm__("s_095d535c");
extern const CHBTraceInfo t086fec44_5 __asm__("d_09cf6064");
extern const char n086fec44_5[] __asm__("s_095d5394");
extern const CHBTraceInfo t086fec44_6 __asm__("d_09cf6058");
extern const char n086fec44_6[] __asm__("s_095d53dc");
extern const CHBTraceInfo t086fec44_7 __asm__("d_09cf604c");
extern const char n086fec44_7[] __asm__("s_095d5404");
extern const CHBTraceInfo t086fec44_8 __asm__("d_09cf6040");
extern const char n086fec44_8[] __asm__("s_095d5430");
extern const CHBTraceInfo t086fec44_9 __asm__("d_09cf6034");
extern const char n086fec44_9[] __asm__("s_095d5468");
extern const CHBTraceInfo t086fec44_10 __asm__("d_09cf6028");
extern const char n086fec44_10[] __asm__("s_095d54a4");
extern const CHBTraceInfo t086fec44_11 __asm__("d_09cf601c");
extern const char n086fec44_11[] __asm__("s_095d54e4");
extern const CHBTraceInfo t086fec44_12 __asm__("d_09cf6010");
extern const char n086fec44_12[] __asm__("s_095d5510");
extern const CHBTraceInfo t086fec44_13 __asm__("d_09cf6004");
extern const char n086fec44_13[] __asm__("s_095d5540");
extern const CHBTraceInfo t086fec44_14 __asm__("d_09cf5ff8");
extern const char n086fec44_14[] __asm__("s_095d5570");
extern const CHBTraceInfo t086fec44_15 __asm__("d_09cf5fec");
extern const char n086fec44_15[] __asm__("s_095d55a8");
void f086fec44(int initialize, int priority) __asm__("FUN_086fec44");

void f086fec44(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086fec44_0, n086fec44_0);
    if (int c = g)
        traceInfoInit(&t086fec44_1, n086fec44_1);
    if (int c = g)
        traceInfoInit(&t086fec44_2, n086fec44_2);
    if (int c = g)
        traceInfoInit(&t086fec44_3, n086fec44_3);
    if (int c = g)
        traceInfoInit(&t086fec44_4, n086fec44_4);
    if (int c = g)
        traceInfoInit(&t086fec44_5, n086fec44_5);
    if (int c = g)
        traceInfoInit(&t086fec44_6, n086fec44_6);
    if (int c = g)
        traceInfoInit(&t086fec44_7, n086fec44_7);
    if (int c = g)
        traceInfoInit(&t086fec44_8, n086fec44_8);
    if (int c = g)
        traceInfoInit(&t086fec44_9, n086fec44_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t086fec44_10, n086fec44_10);
    if (int c = g)
        traceInfoInit(&t086fec44_11, n086fec44_11);
    if (int c = g)
        traceInfoInit(&t086fec44_12, n086fec44_12);
    if (int c = g)
        traceInfoInit(&t086fec44_13, n086fec44_13);
    if (int c = g)
        traceInfoInit(&t086fec44_14, n086fec44_14);
    if (int c = g)
        traceInfoInit(&t086fec44_15, n086fec44_15);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086fec44_15);
    if (int c = g)
        traceInfoFini(&t086fec44_14);
    if (int c = g)
        traceInfoFini(&t086fec44_13);
    if (int c = g)
        traceInfoFini(&t086fec44_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086fec44_11);
    if (int c = g)
        traceInfoFini(&t086fec44_10);
    if (int c = g)
        traceInfoFini(&t086fec44_9);
    if (int c = g)
        traceInfoFini(&t086fec44_8);
    if (int c = g)
        traceInfoFini(&t086fec44_7);
    if (int c = g)
        traceInfoFini(&t086fec44_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086fec44_5);
    if (int c = g)
        traceInfoFini(&t086fec44_4);
    if (int c = g)
        traceInfoFini(&t086fec44_3);
    if (int c = g)
        traceInfoFini(&t086fec44_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t086fec44_1);
    if (int c = g)
        traceInfoFini(&t086fec44_0);
}

