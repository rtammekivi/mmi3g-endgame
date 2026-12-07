/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo t0838c74c_0 __asm__("d_09cd9650");
extern const char n0838c74c_0[] __asm__("s_094e68b4");
extern const CHBTraceInfo t0838c74c_1 __asm__("d_09cd9644");
extern const char n0838c74c_1[] __asm__("s_094e68f8");
extern const CHBTraceInfo t0838c74c_2 __asm__("d_09cd9638");
extern const char n0838c74c_2[] __asm__("s_094e6948");
extern const CHBTraceInfo t0838c74c_3 __asm__("d_09cd962c");
extern const char n0838c74c_3[] __asm__("s_094e6998");
extern const CHBTraceInfo t0838c74c_4 __asm__("d_09cd9620");
extern const char n0838c74c_4[] __asm__("s_094e69e0");
extern const CHBTraceInfo t0838c74c_5 __asm__("d_09cd9614");
extern const char n0838c74c_5[] __asm__("s_094e6a2c");
void f0838c74c(int initialize, int priority) __asm__("FUN_0838c74c");

void f0838c74c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0838c74c_0, n0838c74c_0);
    if (int c = g)
        traceInfoInit(&t0838c74c_1, n0838c74c_1);
    if (int c = g)
        traceInfoInit(&t0838c74c_2, n0838c74c_2);
    if (int c = g)
        traceInfoInit(&t0838c74c_3, n0838c74c_3);
    if (int c = g)
        traceInfoInit(&t0838c74c_4, n0838c74c_4);
    if (int c = g)
        traceInfoInit(&t0838c74c_5, n0838c74c_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0838c74c_5);
    if (int c = g)
        traceInfoFini(&t0838c74c_4);
    if (int c = g)
        traceInfoFini(&t0838c74c_3);
    if (int c = g)
        traceInfoFini(&t0838c74c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0838c74c_1);
    if (int c = g)
        traceInfoFini(&t0838c74c_0);
}

extern const CHBTraceInfo t08421e58_0 __asm__("d_09cdb528");
extern const char n08421e58_0[] __asm__("s_0950d590");
extern const CHBTraceInfo t08421e58_1 __asm__("d_09cdb51c");
extern const char n08421e58_1[] __asm__("s_0950d5d8");
void f08421e58(int initialize, int priority) __asm__("FUN_08421e58");

void f08421e58(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08421e58_0, n08421e58_0);
    if (int c = g)
        traceInfoInit(&t08421e58_1, n08421e58_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08421e58_1);
    if (int c = g)
        traceInfoFini(&t08421e58_0);
}

extern const CHBTraceInfo t084303dc_0 __asm__("d_09cdbf5c");
extern const char n084303dc_0[] __asm__("s_09513f68");
extern const CHBTraceInfo t084303dc_1 __asm__("d_09cdbf50");
extern const char n084303dc_1[] __asm__("s_09513fb4");
extern const CHBTraceInfo t084303dc_2 __asm__("d_09cdbf44");
extern const char n084303dc_2[] __asm__("s_09513ffc");
extern const CHBTraceInfo t084303dc_3 __asm__("d_09cdbf38");
extern const char n084303dc_3[] __asm__("s_09514044");
extern const CHBTraceInfo t084303dc_4 __asm__("d_09cdbf2c");
extern const char n084303dc_4[] __asm__("s_09514090");
extern const CHBTraceInfo t084303dc_5 __asm__("d_09cdbf20");
extern const char n084303dc_5[] __asm__("s_095140dc");
void f084303dc(int initialize, int priority) __asm__("FUN_084303dc");

void f084303dc(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t084303dc_0, n084303dc_0);
    if (int c = g)
        traceInfoInit(&t084303dc_1, n084303dc_1);
    if (int c = g)
        traceInfoInit(&t084303dc_2, n084303dc_2);
    if (int c = g)
        traceInfoInit(&t084303dc_3, n084303dc_3);
    if (int c = g)
        traceInfoInit(&t084303dc_4, n084303dc_4);
    if (int c = g)
        traceInfoInit(&t084303dc_5, n084303dc_5);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t084303dc_5);
    if (int c = g)
        traceInfoFini(&t084303dc_4);
    if (int c = g)
        traceInfoFini(&t084303dc_3);
    if (int c = g)
        traceInfoFini(&t084303dc_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t084303dc_1);
    if (int c = g)
        traceInfoFini(&t084303dc_0);
}

extern const CHBTraceInfo t089b2d5c_0 __asm__("d_09d08580");
extern const char n089b2d5c_0[] __asm__("s_097163dc");
extern const CHBTraceInfo t089b2d5c_1 __asm__("d_09d08574");
extern const char n089b2d5c_1[] __asm__("s_09716420");
extern const CHBTraceInfo t089b2d5c_2 __asm__("d_09d08568");
extern const char n089b2d5c_2[] __asm__("s_09716468");
extern const CHBTraceInfo t089b2d5c_3 __asm__("d_09d0855c");
extern const char n089b2d5c_3[] __asm__("s_097164ac");
extern const CHBTraceInfo t089b2d5c_4 __asm__("d_09d08550");
extern const char n089b2d5c_4[] __asm__("s_097164f4");
extern const CHBTraceInfo t089b2d5c_5 __asm__("d_09d08544");
extern const char n089b2d5c_5[] __asm__("s_09716538");
extern const CHBTraceInfo t089b2d5c_6 __asm__("d_09d08538");
extern const char n089b2d5c_6[] __asm__("s_09716578");
void f089b2d5c(int initialize, int priority) __asm__("FUN_089b2d5c");

void f089b2d5c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t089b2d5c_0, n089b2d5c_0);
    if (int c = g)
        traceInfoInit(&t089b2d5c_1, n089b2d5c_1);
    if (int c = g)
        traceInfoInit(&t089b2d5c_2, n089b2d5c_2);
    if (int c = g)
        traceInfoInit(&t089b2d5c_3, n089b2d5c_3);
    if (int c = g)
        traceInfoInit(&t089b2d5c_4, n089b2d5c_4);
    if (int c = g)
        traceInfoInit(&t089b2d5c_5, n089b2d5c_5);
    if (int c = g)
        traceInfoInit(&t089b2d5c_6, n089b2d5c_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b2d5c_6);
    if (int c = g)
        traceInfoFini(&t089b2d5c_5);
    if (int c = g)
        traceInfoFini(&t089b2d5c_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b2d5c_3);
    if (int c = g)
        traceInfoFini(&t089b2d5c_2);
    if (int c = g)
        traceInfoFini(&t089b2d5c_1);
    if (int c = g)
        traceInfoFini(&t089b2d5c_0);
}

extern const CHBTraceInfo t089b62ec_0 __asm__("d_09d08778");
extern const char n089b62ec_0[] __asm__("s_09717cf8");
extern const CHBTraceInfo t089b62ec_1 __asm__("d_09d0876c");
extern const char n089b62ec_1[] __asm__("s_09717d38");
extern const CHBTraceInfo t089b62ec_2 __asm__("d_09d08760");
extern const char n089b62ec_2[] __asm__("s_09717d80");
extern const CHBTraceInfo t089b62ec_3 __asm__("d_09d08754");
extern const char n089b62ec_3[] __asm__("s_09717dc8");
extern const CHBTraceInfo t089b62ec_4 __asm__("d_09d08748");
extern const char n089b62ec_4[] __asm__("s_09717e08");
extern const CHBTraceInfo t089b62ec_5 __asm__("d_09d0873c");
extern const char n089b62ec_5[] __asm__("s_09717e50");
extern const CHBTraceInfo t089b62ec_6 __asm__("d_09d08730");
extern const char n089b62ec_6[] __asm__("s_09717e94");
extern const CHBTraceInfo t089b62ec_7 __asm__("d_09d08724");
extern const char n089b62ec_7[] __asm__("s_09717edc");
extern const CHBTraceInfo t089b62ec_8 __asm__("d_09d08718");
extern const char n089b62ec_8[] __asm__("s_09717f1c");
extern const CHBTraceInfo t089b62ec_9 __asm__("d_09d0870c");
extern const char n089b62ec_9[] __asm__("s_09717f60");
extern const CHBTraceInfo t089b62ec_10 __asm__("d_09d08700");
extern const char n089b62ec_10[] __asm__("s_09717fb0");
extern const CHBTraceInfo t089b62ec_11 __asm__("d_09d086f4");
extern const char n089b62ec_11[] __asm__("s_09717ff4");
extern const CHBTraceInfo t089b62ec_12 __asm__("d_09d086e8");
extern const char n089b62ec_12[] __asm__("s_09718038");
void f089b62ec(int initialize, int priority) __asm__("FUN_089b62ec");

void f089b62ec(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t089b62ec_0, n089b62ec_0);
    if (int c = g)
        traceInfoInit(&t089b62ec_1, n089b62ec_1);
    if (int c = g)
        traceInfoInit(&t089b62ec_2, n089b62ec_2);
    if (int c = g)
        traceInfoInit(&t089b62ec_3, n089b62ec_3);
    if (int c = g)
        traceInfoInit(&t089b62ec_4, n089b62ec_4);
    if (int c = g)
        traceInfoInit(&t089b62ec_5, n089b62ec_5);
    if (int c = g)
        traceInfoInit(&t089b62ec_6, n089b62ec_6);
    if (int c = g)
        traceInfoInit(&t089b62ec_7, n089b62ec_7);
    if (int c = g)
        traceInfoInit(&t089b62ec_8, n089b62ec_8);
    if (int c = g)
        traceInfoInit(&t089b62ec_9, n089b62ec_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t089b62ec_10, n089b62ec_10);
    if (int c = g)
        traceInfoInit(&t089b62ec_11, n089b62ec_11);
    if (int c = g)
        traceInfoInit(&t089b62ec_12, n089b62ec_12);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b62ec_12);
    if (int c = g)
        traceInfoFini(&t089b62ec_11);
    if (int c = g)
        traceInfoFini(&t089b62ec_10);
    if (int c = g)
        traceInfoFini(&t089b62ec_9);
    if (int c = g)
        traceInfoFini(&t089b62ec_8);
    if (int c = g)
        traceInfoFini(&t089b62ec_7);
    if (int c = g)
        traceInfoFini(&t089b62ec_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b62ec_5);
    if (int c = g)
        traceInfoFini(&t089b62ec_4);
    if (int c = g)
        traceInfoFini(&t089b62ec_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b62ec_2);
    if (int c = g)
        traceInfoFini(&t089b62ec_1);
    if (int c = g)
        traceInfoFini(&t089b62ec_0);
}

extern const CHBTraceInfo t089b7260_0 __asm__("d_09d08850");
extern const char n089b7260_0[] __asm__("s_09718c1c");
extern const CHBTraceInfo t089b7260_1 __asm__("d_09d08844");
extern const char n089b7260_1[] __asm__("s_09718c64");
extern const CHBTraceInfo t089b7260_2 __asm__("d_09d08838");
extern const char n089b7260_2[] __asm__("s_09718cb0");
extern const CHBTraceInfo t089b7260_3 __asm__("d_09d0882c");
extern const char n089b7260_3[] __asm__("s_09718cf8");
extern const CHBTraceInfo t089b7260_4 __asm__("d_09d08820");
extern const char n089b7260_4[] __asm__("s_09718d40");
extern const CHBTraceInfo t089b7260_5 __asm__("d_09d08814");
extern const char n089b7260_5[] __asm__("s_09718d88");
extern const CHBTraceInfo t089b7260_6 __asm__("d_09d08808");
extern const char n089b7260_6[] __asm__("s_09718dd0");
extern const CHBTraceInfo t089b7260_7 __asm__("d_09d087fc");
extern const char n089b7260_7[] __asm__("s_09718e1c");
extern const CHBTraceInfo t089b7260_8 __asm__("d_09d087f0");
extern const char n089b7260_8[] __asm__("s_09718e64");
extern const CHBTraceInfo t089b7260_9 __asm__("d_09d087e4");
extern const char n089b7260_9[] __asm__("s_09718eb0");
extern const CHBTraceInfo t089b7260_10 __asm__("d_09d087d8");
extern const char n089b7260_10[] __asm__("s_09718efc");
extern const CHBTraceInfo t089b7260_11 __asm__("d_09d087cc");
extern const char n089b7260_11[] __asm__("s_09718f40");
extern const CHBTraceInfo t089b7260_12 __asm__("d_09d087c0");
extern const char n089b7260_12[] __asm__("s_09718f84");
extern const CHBTraceInfo t089b7260_13 __asm__("d_09d087b4");
extern const char n089b7260_13[] __asm__("s_09718fd0");
extern const CHBTraceInfo t089b7260_14 __asm__("d_09d087a8");
extern const char n089b7260_14[] __asm__("s_09719014");
extern const CHBTraceInfo t089b7260_15 __asm__("d_09d0879c");
extern const char n089b7260_15[] __asm__("s_09719058");
extern const CHBTraceInfo t089b7260_16 __asm__("d_09d08790");
extern const char n089b7260_16[] __asm__("s_097190a8");
extern const CHBTraceInfo t089b7260_17 __asm__("d_09d08784");
extern const char n089b7260_17[] __asm__("s_097190f0");
void f089b7260(int initialize, int priority) __asm__("FUN_089b7260");

void f089b7260(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t089b7260_0, n089b7260_0);
    if (int c = g)
        traceInfoInit(&t089b7260_1, n089b7260_1);
    if (int c = g)
        traceInfoInit(&t089b7260_2, n089b7260_2);
    if (int c = g)
        traceInfoInit(&t089b7260_3, n089b7260_3);
    if (int c = g)
        traceInfoInit(&t089b7260_4, n089b7260_4);
    if (int c = g)
        traceInfoInit(&t089b7260_5, n089b7260_5);
    if (int c = g)
        traceInfoInit(&t089b7260_6, n089b7260_6);
    if (int c = g)
        traceInfoInit(&t089b7260_7, n089b7260_7);
    if (int c = g)
        traceInfoInit(&t089b7260_8, n089b7260_8);
    if (int c = g)
        traceInfoInit(&t089b7260_9, n089b7260_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t089b7260_10, n089b7260_10);
    if (int c = g)
        traceInfoInit(&t089b7260_11, n089b7260_11);
    if (int c = g)
        traceInfoInit(&t089b7260_12, n089b7260_12);
    if (int c = g)
        traceInfoInit(&t089b7260_13, n089b7260_13);
    if (int c = g)
        traceInfoInit(&t089b7260_14, n089b7260_14);
    if (int c = g)
        traceInfoInit(&t089b7260_15, n089b7260_15);
    if (int c = g)
        traceInfoInit(&t089b7260_16, n089b7260_16);
    if (int c = g)
        traceInfoInit(&t089b7260_17, n089b7260_17);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b7260_17);
    if (int c = g)
        traceInfoFini(&t089b7260_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b7260_15);
    if (int c = g)
        traceInfoFini(&t089b7260_14);
    if (int c = g)
        traceInfoFini(&t089b7260_13);
    if (int c = g)
        traceInfoFini(&t089b7260_12);
    if (int c = g)
        traceInfoFini(&t089b7260_11);
    if (int c = g)
        traceInfoFini(&t089b7260_10);
    if (int c = g)
        traceInfoFini(&t089b7260_9);
    if (int c = g)
        traceInfoFini(&t089b7260_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b7260_7);
    if (int c = g)
        traceInfoFini(&t089b7260_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089b7260_5);
    if (int c = g)
        traceInfoFini(&t089b7260_4);
    if (int c = g)
        traceInfoFini(&t089b7260_3);
    if (int c = g)
        traceInfoFini(&t089b7260_2);
    if (int c = g)
        traceInfoFini(&t089b7260_1);
    if (int c = g)
        traceInfoFini(&t089b7260_0);
}

extern const CHBTraceInfo t089bd1f8_0 __asm__("d_09d08ac4");
extern const char n089bd1f8_0[] __asm__("s_0971b29c");
extern const CHBTraceInfo t089bd1f8_1 __asm__("d_09d08ab8");
extern const char n089bd1f8_1[] __asm__("s_0971b2d4");
extern const CHBTraceInfo t089bd1f8_2 __asm__("d_09d08aac");
extern const char n089bd1f8_2[] __asm__("s_0971b314");
extern const CHBTraceInfo t089bd1f8_3 __asm__("d_09d08aa0");
extern const char n089bd1f8_3[] __asm__("s_0971b360");
extern const CHBTraceInfo t089bd1f8_4 __asm__("d_09d08a94");
extern const char n089bd1f8_4[] __asm__("s_0971b3ac");
extern const CHBTraceInfo t089bd1f8_5 __asm__("d_09d08a88");
extern const char n089bd1f8_5[] __asm__("s_0971b3f8");
extern const CHBTraceInfo t089bd1f8_6 __asm__("d_09d08a7c");
extern const char n089bd1f8_6[] __asm__("s_0971b444");
extern const CHBTraceInfo t089bd1f8_7 __asm__("d_09d08a70");
extern const char n089bd1f8_7[] __asm__("s_0971b488");
extern const CHBTraceInfo t089bd1f8_8 __asm__("d_09d08a64");
extern const char n089bd1f8_8[] __asm__("s_0971b4c8");
extern const CHBTraceInfo t089bd1f8_9 __asm__("d_09d08a58");
extern const char n089bd1f8_9[] __asm__("s_0971b508");
extern const CHBTraceInfo t089bd1f8_10 __asm__("d_09d08a4c");
extern const char n089bd1f8_10[] __asm__("s_0971b548");
extern const CHBTraceInfo t089bd1f8_11 __asm__("d_09d08a40");
extern const char n089bd1f8_11[] __asm__("s_0971b58c");
extern const CHBTraceInfo t089bd1f8_12 __asm__("d_09d08a34");
extern const char n089bd1f8_12[] __asm__("s_0971b5d4");
extern const CHBTraceInfo t089bd1f8_13 __asm__("d_09d08a28");
extern const char n089bd1f8_13[] __asm__("s_0971b618");
extern const CHBTraceInfo t089bd1f8_14 __asm__("d_09d08a1c");
extern const char n089bd1f8_14[] __asm__("s_0971b660");
extern const CHBTraceInfo t089bd1f8_15 __asm__("d_09d08a10");
extern const char n089bd1f8_15[] __asm__("s_0971b6a4");
extern const CHBTraceInfo t089bd1f8_16 __asm__("d_09d08a04");
extern const char n089bd1f8_16[] __asm__("s_0971b6e8");
void f089bd1f8(int initialize, int priority) __asm__("FUN_089bd1f8");

void f089bd1f8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t089bd1f8_0, n089bd1f8_0);
    if (int c = g)
        traceInfoInit(&t089bd1f8_1, n089bd1f8_1);
    if (int c = g)
        traceInfoInit(&t089bd1f8_2, n089bd1f8_2);
    if (int c = g)
        traceInfoInit(&t089bd1f8_3, n089bd1f8_3);
    if (int c = g)
        traceInfoInit(&t089bd1f8_4, n089bd1f8_4);
    if (int c = g)
        traceInfoInit(&t089bd1f8_5, n089bd1f8_5);
    if (int c = g)
        traceInfoInit(&t089bd1f8_6, n089bd1f8_6);
    if (int c = g)
        traceInfoInit(&t089bd1f8_7, n089bd1f8_7);
    if (int c = g)
        traceInfoInit(&t089bd1f8_8, n089bd1f8_8);
    if (int c = g)
        traceInfoInit(&t089bd1f8_9, n089bd1f8_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t089bd1f8_10, n089bd1f8_10);
    if (int c = g)
        traceInfoInit(&t089bd1f8_11, n089bd1f8_11);
    if (int c = g)
        traceInfoInit(&t089bd1f8_12, n089bd1f8_12);
    if (int c = g)
        traceInfoInit(&t089bd1f8_13, n089bd1f8_13);
    if (int c = g)
        traceInfoInit(&t089bd1f8_14, n089bd1f8_14);
    if (int c = g)
        traceInfoInit(&t089bd1f8_15, n089bd1f8_15);
    if (int c = g)
        traceInfoInit(&t089bd1f8_16, n089bd1f8_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089bd1f8_16);
    if (int c = g)
        traceInfoFini(&t089bd1f8_15);
    if (int c = g)
        traceInfoFini(&t089bd1f8_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089bd1f8_13);
    if (int c = g)
        traceInfoFini(&t089bd1f8_12);
    if (int c = g)
        traceInfoFini(&t089bd1f8_11);
    if (int c = g)
        traceInfoFini(&t089bd1f8_10);
    if (int c = g)
        traceInfoFini(&t089bd1f8_9);
    if (int c = g)
        traceInfoFini(&t089bd1f8_8);
    if (int c = g)
        traceInfoFini(&t089bd1f8_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089bd1f8_6);
    if (int c = g)
        traceInfoFini(&t089bd1f8_5);
    if (int c = g)
        traceInfoFini(&t089bd1f8_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t089bd1f8_3);
    if (int c = g)
        traceInfoFini(&t089bd1f8_2);
    if (int c = g)
        traceInfoFini(&t089bd1f8_1);
    if (int c = g)
        traceInfoFini(&t089bd1f8_0);
}

extern const CHBTraceInfo t08fa1348_0 __asm__("d_09d77ac8");
extern const char n08fa1348_0[] __asm__("s_0994a364");
extern const CHBTraceInfo t08fa1348_1 __asm__("d_09d77abc");
extern const char n08fa1348_1[] __asm__("s_0994a3a8");
extern const CHBTraceInfo t08fa1348_2 __asm__("d_09d77ab0");
extern const char n08fa1348_2[] __asm__("s_0994a3e4");
void f08fa1348(int initialize, int priority) __asm__("FUN_08fa1348");

void f08fa1348(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08fa1348_0, n08fa1348_0);
    if (int c = g)
        traceInfoInit(&t08fa1348_1, n08fa1348_1);
    if (int c = g)
        traceInfoInit(&t08fa1348_2, n08fa1348_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa1348_2);
    if (int c = g)
        traceInfoFini(&t08fa1348_1);
    if (int c = g)
        traceInfoFini(&t08fa1348_0);
}

extern const CHBTraceInfo t08fa2f44_0 __asm__("d_09d77c64");
extern const char n08fa2f44_0[] __asm__("s_0994b50c");
extern const CHBTraceInfo t08fa2f44_1 __asm__("d_09d77c58");
extern const char n08fa2f44_1[] __asm__("s_0994b544");
extern const CHBTraceInfo t08fa2f44_2 __asm__("d_09d77c4c");
extern const char n08fa2f44_2[] __asm__("s_0994b580");
extern const CHBTraceInfo t08fa2f44_3 __asm__("d_09d77c40");
extern const char n08fa2f44_3[] __asm__("s_0994b5b8");
extern const CHBTraceInfo t08fa2f44_4 __asm__("d_09d77c34");
extern const char n08fa2f44_4[] __asm__("s_0994b5f8");
extern const CHBTraceInfo t08fa2f44_5 __asm__("d_09d77c28");
extern const char n08fa2f44_5[] __asm__("s_0994b62c");
extern const CHBTraceInfo t08fa2f44_6 __asm__("d_09d77c1c");
extern const char n08fa2f44_6[] __asm__("s_0994b660");
extern const CHBTraceInfo t08fa2f44_7 __asm__("d_09d77c10");
extern const char n08fa2f44_7[] __asm__("s_0994b694");
extern const CHBTraceInfo t08fa2f44_8 __asm__("d_09d77c04");
extern const char n08fa2f44_8[] __asm__("s_0994b6c8");
extern const CHBTraceInfo t08fa2f44_9 __asm__("d_09d77bf8");
extern const char n08fa2f44_9[] __asm__("s_0994b6fc");
extern const CHBTraceInfo t08fa2f44_10 __asm__("d_09d77bec");
extern const char n08fa2f44_10[] __asm__("s_0994b730");
extern const CHBTraceInfo t08fa2f44_11 __asm__("d_09d77be0");
extern const char n08fa2f44_11[] __asm__("s_0994b764");
extern const CHBTraceInfo t08fa2f44_12 __asm__("d_09d77bd4");
extern const char n08fa2f44_12[] __asm__("s_0994b798");
extern const CHBTraceInfo t08fa2f44_13 __asm__("d_09d77bc8");
extern const char n08fa2f44_13[] __asm__("s_0994b7d8");
extern const CHBTraceInfo t08fa2f44_14 __asm__("d_09d77bbc");
extern const char n08fa2f44_14[] __asm__("s_0994b810");
extern const CHBTraceInfo t08fa2f44_15 __asm__("d_09d77bb0");
extern const char n08fa2f44_15[] __asm__("s_0994b844");
extern const CHBTraceInfo t08fa2f44_16 __asm__("d_09d77ba4");
extern const char n08fa2f44_16[] __asm__("s_0994b87c");
void f08fa2f44(int initialize, int priority) __asm__("FUN_08fa2f44");

void f08fa2f44(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08fa2f44_0, n08fa2f44_0);
    if (int c = g)
        traceInfoInit(&t08fa2f44_1, n08fa2f44_1);
    if (int c = g)
        traceInfoInit(&t08fa2f44_2, n08fa2f44_2);
    if (int c = g)
        traceInfoInit(&t08fa2f44_3, n08fa2f44_3);
    if (int c = g)
        traceInfoInit(&t08fa2f44_4, n08fa2f44_4);
    if (int c = g)
        traceInfoInit(&t08fa2f44_5, n08fa2f44_5);
    if (int c = g)
        traceInfoInit(&t08fa2f44_6, n08fa2f44_6);
    if (int c = g)
        traceInfoInit(&t08fa2f44_7, n08fa2f44_7);
    if (int c = g)
        traceInfoInit(&t08fa2f44_8, n08fa2f44_8);
    if (int c = g)
        traceInfoInit(&t08fa2f44_9, n08fa2f44_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08fa2f44_10, n08fa2f44_10);
    if (int c = g)
        traceInfoInit(&t08fa2f44_11, n08fa2f44_11);
    if (int c = g)
        traceInfoInit(&t08fa2f44_12, n08fa2f44_12);
    if (int c = g)
        traceInfoInit(&t08fa2f44_13, n08fa2f44_13);
    if (int c = g)
        traceInfoInit(&t08fa2f44_14, n08fa2f44_14);
    if (int c = g)
        traceInfoInit(&t08fa2f44_15, n08fa2f44_15);
    if (int c = g)
        traceInfoInit(&t08fa2f44_16, n08fa2f44_16);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa2f44_16);
    if (int c = g)
        traceInfoFini(&t08fa2f44_15);
    if (int c = g)
        traceInfoFini(&t08fa2f44_14);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa2f44_13);
    if (int c = g)
        traceInfoFini(&t08fa2f44_12);
    if (int c = g)
        traceInfoFini(&t08fa2f44_11);
    if (int c = g)
        traceInfoFini(&t08fa2f44_10);
    if (int c = g)
        traceInfoFini(&t08fa2f44_9);
    if (int c = g)
        traceInfoFini(&t08fa2f44_8);
    if (int c = g)
        traceInfoFini(&t08fa2f44_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa2f44_6);
    if (int c = g)
        traceInfoFini(&t08fa2f44_5);
    if (int c = g)
        traceInfoFini(&t08fa2f44_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa2f44_3);
    if (int c = g)
        traceInfoFini(&t08fa2f44_2);
    if (int c = g)
        traceInfoFini(&t08fa2f44_1);
    if (int c = g)
        traceInfoFini(&t08fa2f44_0);
}

extern const CHBTraceInfo t08fa349c_0 __asm__("d_09d77c88");
extern const char n08fa349c_0[] __asm__("s_0994b95c");
extern const CHBTraceInfo t08fa349c_1 __asm__("d_09d77c7c");
extern const char n08fa349c_1[] __asm__("s_0994b998");
extern const CHBTraceInfo t08fa349c_2 __asm__("d_09d77c70");
extern const char n08fa349c_2[] __asm__("s_0994b9d4");
void f08fa349c(int initialize, int priority) __asm__("FUN_08fa349c");

void f08fa349c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08fa349c_0, n08fa349c_0);
    if (int c = g)
        traceInfoInit(&t08fa349c_1, n08fa349c_1);
    if (int c = g)
        traceInfoInit(&t08fa349c_2, n08fa349c_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa349c_2);
    if (int c = g)
        traceInfoFini(&t08fa349c_1);
    if (int c = g)
        traceInfoFini(&t08fa349c_0);
}

extern const CHBTraceInfo t08fa3780_0 __asm__("d_09d77cac");
extern const char n08fa3780_0[] __asm__("s_0994bab4");
extern const CHBTraceInfo t08fa3780_1 __asm__("d_09d77ca0");
extern const char n08fa3780_1[] __asm__("s_0994baf0");
extern const CHBTraceInfo t08fa3780_2 __asm__("d_09d77c94");
extern const char n08fa3780_2[] __asm__("s_0994bb2c");
void f08fa3780(int initialize, int priority) __asm__("FUN_08fa3780");

void f08fa3780(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08fa3780_0, n08fa3780_0);
    if (int c = g)
        traceInfoInit(&t08fa3780_1, n08fa3780_1);
    if (int c = g)
        traceInfoInit(&t08fa3780_2, n08fa3780_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa3780_2);
    if (int c = g)
        traceInfoFini(&t08fa3780_1);
    if (int c = g)
        traceInfoFini(&t08fa3780_0);
}

extern const CHBTraceInfo t08fa3a78_0 __asm__("d_09d77cd0");
extern const char n08fa3a78_0[] __asm__("s_0994bc08");
extern const CHBTraceInfo t08fa3a78_1 __asm__("d_09d77cc4");
extern const char n08fa3a78_1[] __asm__("s_0994bc44");
extern const CHBTraceInfo t08fa3a78_2 __asm__("d_09d77cb8");
extern const char n08fa3a78_2[] __asm__("s_0994bc7c");
void f08fa3a78(int initialize, int priority) __asm__("FUN_08fa3a78");

void f08fa3a78(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08fa3a78_0, n08fa3a78_0);
    if (int c = g)
        traceInfoInit(&t08fa3a78_1, n08fa3a78_1);
    if (int c = g)
        traceInfoInit(&t08fa3a78_2, n08fa3a78_2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa3a78_2);
    if (int c = g)
        traceInfoFini(&t08fa3a78_1);
    if (int c = g)
        traceInfoFini(&t08fa3a78_0);
}

extern const CHBTraceInfo t08fa65d4_0 __asm__("d_09d77ffc");
extern const char n08fa65d4_0[] __asm__("s_0994d9f4");
extern const CHBTraceInfo t08fa65d4_1 __asm__("d_09d77ff0");
extern const char n08fa65d4_1[] __asm__("s_0994da2c");
void f08fa65d4(int initialize, int priority) __asm__("FUN_08fa65d4");

void f08fa65d4(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t08fa65d4_0, n08fa65d4_0);
    if (int c = g)
        traceInfoInit(&t08fa65d4_1, n08fa65d4_1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t08fa65d4_1);
    if (int c = g)
        traceInfoFini(&t08fa65d4_0);
}

extern const CHBTraceInfo t0907509c_0 __asm__("d_09d7e2d4");
extern const char n0907509c_0[] __asm__("s_0998cd44");
extern const CHBTraceInfo t0907509c_1 __asm__("d_09d7e2c8");
extern const char n0907509c_1[] __asm__("s_0998cd8c");
extern const CHBTraceInfo t0907509c_2 __asm__("d_09d7e2bc");
extern const char n0907509c_2[] __asm__("s_0998cdd4");
extern const CHBTraceInfo t0907509c_3 __asm__("d_09d7e2b0");
extern const char n0907509c_3[] __asm__("s_0998ce1c");
extern const CHBTraceInfo t0907509c_4 __asm__("d_09d7e2a4");
extern const char n0907509c_4[] __asm__("s_0998ce64");
extern const CHBTraceInfo t0907509c_5 __asm__("d_09d7e298");
extern const char n0907509c_5[] __asm__("s_0998ceac");
extern const CHBTraceInfo t0907509c_6 __asm__("d_09d7e28c");
extern const char n0907509c_6[] __asm__("s_0998cef4");
void f0907509c(int initialize, int priority) __asm__("FUN_0907509c");

void f0907509c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0907509c_0, n0907509c_0);
    if (int c = g)
        traceInfoInit(&t0907509c_1, n0907509c_1);
    if (int c = g)
        traceInfoInit(&t0907509c_2, n0907509c_2);
    if (int c = g)
        traceInfoInit(&t0907509c_3, n0907509c_3);
    if (int c = g)
        traceInfoInit(&t0907509c_4, n0907509c_4);
    if (int c = g)
        traceInfoInit(&t0907509c_5, n0907509c_5);
    if (int c = g)
        traceInfoInit(&t0907509c_6, n0907509c_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0907509c_6);
    if (int c = g)
        traceInfoFini(&t0907509c_5);
    if (int c = g)
        traceInfoFini(&t0907509c_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0907509c_3);
    if (int c = g)
        traceInfoFini(&t0907509c_2);
    if (int c = g)
        traceInfoFini(&t0907509c_1);
    if (int c = g)
        traceInfoFini(&t0907509c_0);
}

extern const CHBTraceInfo t090772b0_0 __asm__("d_09d7e334");
extern const char n090772b0_0[] __asm__("s_0998d48c");
extern const CHBTraceInfo t090772b0_1 __asm__("d_09d7e328");
extern const char n090772b0_1[] __asm__("s_0998d4d4");
extern const CHBTraceInfo t090772b0_2 __asm__("d_09d7e31c");
extern const char n090772b0_2[] __asm__("s_0998d51c");
extern const CHBTraceInfo t090772b0_3 __asm__("d_09d7e310");
extern const char n090772b0_3[] __asm__("s_0998d564");
extern const CHBTraceInfo t090772b0_4 __asm__("d_09d7e304");
extern const char n090772b0_4[] __asm__("s_0998d5ac");
extern const CHBTraceInfo t090772b0_5 __asm__("d_09d7e2f8");
extern const char n090772b0_5[] __asm__("s_0998d5f8");
extern const CHBTraceInfo t090772b0_6 __asm__("d_09d7e2ec");
extern const char n090772b0_6[] __asm__("s_0998d644");
extern const CHBTraceInfo t090772b0_7 __asm__("d_09d7e2e0");
extern const char n090772b0_7[] __asm__("s_0998d688");
void f090772b0(int initialize, int priority) __asm__("FUN_090772b0");

void f090772b0(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t090772b0_0, n090772b0_0);
    if (int c = g)
        traceInfoInit(&t090772b0_1, n090772b0_1);
    if (int c = g)
        traceInfoInit(&t090772b0_2, n090772b0_2);
    if (int c = g)
        traceInfoInit(&t090772b0_3, n090772b0_3);
    if (int c = g)
        traceInfoInit(&t090772b0_4, n090772b0_4);
    if (int c = g)
        traceInfoInit(&t090772b0_5, n090772b0_5);
    if (int c = g)
        traceInfoInit(&t090772b0_6, n090772b0_6);
    if (int c = g)
        traceInfoInit(&t090772b0_7, n090772b0_7);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090772b0_7);
    if (int c = g)
        traceInfoFini(&t090772b0_6);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t090772b0_5);
    if (int c = g)
        traceInfoFini(&t090772b0_4);
    if (int c = g)
        traceInfoFini(&t090772b0_3);
    if (int c = g)
        traceInfoFini(&t090772b0_2);
    if (int c = g)
        traceInfoFini(&t090772b0_1);
    if (int c = g)
        traceInfoFini(&t090772b0_0);
}

extern const CHBTraceInfo t0907924c_0 __asm__("d_09d7e3dc");
extern const char n0907924c_0[] __asm__("s_0998d9dc");
extern const CHBTraceInfo t0907924c_1 __asm__("d_09d7e3d0");
extern const char n0907924c_1[] __asm__("s_0998da2c");
extern const CHBTraceInfo t0907924c_2 __asm__("d_09d7e3c4");
extern const char n0907924c_2[] __asm__("s_0998da78");
extern const CHBTraceInfo t0907924c_3 __asm__("d_09d7e3b8");
extern const char n0907924c_3[] __asm__("s_0998dac4");
extern const CHBTraceInfo t0907924c_4 __asm__("d_09d7e3ac");
extern const char n0907924c_4[] __asm__("s_0998db10");
extern const CHBTraceInfo t0907924c_5 __asm__("d_09d7e3a0");
extern const char n0907924c_5[] __asm__("s_0998db5c");
extern const CHBTraceInfo t0907924c_6 __asm__("d_09d7e394");
extern const char n0907924c_6[] __asm__("s_0998dba8");
extern const CHBTraceInfo t0907924c_7 __asm__("d_09d7e388");
extern const char n0907924c_7[] __asm__("s_0998dbf4");
extern const CHBTraceInfo t0907924c_8 __asm__("d_09d7e37c");
extern const char n0907924c_8[] __asm__("s_0998dc44");
extern const CHBTraceInfo t0907924c_9 __asm__("d_09d7e370");
extern const char n0907924c_9[] __asm__("s_0998dc98");
extern const CHBTraceInfo t0907924c_10 __asm__("d_09d7e364");
extern const char n0907924c_10[] __asm__("s_0998dce4");
extern const CHBTraceInfo t0907924c_11 __asm__("d_09d7e358");
extern const char n0907924c_11[] __asm__("s_0998dd30");
extern const CHBTraceInfo t0907924c_12 __asm__("d_09d7e34c");
extern const char n0907924c_12[] __asm__("s_0998dd7c");
extern const CHBTraceInfo t0907924c_13 __asm__("d_09d7e340");
extern const char n0907924c_13[] __asm__("s_0998ddcc");
void f0907924c(int initialize, int priority) __asm__("FUN_0907924c");

void f0907924c(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0907924c_0, n0907924c_0);
    if (int c = g)
        traceInfoInit(&t0907924c_1, n0907924c_1);
    if (int c = g)
        traceInfoInit(&t0907924c_2, n0907924c_2);
    if (int c = g)
        traceInfoInit(&t0907924c_3, n0907924c_3);
    if (int c = g)
        traceInfoInit(&t0907924c_4, n0907924c_4);
    if (int c = g)
        traceInfoInit(&t0907924c_5, n0907924c_5);
    if (int c = g)
        traceInfoInit(&t0907924c_6, n0907924c_6);
    if (int c = g)
        traceInfoInit(&t0907924c_7, n0907924c_7);
    if (int c = g)
        traceInfoInit(&t0907924c_8, n0907924c_8);
    if (int c = g)
        traceInfoInit(&t0907924c_9, n0907924c_9);
    g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&t0907924c_10, n0907924c_10);
    if (int c = g)
        traceInfoInit(&t0907924c_11, n0907924c_11);
    if (int c = g)
        traceInfoInit(&t0907924c_12, n0907924c_12);
    if (int c = g)
        traceInfoInit(&t0907924c_13, n0907924c_13);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0907924c_13);
    if (int c = g)
        traceInfoFini(&t0907924c_12);
    if (int c = g)
        traceInfoFini(&t0907924c_11);
    if (int c = g)
        traceInfoFini(&t0907924c_10);
    if (int c = g)
        traceInfoFini(&t0907924c_9);
    if (int c = g)
        traceInfoFini(&t0907924c_8);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0907924c_7);
    if (int c = g)
        traceInfoFini(&t0907924c_6);
    if (int c = g)
        traceInfoFini(&t0907924c_5);
    if (int c = g)
        traceInfoFini(&t0907924c_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&t0907924c_3);
    if (int c = g)
        traceInfoFini(&t0907924c_2);
    if (int c = g)
        traceInfoFini(&t0907924c_1);
    if (int c = g)
        traceInfoFini(&t0907924c_0);
}

