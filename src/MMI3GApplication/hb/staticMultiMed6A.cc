/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo t087adb9c_0 __asm__("d_09cf99d8");
extern const char n087adb9c_0[] __asm__("s_0960868c");
extern const CHBTraceInfo t087adb9c_1 __asm__("d_09cf99cc");
extern const char n087adb9c_1[] __asm__("s_096086d0");
extern const CHBTraceInfo t087adb9c_2 __asm__("d_09cf99c0");
extern const char n087adb9c_2[] __asm__("s_09608714");
extern const CHBTraceInfo t087adb9c_3 __asm__("d_09cf99b4");
extern const char n087adb9c_3[] __asm__("s_09608758");
extern const CHBTraceInfo t087adb9c_4 __asm__("d_09cf99a8");
extern const char n087adb9c_4[] __asm__("s_0960879c");
extern const CHBTraceInfo t087adb9c_5 __asm__("d_09cf999c");
extern const char n087adb9c_5[] __asm__("s_096087e0");
void f087adb9c(int initialize, int priority) __asm__("FUN_087adb9c");

void f087adb9c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087adb9c_0, n087adb9c_0);
    if (int c = g)
        traceInfoInit(&t087adb9c_1, n087adb9c_1);
    if (int c = g)
        traceInfoInit(&t087adb9c_2, n087adb9c_2);
    if (int c = g)
        traceInfoInit(&t087adb9c_3, n087adb9c_3);
    if (int c = g)
        traceInfoInit(&t087adb9c_4, n087adb9c_4);
    if (int c = g)
        traceInfoInit(&t087adb9c_5, n087adb9c_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087adb9c_5);
    if (int c = g)
        traceInfoFini(&t087adb9c_4);
    if (int c = g)
        traceInfoFini(&t087adb9c_3);
    if (int c = g)
        traceInfoFini(&t087adb9c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087adb9c_1);
    if (int c = g)
        traceInfoFini(&t087adb9c_0);
}

extern const CHBTraceInfo t087b23b0_0 __asm__("d_09cf9c14");
extern const char n087b23b0_0[] __asm__("s_0960c0d8");
extern const CHBTraceInfo t087b23b0_1 __asm__("d_09cf9c08");
extern const char n087b23b0_1[] __asm__("s_0960c118");
extern const CHBTraceInfo t087b23b0_2 __asm__("d_09cf9bfc");
extern const char n087b23b0_2[] __asm__("s_0960c158");
extern const CHBTraceInfo t087b23b0_3 __asm__("d_09cf9bf0");
extern const char n087b23b0_3[] __asm__("s_0960c1a4");
extern const CHBTraceInfo t087b23b0_4 __asm__("d_09cf9be4");
extern const char n087b23b0_4[] __asm__("s_0960c1e8");
extern const CHBTraceInfo t087b23b0_5 __asm__("d_09cf9bd8");
extern const char n087b23b0_5[] __asm__("s_0960c234");
extern const CHBTraceInfo t087b23b0_6 __asm__("d_09cf9bcc");
extern const char n087b23b0_6[] __asm__("s_0960c280");
void f087b23b0(int initialize, int priority) __asm__("FUN_087b23b0");

void f087b23b0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087b23b0_0, n087b23b0_0);
    if (int c = g)
        traceInfoInit(&t087b23b0_1, n087b23b0_1);
    if (int c = g)
        traceInfoInit(&t087b23b0_2, n087b23b0_2);
    if (int c = g)
        traceInfoInit(&t087b23b0_3, n087b23b0_3);
    if (int c = g)
        traceInfoInit(&t087b23b0_4, n087b23b0_4);
    if (int c = g)
        traceInfoInit(&t087b23b0_5, n087b23b0_5);
    if (int c = g)
        traceInfoInit(&t087b23b0_6, n087b23b0_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087b23b0_6);
    if (int c = g)
        traceInfoFini(&t087b23b0_5);
    if (int c = g)
        traceInfoFini(&t087b23b0_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087b23b0_3);
    if (int c = g)
        traceInfoFini(&t087b23b0_2);
    if (int c = g)
        traceInfoFini(&t087b23b0_1);
    if (int c = g)
        traceInfoFini(&t087b23b0_0);
}

extern const CHBTraceInfo t0879a740_0 __asm__("d_09cf91a8");
extern const char n0879a740_0[] __asm__("s_095fe154");
extern const CHBTraceInfo t0879a740_1 __asm__("d_09cf919c");
extern const char n0879a740_1[] __asm__("s_095fe18c");
extern const CHBTraceInfo t0879a740_2 __asm__("d_09cf9190");
extern const char n0879a740_2[] __asm__("s_095fe1cc");
extern const CHBTraceInfo t0879a740_3 __asm__("d_09cf9184");
extern const char n0879a740_3[] __asm__("s_095fe204");
extern const CHBTraceInfo t0879a740_4 __asm__("d_09cf9178");
extern const char n0879a740_4[] __asm__("s_095fe240");
extern const CHBTraceInfo t0879a740_5 __asm__("d_09cf916c");
extern const char n0879a740_5[] __asm__("s_095fe28c");
extern const CHBTraceInfo t0879a740_6 __asm__("d_09cf9160");
extern const char n0879a740_6[] __asm__("s_095fe2d0");
extern const CHBTraceInfo t0879a740_7 __asm__("d_09cf9154");
extern const char n0879a740_7[] __asm__("s_095fe31c");
void f0879a740(int initialize, int priority) __asm__("FUN_0879a740");

void f0879a740(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0879a740_0, n0879a740_0);
    if (int c = g)
        traceInfoInit(&t0879a740_1, n0879a740_1);
    if (int c = g)
        traceInfoInit(&t0879a740_2, n0879a740_2);
    if (int c = g)
        traceInfoInit(&t0879a740_3, n0879a740_3);
    if (int c = g)
        traceInfoInit(&t0879a740_4, n0879a740_4);
    if (int c = g)
        traceInfoInit(&t0879a740_5, n0879a740_5);
    if (int c = g)
        traceInfoInit(&t0879a740_6, n0879a740_6);
    if (int c = g)
        traceInfoInit(&t0879a740_7, n0879a740_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879a740_7);
    if (int c = g)
        traceInfoFini(&t0879a740_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879a740_5);
    if (int c = g)
        traceInfoFini(&t0879a740_4);
    if (int c = g)
        traceInfoFini(&t0879a740_3);
    if (int c = g)
        traceInfoFini(&t0879a740_2);
    if (int c = g)
        traceInfoFini(&t0879a740_1);
    if (int c = g)
        traceInfoFini(&t0879a740_0);
}

extern const CHBTraceInfo t087a0de4_0 __asm__("d_09cf94f4");
extern const char n087a0de4_0[] __asm__("s_09601e54");
extern const CHBTraceInfo t087a0de4_1 __asm__("d_09cf94e8");
extern const char n087a0de4_1[] __asm__("s_09601e8c");
extern const CHBTraceInfo t087a0de4_2 __asm__("d_09cf94dc");
extern const char n087a0de4_2[] __asm__("s_09601ecc");
extern const CHBTraceInfo t087a0de4_3 __asm__("d_09cf94d0");
extern const char n087a0de4_3[] __asm__("s_09601f04");
extern const CHBTraceInfo t087a0de4_4 __asm__("d_09cf94c4");
extern const char n087a0de4_4[] __asm__("s_09601f40");
extern const CHBTraceInfo t087a0de4_5 __asm__("d_09cf94b8");
extern const char n087a0de4_5[] __asm__("s_09601f8c");
extern const CHBTraceInfo t087a0de4_6 __asm__("d_09cf94ac");
extern const char n087a0de4_6[] __asm__("s_09601fd0");
extern const CHBTraceInfo t087a0de4_7 __asm__("d_09cf94a0");
extern const char n087a0de4_7[] __asm__("s_0960201c");
void f087a0de4(int initialize, int priority) __asm__("FUN_087a0de4");

void f087a0de4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087a0de4_0, n087a0de4_0);
    if (int c = g)
        traceInfoInit(&t087a0de4_1, n087a0de4_1);
    if (int c = g)
        traceInfoInit(&t087a0de4_2, n087a0de4_2);
    if (int c = g)
        traceInfoInit(&t087a0de4_3, n087a0de4_3);
    if (int c = g)
        traceInfoInit(&t087a0de4_4, n087a0de4_4);
    if (int c = g)
        traceInfoInit(&t087a0de4_5, n087a0de4_5);
    if (int c = g)
        traceInfoInit(&t087a0de4_6, n087a0de4_6);
    if (int c = g)
        traceInfoInit(&t087a0de4_7, n087a0de4_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a0de4_7);
    if (int c = g)
        traceInfoFini(&t087a0de4_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a0de4_5);
    if (int c = g)
        traceInfoFini(&t087a0de4_4);
    if (int c = g)
        traceInfoFini(&t087a0de4_3);
    if (int c = g)
        traceInfoFini(&t087a0de4_2);
    if (int c = g)
        traceInfoFini(&t087a0de4_1);
    if (int c = g)
        traceInfoFini(&t087a0de4_0);
}

extern const CHBTraceInfo t0879e1d0_0 __asm__("d_09cf93c4");
extern const char n0879e1d0_0[] __asm__("s_0960003c");
extern const CHBTraceInfo t0879e1d0_1 __asm__("d_09cf93b8");
extern const char n0879e1d0_1[] __asm__("s_09600074");
extern const CHBTraceInfo t0879e1d0_2 __asm__("d_09cf93ac");
extern const char n0879e1d0_2[] __asm__("s_096000b4");
extern const CHBTraceInfo t0879e1d0_3 __asm__("d_09cf93a0");
extern const char n0879e1d0_3[] __asm__("s_096000ec");
extern const CHBTraceInfo t0879e1d0_4 __asm__("d_09cf9394");
extern const char n0879e1d0_4[] __asm__("s_09600128");
extern const CHBTraceInfo t0879e1d0_5 __asm__("d_09cf9388");
extern const char n0879e1d0_5[] __asm__("s_09600168");
extern const CHBTraceInfo t0879e1d0_6 __asm__("d_09cf937c");
extern const char n0879e1d0_6[] __asm__("s_096001a4");
extern const CHBTraceInfo t0879e1d0_7 __asm__("d_09cf9370");
extern const char n0879e1d0_7[] __asm__("s_096001e4");
extern const CHBTraceInfo t0879e1d0_8 __asm__("d_09cf9364");
extern const char n0879e1d0_8[] __asm__("s_0960021c");
extern const CHBTraceInfo t0879e1d0_9 __asm__("d_09cf9358");
extern const char n0879e1d0_9[] __asm__("s_09600258");
void f0879e1d0(int initialize, int priority) __asm__("FUN_0879e1d0");

void f0879e1d0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0879e1d0_0, n0879e1d0_0);
    if (int c = g)
        traceInfoInit(&t0879e1d0_1, n0879e1d0_1);
    if (int c = g)
        traceInfoInit(&t0879e1d0_2, n0879e1d0_2);
    if (int c = g)
        traceInfoInit(&t0879e1d0_3, n0879e1d0_3);
    if (int c = g)
        traceInfoInit(&t0879e1d0_4, n0879e1d0_4);
    if (int c = g)
        traceInfoInit(&t0879e1d0_5, n0879e1d0_5);
    if (int c = g)
        traceInfoInit(&t0879e1d0_6, n0879e1d0_6);
    if (int c = g)
        traceInfoInit(&t0879e1d0_7, n0879e1d0_7);
    if (int c = g)
        traceInfoInit(&t0879e1d0_8, n0879e1d0_8);
    if (int c = g)
        traceInfoInit(&t0879e1d0_9, n0879e1d0_9);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0879e1d0_9);
    if (int c = g)
        traceInfoFini(&t0879e1d0_8);
    if (int c = g)
        traceInfoFini(&t0879e1d0_7);
    if (int c = g)
        traceInfoFini(&t0879e1d0_6);
    if (int c = g)
        traceInfoFini(&t0879e1d0_5);
    if (int c = g)
        traceInfoFini(&t0879e1d0_4);
    if (int c = g)
        traceInfoFini(&t0879e1d0_3);
    if (int c = g)
        traceInfoFini(&t0879e1d0_2);
    if (int c = g)
        traceInfoFini(&t0879e1d0_1);
    if (int c = g)
        traceInfoFini(&t0879e1d0_0);
}

extern const CHBTraceInfo t0878a180_0 __asm__("d_09cf898c");
extern const char n0878a180_0[] __asm__("s_095f4090");
extern const CHBTraceInfo t0878a180_1 __asm__("d_09cf8980");
extern const char n0878a180_1[] __asm__("s_095f40d4");
extern const CHBTraceInfo t0878a180_2 __asm__("d_09cf8974");
extern const char n0878a180_2[] __asm__("s_095f411c");
extern const CHBTraceInfo t0878a180_3 __asm__("d_09cf8968");
extern const char n0878a180_3[] __asm__("s_095f415c");
extern const CHBTraceInfo t0878a180_4 __asm__("d_09cf895c");
extern const char n0878a180_4[] __asm__("s_095f41a0");
extern const CHBTraceInfo t0878a180_5 __asm__("d_09cf8950");
extern const char n0878a180_5[] __asm__("s_095f41e8");
extern const CHBTraceInfo t0878a180_6 __asm__("d_09cf8944");
extern const char n0878a180_6[] __asm__("s_095f4224");
extern const CHBTraceInfo t0878a180_7 __asm__("d_09cf8938");
extern const char n0878a180_7[] __asm__("s_095f426c");
extern const CHBTraceInfo t0878a180_8 __asm__("d_09cf892c");
extern const char n0878a180_8[] __asm__("s_095f42b4");
extern const CHBTraceInfo t0878a180_9 __asm__("d_09cf8920");
extern const char n0878a180_9[] __asm__("s_095f42fc");
extern const CHBTraceInfo t0878a180_10 __asm__("d_09cf8914");
extern const char n0878a180_10[] __asm__("s_095f4344");
extern const CHBTraceInfo t0878a180_11 __asm__("d_09cf8908");
extern const char n0878a180_11[] __asm__("s_095f438c");
void f0878a180(int initialize, int priority) __asm__("FUN_0878a180");

void f0878a180(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0878a180_0, n0878a180_0);
    if (int c = g)
        traceInfoInit(&t0878a180_1, n0878a180_1);
    if (int c = g)
        traceInfoInit(&t0878a180_2, n0878a180_2);
    if (int c = g)
        traceInfoInit(&t0878a180_3, n0878a180_3);
    if (int c = g)
        traceInfoInit(&t0878a180_4, n0878a180_4);
    if (int c = g)
        traceInfoInit(&t0878a180_5, n0878a180_5);
    if (int c = g)
        traceInfoInit(&t0878a180_6, n0878a180_6);
    if (int c = g)
        traceInfoInit(&t0878a180_7, n0878a180_7);
    if (int c = g)
        traceInfoInit(&t0878a180_8, n0878a180_8);
    if (int c = g)
        traceInfoInit(&t0878a180_9, n0878a180_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0878a180_10, n0878a180_10);
    if (int c = g)
        traceInfoInit(&t0878a180_11, n0878a180_11);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878a180_11);
    if (int c = g)
        traceInfoFini(&t0878a180_10);
    if (int c = g)
        traceInfoFini(&t0878a180_9);
    if (int c = g)
        traceInfoFini(&t0878a180_8);
    if (int c = g)
        traceInfoFini(&t0878a180_7);
    if (int c = g)
        traceInfoFini(&t0878a180_6);
    if (int c = g)
        traceInfoFini(&t0878a180_5);
    if (int c = g)
        traceInfoFini(&t0878a180_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878a180_3);
    if (int c = g)
        traceInfoFini(&t0878a180_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878a180_1);
    if (int c = g)
        traceInfoFini(&t0878a180_0);
}

extern const CHBTraceInfo t087a0930_0 __asm__("d_09cf9494");
extern const char n087a0930_0[] __asm__("s_09601b0c");
extern const CHBTraceInfo t087a0930_1 __asm__("d_09cf9488");
extern const char n087a0930_1[] __asm__("s_09601b44");
extern const CHBTraceInfo t087a0930_2 __asm__("d_09cf947c");
extern const char n087a0930_2[] __asm__("s_09601b80");
extern const CHBTraceInfo t087a0930_3 __asm__("d_09cf9470");
extern const char n087a0930_3[] __asm__("s_09601bbc");
extern const CHBTraceInfo t087a0930_4 __asm__("d_09cf9464");
extern const char n087a0930_4[] __asm__("s_09601bf8");
extern const CHBTraceInfo t087a0930_5 __asm__("d_09cf9458");
extern const char n087a0930_5[] __asm__("s_09601c38");
extern const CHBTraceInfo t087a0930_6 __asm__("d_09cf944c");
extern const char n087a0930_6[] __asm__("s_09601c6c");
extern const CHBTraceInfo t087a0930_7 __asm__("d_09cf9440");
extern const char n087a0930_7[] __asm__("s_09601ca0");
extern const CHBTraceInfo t087a0930_8 __asm__("d_09cf9434");
extern const char n087a0930_8[] __asm__("s_09601cdc");
extern const CHBTraceInfo t087a0930_9 __asm__("d_09cf9428");
extern const char n087a0930_9[] __asm__("s_09601d14");
extern const CHBTraceInfo t087a0930_10 __asm__("d_09cf941c");
extern const char n087a0930_10[] __asm__("s_09601d50");
extern const CHBTraceInfo t087a0930_11 __asm__("d_09cf9410");
extern const char n087a0930_11[] __asm__("s_09601d8c");
void f087a0930(int initialize, int priority) __asm__("FUN_087a0930");

void f087a0930(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087a0930_0, n087a0930_0);
    if (int c = g)
        traceInfoInit(&t087a0930_1, n087a0930_1);
    if (int c = g)
        traceInfoInit(&t087a0930_2, n087a0930_2);
    if (int c = g)
        traceInfoInit(&t087a0930_3, n087a0930_3);
    if (int c = g)
        traceInfoInit(&t087a0930_4, n087a0930_4);
    if (int c = g)
        traceInfoInit(&t087a0930_5, n087a0930_5);
    if (int c = g)
        traceInfoInit(&t087a0930_6, n087a0930_6);
    if (int c = g)
        traceInfoInit(&t087a0930_7, n087a0930_7);
    if (int c = g)
        traceInfoInit(&t087a0930_8, n087a0930_8);
    if (int c = g)
        traceInfoInit(&t087a0930_9, n087a0930_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087a0930_10, n087a0930_10);
    if (int c = g)
        traceInfoInit(&t087a0930_11, n087a0930_11);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a0930_11);
    if (int c = g)
        traceInfoFini(&t087a0930_10);
    if (int c = g)
        traceInfoFini(&t087a0930_9);
    if (int c = g)
        traceInfoFini(&t087a0930_8);
    if (int c = g)
        traceInfoFini(&t087a0930_7);
    if (int c = g)
        traceInfoFini(&t087a0930_6);
    if (int c = g)
        traceInfoFini(&t087a0930_5);
    if (int c = g)
        traceInfoFini(&t087a0930_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a0930_3);
    if (int c = g)
        traceInfoFini(&t087a0930_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a0930_1);
    if (int c = g)
        traceInfoFini(&t087a0930_0);
}

extern const CHBTraceInfo t087b74ec_0 __asm__("d_09cf9dbc");
extern const char n087b74ec_0[] __asm__("s_0960e34c");
extern const CHBTraceInfo t087b74ec_1 __asm__("d_09cf9db0");
extern const char n087b74ec_1[] __asm__("s_0960e3a0");
extern const CHBTraceInfo t087b74ec_2 __asm__("d_09cf9da4");
extern const char n087b74ec_2[] __asm__("s_0960e3e0");
extern const CHBTraceInfo t087b74ec_3 __asm__("d_09cf9d98");
extern const char n087b74ec_3[] __asm__("s_0960e420");
extern const CHBTraceInfo t087b74ec_4 __asm__("d_09cf9d8c");
extern const char n087b74ec_4[] __asm__("s_0960e464");
extern const CHBTraceInfo t087b74ec_5 __asm__("d_09cf9d80");
extern const char n087b74ec_5[] __asm__("s_0960e4b0");
extern const CHBTraceInfo t087b74ec_6 __asm__("d_09cf9d74");
extern const char n087b74ec_6[] __asm__("s_0960e4fc");
extern const CHBTraceInfo t087b74ec_7 __asm__("d_09cf9d68");
extern const char n087b74ec_7[] __asm__("s_0960e540");
extern const CHBTraceInfo t087b74ec_8 __asm__("d_09cf9d5c");
extern const char n087b74ec_8[] __asm__("s_0960e584");
extern const CHBTraceInfo t087b74ec_9 __asm__("d_09cf9d50");
extern const char n087b74ec_9[] __asm__("s_0960e5cc");
extern const CHBTraceInfo t087b74ec_10 __asm__("d_09cf9d44");
extern const char n087b74ec_10[] __asm__("s_0960e610");
extern const CHBTraceInfo t087b74ec_11 __asm__("d_09cf9d38");
extern const char n087b74ec_11[] __asm__("s_0960e65c");
void f087b74ec(int initialize, int priority) __asm__("FUN_087b74ec");

void f087b74ec(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087b74ec_0, n087b74ec_0);
    if (int c = g)
        traceInfoInit(&t087b74ec_1, n087b74ec_1);
    if (int c = g)
        traceInfoInit(&t087b74ec_2, n087b74ec_2);
    if (int c = g)
        traceInfoInit(&t087b74ec_3, n087b74ec_3);
    if (int c = g)
        traceInfoInit(&t087b74ec_4, n087b74ec_4);
    if (int c = g)
        traceInfoInit(&t087b74ec_5, n087b74ec_5);
    if (int c = g)
        traceInfoInit(&t087b74ec_6, n087b74ec_6);
    if (int c = g)
        traceInfoInit(&t087b74ec_7, n087b74ec_7);
    if (int c = g)
        traceInfoInit(&t087b74ec_8, n087b74ec_8);
    if (int c = g)
        traceInfoInit(&t087b74ec_9, n087b74ec_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087b74ec_10, n087b74ec_10);
    if (int c = g)
        traceInfoInit(&t087b74ec_11, n087b74ec_11);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087b74ec_11);
    if (int c = g)
        traceInfoFini(&t087b74ec_10);
    if (int c = g)
        traceInfoFini(&t087b74ec_9);
    if (int c = g)
        traceInfoFini(&t087b74ec_8);
    if (int c = g)
        traceInfoFini(&t087b74ec_7);
    if (int c = g)
        traceInfoFini(&t087b74ec_6);
    if (int c = g)
        traceInfoFini(&t087b74ec_5);
    if (int c = g)
        traceInfoFini(&t087b74ec_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087b74ec_3);
    if (int c = g)
        traceInfoFini(&t087b74ec_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087b74ec_1);
    if (int c = g)
        traceInfoFini(&t087b74ec_0);
}

extern const CHBTraceInfo t087d1410_0 __asm__("d_09cfa4c8");
extern const char n087d1410_0[] __asm__("s_0962788c");
extern const CHBTraceInfo t087d1410_1 __asm__("d_09cfa4bc");
extern const char n087d1410_1[] __asm__("s_096278c4");
extern const CHBTraceInfo t087d1410_2 __asm__("d_09cfa4b0");
extern const char n087d1410_2[] __asm__("s_09627904");
extern const CHBTraceInfo t087d1410_3 __asm__("d_09cfa4a4");
extern const char n087d1410_3[] __asm__("s_0962793c");
extern const CHBTraceInfo t087d1410_4 __asm__("d_09cfa498");
extern const char n087d1410_4[] __asm__("s_09627978");
extern const CHBTraceInfo t087d1410_5 __asm__("d_09cfa48c");
extern const char n087d1410_5[] __asm__("s_096279c4");
extern const CHBTraceInfo t087d1410_6 __asm__("d_09cfa480");
extern const char n087d1410_6[] __asm__("s_09627a10");
extern const CHBTraceInfo t087d1410_7 __asm__("d_09cfa474");
extern const char n087d1410_7[] __asm__("s_09627a54");
extern const CHBTraceInfo t087d1410_8 __asm__("d_09cfa468");
extern const char n087d1410_8[] __asm__("s_09627aa0");
extern const CHBTraceInfo t087d1410_9 __asm__("d_09cfa45c");
extern const char n087d1410_9[] __asm__("s_09627af0");
extern const CHBTraceInfo t087d1410_10 __asm__("d_09cfa450");
extern const char n087d1410_10[] __asm__("s_09627b3c");
extern const CHBTraceInfo t087d1410_11 __asm__("d_09cfa444");
extern const char n087d1410_11[] __asm__("s_09627b8c");
extern const CHBTraceInfo t087d1410_12 __asm__("d_09cfa438");
extern const char n087d1410_12[] __asm__("s_09627be0");
extern const CHBTraceInfo t087d1410_13 __asm__("d_09cfa42c");
extern const char n087d1410_13[] __asm__("s_09627c3c");
void f087d1410(int initialize, int priority) __asm__("FUN_087d1410");

void f087d1410(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087d1410_0, n087d1410_0);
    if (int c = g)
        traceInfoInit(&t087d1410_1, n087d1410_1);
    if (int c = g)
        traceInfoInit(&t087d1410_2, n087d1410_2);
    if (int c = g)
        traceInfoInit(&t087d1410_3, n087d1410_3);
    if (int c = g)
        traceInfoInit(&t087d1410_4, n087d1410_4);
    if (int c = g)
        traceInfoInit(&t087d1410_5, n087d1410_5);
    if (int c = g)
        traceInfoInit(&t087d1410_6, n087d1410_6);
    if (int c = g)
        traceInfoInit(&t087d1410_7, n087d1410_7);
    if (int c = g)
        traceInfoInit(&t087d1410_8, n087d1410_8);
    if (int c = g)
        traceInfoInit(&t087d1410_9, n087d1410_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087d1410_10, n087d1410_10);
    if (int c = g)
        traceInfoInit(&t087d1410_11, n087d1410_11);
    if (int c = g)
        traceInfoInit(&t087d1410_12, n087d1410_12);
    if (int c = g)
        traceInfoInit(&t087d1410_13, n087d1410_13);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087d1410_13);
    if (int c = g)
        traceInfoFini(&t087d1410_12);
    if (int c = g)
        traceInfoFini(&t087d1410_11);
    if (int c = g)
        traceInfoFini(&t087d1410_10);
    if (int c = g)
        traceInfoFini(&t087d1410_9);
    if (int c = g)
        traceInfoFini(&t087d1410_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087d1410_7);
    if (int c = g)
        traceInfoFini(&t087d1410_6);
    if (int c = g)
        traceInfoFini(&t087d1410_5);
    if (int c = g)
        traceInfoFini(&t087d1410_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087d1410_3);
    if (int c = g)
        traceInfoFini(&t087d1410_2);
    if (int c = g)
        traceInfoFini(&t087d1410_1);
    if (int c = g)
        traceInfoFini(&t087d1410_0);
}

extern const CHBTraceInfo t087ad24c_0 __asm__("d_09cf9990");
extern const char n087ad24c_0[] __asm__("s_0960808c");
extern const CHBTraceInfo t087ad24c_1 __asm__("d_09cf9984");
extern const char n087ad24c_1[] __asm__("s_096080c4");
extern const CHBTraceInfo t087ad24c_2 __asm__("d_09cf9978");
extern const char n087ad24c_2[] __asm__("s_09608104");
extern const CHBTraceInfo t087ad24c_3 __asm__("d_09cf996c");
extern const char n087ad24c_3[] __asm__("s_0960813c");
extern const CHBTraceInfo t087ad24c_4 __asm__("d_09cf9960");
extern const char n087ad24c_4[] __asm__("s_09608178");
extern const CHBTraceInfo t087ad24c_5 __asm__("d_09cf9954");
extern const char n087ad24c_5[] __asm__("s_096081c4");
extern const CHBTraceInfo t087ad24c_6 __asm__("d_09cf9948");
extern const char n087ad24c_6[] __asm__("s_09608208");
extern const CHBTraceInfo t087ad24c_7 __asm__("d_09cf993c");
extern const char n087ad24c_7[] __asm__("s_09608254");
extern const CHBTraceInfo t087ad24c_8 __asm__("d_09cf9930");
extern const char n087ad24c_8[] __asm__("s_09608298");
extern const CHBTraceInfo t087ad24c_9 __asm__("d_09cf9924");
extern const char n087ad24c_9[] __asm__("s_096082d8");
extern const CHBTraceInfo t087ad24c_10 __asm__("d_09cf9918");
extern const char n087ad24c_10[] __asm__("s_09608318");
extern const CHBTraceInfo t087ad24c_11 __asm__("d_09cf990c");
extern const char n087ad24c_11[] __asm__("s_09608358");
extern const CHBTraceInfo t087ad24c_12 __asm__("d_09cf9900");
extern const char n087ad24c_12[] __asm__("s_09608398");
extern const CHBTraceInfo t087ad24c_13 __asm__("d_09cf98f4");
extern const char n087ad24c_13[] __asm__("s_096083d8");
extern const CHBTraceInfo t087ad24c_14 __asm__("d_09cf98e8");
extern const char n087ad24c_14[] __asm__("s_09608418");
void f087ad24c(int initialize, int priority) __asm__("FUN_087ad24c");

void f087ad24c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087ad24c_0, n087ad24c_0);
    if (int c = g)
        traceInfoInit(&t087ad24c_1, n087ad24c_1);
    if (int c = g)
        traceInfoInit(&t087ad24c_2, n087ad24c_2);
    if (int c = g)
        traceInfoInit(&t087ad24c_3, n087ad24c_3);
    if (int c = g)
        traceInfoInit(&t087ad24c_4, n087ad24c_4);
    if (int c = g)
        traceInfoInit(&t087ad24c_5, n087ad24c_5);
    if (int c = g)
        traceInfoInit(&t087ad24c_6, n087ad24c_6);
    if (int c = g)
        traceInfoInit(&t087ad24c_7, n087ad24c_7);
    if (int c = g)
        traceInfoInit(&t087ad24c_8, n087ad24c_8);
    if (int c = g)
        traceInfoInit(&t087ad24c_9, n087ad24c_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087ad24c_10, n087ad24c_10);
    if (int c = g)
        traceInfoInit(&t087ad24c_11, n087ad24c_11);
    if (int c = g)
        traceInfoInit(&t087ad24c_12, n087ad24c_12);
    if (int c = g)
        traceInfoInit(&t087ad24c_13, n087ad24c_13);
    if (int c = g)
        traceInfoInit(&t087ad24c_14, n087ad24c_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087ad24c_14);
    if (int c = g)
        traceInfoFini(&t087ad24c_13);
    if (int c = g)
        traceInfoFini(&t087ad24c_12);
    if (int c = g)
        traceInfoFini(&t087ad24c_11);
    if (int c = g)
        traceInfoFini(&t087ad24c_10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087ad24c_9);
    if (int c = g)
        traceInfoFini(&t087ad24c_8);
    if (int c = g)
        traceInfoFini(&t087ad24c_7);
    if (int c = g)
        traceInfoFini(&t087ad24c_6);
    if (int c = g)
        traceInfoFini(&t087ad24c_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087ad24c_4);
    if (int c = g)
        traceInfoFini(&t087ad24c_3);
    if (int c = g)
        traceInfoFini(&t087ad24c_2);
    if (int c = g)
        traceInfoFini(&t087ad24c_1);
    if (int c = g)
        traceInfoFini(&t087ad24c_0);
}

extern const CHBTraceInfo t0878b92c_0 __asm__("d_09cf8a58");
extern const char n0878b92c_0[] __asm__("s_095f49bc");
extern const CHBTraceInfo t0878b92c_1 __asm__("d_09cf8a4c");
extern const char n0878b92c_1[] __asm__("s_095f49f4");
extern const CHBTraceInfo t0878b92c_2 __asm__("d_09cf8a40");
extern const char n0878b92c_2[] __asm__("s_095f4a34");
extern const CHBTraceInfo t0878b92c_3 __asm__("d_09cf8a34");
extern const char n0878b92c_3[] __asm__("s_095f4a78");
extern const CHBTraceInfo t0878b92c_4 __asm__("d_09cf8a28");
extern const char n0878b92c_4[] __asm__("s_095f4abc");
extern const CHBTraceInfo t0878b92c_5 __asm__("d_09cf8a1c");
extern const char n0878b92c_5[] __asm__("s_095f4b00");
extern const CHBTraceInfo t0878b92c_6 __asm__("d_09cf8a10");
extern const char n0878b92c_6[] __asm__("s_095f4b44");
extern const CHBTraceInfo t0878b92c_7 __asm__("d_09cf8a04");
extern const char n0878b92c_7[] __asm__("s_095f4b88");
extern const CHBTraceInfo t0878b92c_8 __asm__("d_09cf89f8");
extern const char n0878b92c_8[] __asm__("s_095f4bc4");
extern const CHBTraceInfo t0878b92c_9 __asm__("d_09cf89ec");
extern const char n0878b92c_9[] __asm__("s_095f4c04");
extern const CHBTraceInfo t0878b92c_10 __asm__("d_09cf89e0");
extern const char n0878b92c_10[] __asm__("s_095f4c4c");
extern const CHBTraceInfo t0878b92c_11 __asm__("d_09cf89d4");
extern const char n0878b92c_11[] __asm__("s_095f4c8c");
extern const CHBTraceInfo t0878b92c_12 __asm__("d_09cf89c8");
extern const char n0878b92c_12[] __asm__("s_095f4cc4");
extern const CHBTraceInfo t0878b92c_13 __asm__("d_09cf89bc");
extern const char n0878b92c_13[] __asm__("s_095f4d08");
extern const CHBTraceInfo t0878b92c_14 __asm__("d_09cf89b0");
extern const char n0878b92c_14[] __asm__("s_095f4d48");
extern const CHBTraceInfo t0878b92c_15 __asm__("d_09cf89a4");
extern const char n0878b92c_15[] __asm__("s_095f4d88");
extern const CHBTraceInfo t0878b92c_16 __asm__("d_09cf8998");
extern const char n0878b92c_16[] __asm__("s_095f4dd0");
void f0878b92c(int initialize, int priority) __asm__("FUN_0878b92c");

void f0878b92c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0878b92c_0, n0878b92c_0);
    if (int c = g)
        traceInfoInit(&t0878b92c_1, n0878b92c_1);
    if (int c = g)
        traceInfoInit(&t0878b92c_2, n0878b92c_2);
    if (int c = g)
        traceInfoInit(&t0878b92c_3, n0878b92c_3);
    if (int c = g)
        traceInfoInit(&t0878b92c_4, n0878b92c_4);
    if (int c = g)
        traceInfoInit(&t0878b92c_5, n0878b92c_5);
    if (int c = g)
        traceInfoInit(&t0878b92c_6, n0878b92c_6);
    if (int c = g)
        traceInfoInit(&t0878b92c_7, n0878b92c_7);
    if (int c = g)
        traceInfoInit(&t0878b92c_8, n0878b92c_8);
    if (int c = g)
        traceInfoInit(&t0878b92c_9, n0878b92c_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0878b92c_10, n0878b92c_10);
    if (int c = g)
        traceInfoInit(&t0878b92c_11, n0878b92c_11);
    if (int c = g)
        traceInfoInit(&t0878b92c_12, n0878b92c_12);
    if (int c = g)
        traceInfoInit(&t0878b92c_13, n0878b92c_13);
    if (int c = g)
        traceInfoInit(&t0878b92c_14, n0878b92c_14);
    if (int c = g)
        traceInfoInit(&t0878b92c_15, n0878b92c_15);
    if (int c = g)
        traceInfoInit(&t0878b92c_16, n0878b92c_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878b92c_16);
    if (int c = g)
        traceInfoFini(&t0878b92c_15);
    if (int c = g)
        traceInfoFini(&t0878b92c_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878b92c_13);
    if (int c = g)
        traceInfoFini(&t0878b92c_12);
    if (int c = g)
        traceInfoFini(&t0878b92c_11);
    if (int c = g)
        traceInfoFini(&t0878b92c_10);
    if (int c = g)
        traceInfoFini(&t0878b92c_9);
    if (int c = g)
        traceInfoFini(&t0878b92c_8);
    if (int c = g)
        traceInfoFini(&t0878b92c_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878b92c_6);
    if (int c = g)
        traceInfoFini(&t0878b92c_5);
    if (int c = g)
        traceInfoFini(&t0878b92c_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878b92c_3);
    if (int c = g)
        traceInfoFini(&t0878b92c_2);
    if (int c = g)
        traceInfoFini(&t0878b92c_1);
    if (int c = g)
        traceInfoFini(&t0878b92c_0);
}

extern const CHBTraceInfo t087c3604_0 __asm__("d_09cfa2b8");
extern const char n087c3604_0[] __asm__("s_09613ed4");
extern const CHBTraceInfo t087c3604_1 __asm__("d_09cfa2ac");
extern const char n087c3604_1[] __asm__("s_09613f0c");
extern const CHBTraceInfo t087c3604_2 __asm__("d_09cfa2a0");
extern const char n087c3604_2[] __asm__("s_09613f4c");
extern const CHBTraceInfo t087c3604_3 __asm__("d_09cfa294");
extern const char n087c3604_3[] __asm__("s_09613f84");
extern const CHBTraceInfo t087c3604_4 __asm__("d_09cfa288");
extern const char n087c3604_4[] __asm__("s_09613fc0");
extern const CHBTraceInfo t087c3604_5 __asm__("d_09cfa27c");
extern const char n087c3604_5[] __asm__("s_0961400c");
extern const CHBTraceInfo t087c3604_6 __asm__("d_09cfa270");
extern const char n087c3604_6[] __asm__("s_09614050");
extern const CHBTraceInfo t087c3604_7 __asm__("d_09cfa264");
extern const char n087c3604_7[] __asm__("s_0961409c");
extern const CHBTraceInfo t087c3604_8 __asm__("d_09cfa258");
extern const char n087c3604_8[] __asm__("s_096140e4");
extern const CHBTraceInfo t087c3604_9 __asm__("d_09cfa24c");
extern const char n087c3604_9[] __asm__("s_09614130");
extern const CHBTraceInfo t087c3604_10 __asm__("d_09cfa240");
extern const char n087c3604_10[] __asm__("s_09614178");
extern const CHBTraceInfo t087c3604_11 __asm__("d_09cfa234");
extern const char n087c3604_11[] __asm__("s_096141c4");
extern const CHBTraceInfo t087c3604_12 __asm__("d_09cfa228");
extern const char n087c3604_12[] __asm__("s_09614210");
extern const CHBTraceInfo t087c3604_13 __asm__("d_09cfa21c");
extern const char n087c3604_13[] __asm__("s_0961425c");
extern const CHBTraceInfo t087c3604_14 __asm__("d_09cfa210");
extern const char n087c3604_14[] __asm__("s_096142b4");
extern const CHBTraceInfo t087c3604_15 __asm__("d_09cfa204");
extern const char n087c3604_15[] __asm__("s_09614308");
extern const CHBTraceInfo t087c3604_16 __asm__("d_09cfa1f8");
extern const char n087c3604_16[] __asm__("s_09614350");
void f087c3604(int initialize, int priority) __asm__("FUN_087c3604");

void f087c3604(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087c3604_0, n087c3604_0);
    if (int c = g)
        traceInfoInit(&t087c3604_1, n087c3604_1);
    if (int c = g)
        traceInfoInit(&t087c3604_2, n087c3604_2);
    if (int c = g)
        traceInfoInit(&t087c3604_3, n087c3604_3);
    if (int c = g)
        traceInfoInit(&t087c3604_4, n087c3604_4);
    if (int c = g)
        traceInfoInit(&t087c3604_5, n087c3604_5);
    if (int c = g)
        traceInfoInit(&t087c3604_6, n087c3604_6);
    if (int c = g)
        traceInfoInit(&t087c3604_7, n087c3604_7);
    if (int c = g)
        traceInfoInit(&t087c3604_8, n087c3604_8);
    if (int c = g)
        traceInfoInit(&t087c3604_9, n087c3604_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087c3604_10, n087c3604_10);
    if (int c = g)
        traceInfoInit(&t087c3604_11, n087c3604_11);
    if (int c = g)
        traceInfoInit(&t087c3604_12, n087c3604_12);
    if (int c = g)
        traceInfoInit(&t087c3604_13, n087c3604_13);
    if (int c = g)
        traceInfoInit(&t087c3604_14, n087c3604_14);
    if (int c = g)
        traceInfoInit(&t087c3604_15, n087c3604_15);
    if (int c = g)
        traceInfoInit(&t087c3604_16, n087c3604_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087c3604_16);
    if (int c = g)
        traceInfoFini(&t087c3604_15);
    if (int c = g)
        traceInfoFini(&t087c3604_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087c3604_13);
    if (int c = g)
        traceInfoFini(&t087c3604_12);
    if (int c = g)
        traceInfoFini(&t087c3604_11);
    if (int c = g)
        traceInfoFini(&t087c3604_10);
    if (int c = g)
        traceInfoFini(&t087c3604_9);
    if (int c = g)
        traceInfoFini(&t087c3604_8);
    if (int c = g)
        traceInfoFini(&t087c3604_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087c3604_6);
    if (int c = g)
        traceInfoFini(&t087c3604_5);
    if (int c = g)
        traceInfoFini(&t087c3604_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087c3604_3);
    if (int c = g)
        traceInfoFini(&t087c3604_2);
    if (int c = g)
        traceInfoFini(&t087c3604_1);
    if (int c = g)
        traceInfoFini(&t087c3604_0);
}

extern const CHBTraceInfo t0878eeec_0 __asm__("d_09cf8b98");
extern const char n0878eeec_0[] __asm__("s_095f651c");
extern const CHBTraceInfo t0878eeec_1 __asm__("d_09cf8b8c");
extern const char n0878eeec_1[] __asm__("s_095f655c");
extern const CHBTraceInfo t0878eeec_2 __asm__("d_09cf8b80");
extern const char n0878eeec_2[] __asm__("s_095f65b0");
extern const CHBTraceInfo t0878eeec_3 __asm__("d_09cf8b74");
extern const char n0878eeec_3[] __asm__("s_095f65f8");
extern const CHBTraceInfo t0878eeec_4 __asm__("d_09cf8b68");
extern const char n0878eeec_4[] __asm__("s_095f663c");
extern const CHBTraceInfo t0878eeec_5 __asm__("d_09cf8b5c");
extern const char n0878eeec_5[] __asm__("s_095f667c");
extern const CHBTraceInfo t0878eeec_6 __asm__("d_09cf8b50");
extern const char n0878eeec_6[] __asm__("s_095f66c0");
extern const CHBTraceInfo t0878eeec_7 __asm__("d_09cf8b44");
extern const char n0878eeec_7[] __asm__("s_095f6708");
extern const CHBTraceInfo t0878eeec_8 __asm__("d_09cf8b38");
extern const char n0878eeec_8[] __asm__("s_095f6754");
extern const CHBTraceInfo t0878eeec_9 __asm__("d_09cf8b2c");
extern const char n0878eeec_9[] __asm__("s_095f6794");
extern const CHBTraceInfo t0878eeec_10 __asm__("d_09cf8b20");
extern const char n0878eeec_10[] __asm__("s_095f67dc");
extern const CHBTraceInfo t0878eeec_11 __asm__("d_09cf8b14");
extern const char n0878eeec_11[] __asm__("s_095f6824");
extern const CHBTraceInfo t0878eeec_12 __asm__("d_09cf8b08");
extern const char n0878eeec_12[] __asm__("s_095f6874");
extern const CHBTraceInfo t0878eeec_13 __asm__("d_09cf8afc");
extern const char n0878eeec_13[] __asm__("s_095f68c0");
extern const CHBTraceInfo t0878eeec_14 __asm__("d_09cf8af0");
extern const char n0878eeec_14[] __asm__("s_095f6904");
extern const CHBTraceInfo t0878eeec_15 __asm__("d_09cf8ae4");
extern const char n0878eeec_15[] __asm__("s_095f694c");
extern const CHBTraceInfo t0878eeec_16 __asm__("d_09cf8ad8");
extern const char n0878eeec_16[] __asm__("s_095f699c");
extern const CHBTraceInfo t0878eeec_17 __asm__("d_09cf8acc");
extern const char n0878eeec_17[] __asm__("s_095f69e8");
void f0878eeec(int initialize, int priority) __asm__("FUN_0878eeec");

void f0878eeec(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0878eeec_0, n0878eeec_0);
    if (int c = g)
        traceInfoInit(&t0878eeec_1, n0878eeec_1);
    if (int c = g)
        traceInfoInit(&t0878eeec_2, n0878eeec_2);
    if (int c = g)
        traceInfoInit(&t0878eeec_3, n0878eeec_3);
    if (int c = g)
        traceInfoInit(&t0878eeec_4, n0878eeec_4);
    if (int c = g)
        traceInfoInit(&t0878eeec_5, n0878eeec_5);
    if (int c = g)
        traceInfoInit(&t0878eeec_6, n0878eeec_6);
    if (int c = g)
        traceInfoInit(&t0878eeec_7, n0878eeec_7);
    if (int c = g)
        traceInfoInit(&t0878eeec_8, n0878eeec_8);
    if (int c = g)
        traceInfoInit(&t0878eeec_9, n0878eeec_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0878eeec_10, n0878eeec_10);
    if (int c = g)
        traceInfoInit(&t0878eeec_11, n0878eeec_11);
    if (int c = g)
        traceInfoInit(&t0878eeec_12, n0878eeec_12);
    if (int c = g)
        traceInfoInit(&t0878eeec_13, n0878eeec_13);
    if (int c = g)
        traceInfoInit(&t0878eeec_14, n0878eeec_14);
    if (int c = g)
        traceInfoInit(&t0878eeec_15, n0878eeec_15);
    if (int c = g)
        traceInfoInit(&t0878eeec_16, n0878eeec_16);
    if (int c = g)
        traceInfoInit(&t0878eeec_17, n0878eeec_17);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878eeec_17);
    if (int c = g)
        traceInfoFini(&t0878eeec_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878eeec_15);
    if (int c = g)
        traceInfoFini(&t0878eeec_14);
    if (int c = g)
        traceInfoFini(&t0878eeec_13);
    if (int c = g)
        traceInfoFini(&t0878eeec_12);
    if (int c = g)
        traceInfoFini(&t0878eeec_11);
    if (int c = g)
        traceInfoFini(&t0878eeec_10);
    if (int c = g)
        traceInfoFini(&t0878eeec_9);
    if (int c = g)
        traceInfoFini(&t0878eeec_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878eeec_7);
    if (int c = g)
        traceInfoFini(&t0878eeec_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0878eeec_5);
    if (int c = g)
        traceInfoFini(&t0878eeec_4);
    if (int c = g)
        traceInfoFini(&t0878eeec_3);
    if (int c = g)
        traceInfoFini(&t0878eeec_2);
    if (int c = g)
        traceInfoFini(&t0878eeec_1);
    if (int c = g)
        traceInfoFini(&t0878eeec_0);
}

extern const CHBTraceInfo t087a4780_0 __asm__("d_09cf95cc");
extern const char n087a4780_0[] __asm__("s_0960348c");
extern const CHBTraceInfo t087a4780_1 __asm__("d_09cf95c0");
extern const char n087a4780_1[] __asm__("s_096034c4");
extern const CHBTraceInfo t087a4780_2 __asm__("d_09cf95b4");
extern const char n087a4780_2[] __asm__("s_09603504");
extern const CHBTraceInfo t087a4780_3 __asm__("d_09cf95a8");
extern const char n087a4780_3[] __asm__("s_0960353c");
extern const CHBTraceInfo t087a4780_4 __asm__("d_09cf959c");
extern const char n087a4780_4[] __asm__("s_09603578");
extern const CHBTraceInfo t087a4780_5 __asm__("d_09cf9590");
extern const char n087a4780_5[] __asm__("s_096035c4");
extern const CHBTraceInfo t087a4780_6 __asm__("d_09cf9584");
extern const char n087a4780_6[] __asm__("s_09603608");
extern const CHBTraceInfo t087a4780_7 __asm__("d_09cf9578");
extern const char n087a4780_7[] __asm__("s_09603654");
extern const CHBTraceInfo t087a4780_8 __asm__("d_09cf956c");
extern const char n087a4780_8[] __asm__("s_09603690");
extern const CHBTraceInfo t087a4780_9 __asm__("d_09cf9560");
extern const char n087a4780_9[] __asm__("s_096036d0");
extern const CHBTraceInfo t087a4780_10 __asm__("d_09cf9554");
extern const char n087a4780_10[] __asm__("s_09603710");
extern const CHBTraceInfo t087a4780_11 __asm__("d_09cf9548");
extern const char n087a4780_11[] __asm__("s_09603750");
extern const CHBTraceInfo t087a4780_12 __asm__("d_09cf953c");
extern const char n087a4780_12[] __asm__("s_09603790");
extern const CHBTraceInfo t087a4780_13 __asm__("d_09cf9530");
extern const char n087a4780_13[] __asm__("s_096037d4");
extern const CHBTraceInfo t087a4780_14 __asm__("d_09cf9524");
extern const char n087a4780_14[] __asm__("s_09603814");
extern const CHBTraceInfo t087a4780_15 __asm__("d_09cf9518");
extern const char n087a4780_15[] __asm__("s_09603854");
extern const CHBTraceInfo t087a4780_16 __asm__("d_09cf950c");
extern const char n087a4780_16[] __asm__("s_09603898");
extern const CHBTraceInfo t087a4780_17 __asm__("d_09cf9500");
extern const char n087a4780_17[] __asm__("s_096038d4");
void f087a4780(int initialize, int priority) __asm__("FUN_087a4780");

void f087a4780(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087a4780_0, n087a4780_0);
    if (int c = g)
        traceInfoInit(&t087a4780_1, n087a4780_1);
    if (int c = g)
        traceInfoInit(&t087a4780_2, n087a4780_2);
    if (int c = g)
        traceInfoInit(&t087a4780_3, n087a4780_3);
    if (int c = g)
        traceInfoInit(&t087a4780_4, n087a4780_4);
    if (int c = g)
        traceInfoInit(&t087a4780_5, n087a4780_5);
    if (int c = g)
        traceInfoInit(&t087a4780_6, n087a4780_6);
    if (int c = g)
        traceInfoInit(&t087a4780_7, n087a4780_7);
    if (int c = g)
        traceInfoInit(&t087a4780_8, n087a4780_8);
    if (int c = g)
        traceInfoInit(&t087a4780_9, n087a4780_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t087a4780_10, n087a4780_10);
    if (int c = g)
        traceInfoInit(&t087a4780_11, n087a4780_11);
    if (int c = g)
        traceInfoInit(&t087a4780_12, n087a4780_12);
    if (int c = g)
        traceInfoInit(&t087a4780_13, n087a4780_13);
    if (int c = g)
        traceInfoInit(&t087a4780_14, n087a4780_14);
    if (int c = g)
        traceInfoInit(&t087a4780_15, n087a4780_15);
    if (int c = g)
        traceInfoInit(&t087a4780_16, n087a4780_16);
    if (int c = g)
        traceInfoInit(&t087a4780_17, n087a4780_17);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a4780_17);
    if (int c = g)
        traceInfoFini(&t087a4780_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a4780_15);
    if (int c = g)
        traceInfoFini(&t087a4780_14);
    if (int c = g)
        traceInfoFini(&t087a4780_13);
    if (int c = g)
        traceInfoFini(&t087a4780_12);
    if (int c = g)
        traceInfoFini(&t087a4780_11);
    if (int c = g)
        traceInfoFini(&t087a4780_10);
    if (int c = g)
        traceInfoFini(&t087a4780_9);
    if (int c = g)
        traceInfoFini(&t087a4780_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a4780_7);
    if (int c = g)
        traceInfoFini(&t087a4780_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t087a4780_5);
    if (int c = g)
        traceInfoFini(&t087a4780_4);
    if (int c = g)
        traceInfoFini(&t087a4780_3);
    if (int c = g)
        traceInfoFini(&t087a4780_2);
    if (int c = g)
        traceInfoFini(&t087a4780_1);
    if (int c = g)
        traceInfoFini(&t087a4780_0);
}

