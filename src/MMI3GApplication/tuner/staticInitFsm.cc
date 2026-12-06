/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void globalInit(const CHBTraceInfo *info, const char *arg) __asm__("FUN_08078040");
void globalFini(const CHBTraceInfo *info) __asm__("FUN_08077774");
extern const CHBTraceInfo trace083599040 __asm__("d_09cd8f2c");
extern const char name083599040[] __asm__("d_09492a78");
extern const CHBTraceInfo trace083599041 __asm__("d_09cd8f20");
extern const char name083599041[] __asm__("s_09492a7c");
extern const CHBTraceInfo trace083599042 __asm__("d_09cd8f14");
extern const char name083599042[] __asm__("s_09492ac8");
extern const CHBTraceInfo trace083599043 __asm__("d_09cd8f08");
extern const char name083599043[] __asm__("s_09492b0c");
extern const CHBTraceInfo trace0835d7300 __asm__("d_09cd8ff4");
extern const char name0835d7300[] __asm__("d_094932f0");
extern const CHBTraceInfo trace0835d7301 __asm__("d_09cd8fe8");
extern const char name0835d7301[] __asm__("s_094932f4");
extern const CHBTraceInfo trace0835d7302 __asm__("d_09cd8fdc");
extern const char name0835d7302[] __asm__("s_09493330");
extern const CHBTraceInfo trace0835d7303 __asm__("d_09cd8fd0");
extern const char name0835d7303[] __asm__("s_09493374");
extern const CHBTraceInfo trace0835d7304 __asm__("d_09cd8fc4");
extern const char name0835d7304[] __asm__("s_094933b8");
extern const CHBTraceInfo trace0835ddb00 __asm__("d_09cd9028");
extern const char name0835ddb00[] __asm__("d_094934d0");
extern const CHBTraceInfo trace0835ddb01 __asm__("d_09cd901c");
extern const char name0835ddb01[] __asm__("s_094934d4");
extern const CHBTraceInfo trace0835ddb02 __asm__("d_09cd9010");
extern const char name0835ddb02[] __asm__("s_0949350c");
extern const CHBTraceInfo trace0835ddb03 __asm__("d_09cd9004");
extern const char name0835ddb03[] __asm__("s_0949354c");
extern const CHBTraceInfo trace0835ddb04 __asm__("d_09cd8ff8");
extern const char name0835ddb04[] __asm__("s_0949358c");
extern const CHBTraceInfo trace0835ffd80 __asm__("d_09cd9060");
extern const char name0835ffd80[] __asm__("d_094937d4");
extern const CHBTraceInfo trace0835ffd81 __asm__("d_09cd9054");
extern const char name0835ffd81[] __asm__("s_094937d8");
extern const CHBTraceInfo trace0835ffd82 __asm__("d_09cd9048");
extern const char name0835ffd82[] __asm__("s_09493810");
extern const CHBTraceInfo trace0835ffd83 __asm__("d_09cd903c");
extern const char name0835ffd83[] __asm__("s_09493848");
extern const CHBTraceInfo trace0835ffd84 __asm__("d_09cd9030");
extern const char name0835ffd84[] __asm__("s_0949388c");
extern const CHBTraceInfo trace08360f6c0 __asm__("d_09cd907c");
extern const char name08360f6c0[] __asm__("d_0949398c");
extern const CHBTraceInfo trace08360f6c1 __asm__("d_09cd9070");
extern const char name08360f6c1[] __asm__("s_09493990");
extern const CHBTraceInfo trace08360f6c2 __asm__("d_09cd9064");
extern const char name08360f6c2[] __asm__("s_094939dc");
extern const CHBTraceInfo trace083632340 __asm__("d_09cd90a4");
extern const char name083632340[] __asm__("d_09493c9c");
extern const CHBTraceInfo trace083632341 __asm__("d_09cd9098");
extern const char name083632341[] __asm__("s_09493ca0");
extern const CHBTraceInfo trace083632342 __asm__("d_09cd908c");
extern const char name083632342[] __asm__("s_09493cec");
extern const CHBTraceInfo trace083632343 __asm__("d_09cd9080");
extern const char name083632343[] __asm__("s_09493d30");
extern const CHBTraceInfo trace083636100 __asm__("d_09cd90b8");
extern const char name083636100[] __asm__("d_09493e10");
extern const CHBTraceInfo trace083636101 __asm__("d_09cd90ac");
extern const char name083636101[] __asm__("s_09493e14");
extern const CHBTraceInfo trace083638cc0 __asm__("d_09cd90c8");
extern const char name083638cc0[] __asm__("d_09493ee8");
extern const CHBTraceInfo trace083638cc1 __asm__("d_09cd90bc");
extern const char name083638cc1[] __asm__("s_09493eec");
extern const CHBTraceInfo trace08364fcc0 __asm__("d_09cd9100");
extern const char name08364fcc0[] __asm__("d_0949438c");
extern const CHBTraceInfo trace08364fcc1 __asm__("d_09cd90f4");
extern const char name08364fcc1[] __asm__("s_09494390");
extern const CHBTraceInfo trace08364fcc2 __asm__("d_09cd90e8");
extern const char name08364fcc2[] __asm__("s_094943cc");
extern const CHBTraceInfo trace08364fcc3 __asm__("d_09cd90dc");
extern const char name08364fcc3[] __asm__("s_0949440c");
extern const CHBTraceInfo trace08364fcc4 __asm__("d_09cd90d0");
extern const char name08364fcc4[] __asm__("s_09494454");

void staticInit08359904(int initialize, int priority) __asm__("FUN_08359904");

void staticInit08359904(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace083599040, name083599040);
    if (int c = g)
        traceInfoInit(&trace083599041, name083599041);
    if (int c = g)
        traceInfoInit(&trace083599042, name083599042);
    if (int c = g)
        traceInfoInit(&trace083599043, name083599043);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083599043);
    if (int c = g)
        traceInfoFini(&trace083599042);
    if (int c = g)
        traceInfoFini(&trace083599041);
    if (int c = g)
        globalFini(&trace083599040);
}

void staticInit0835d730(int initialize, int priority) __asm__("FUN_0835d730");

void staticInit0835d730(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace0835d7300, name0835d7300);
    if (int c = g)
        traceInfoInit(&trace0835d7301, name0835d7301);
    if (int c = g)
        traceInfoInit(&trace0835d7302, name0835d7302);
    if (int c = g)
        traceInfoInit(&trace0835d7303, name0835d7303);
    if (int c = g)
        traceInfoInit(&trace0835d7304, name0835d7304);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace0835d7304);
    if (int c = g)
        traceInfoFini(&trace0835d7303);
    if (int c = g)
        traceInfoFini(&trace0835d7302);
    if (int c = g)
        traceInfoFini(&trace0835d7301);
    if (int c = g)
        globalFini(&trace0835d7300);
}

void staticInit0835ddb0(int initialize, int priority) __asm__("FUN_0835ddb0");

void staticInit0835ddb0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace0835ddb00, name0835ddb00);
    if (int c = g)
        traceInfoInit(&trace0835ddb01, name0835ddb01);
    if (int c = g)
        traceInfoInit(&trace0835ddb02, name0835ddb02);
    if (int c = g)
        traceInfoInit(&trace0835ddb03, name0835ddb03);
    if (int c = g)
        traceInfoInit(&trace0835ddb04, name0835ddb04);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace0835ddb04);
    if (int c = g)
        traceInfoFini(&trace0835ddb03);
    if (int c = g)
        traceInfoFini(&trace0835ddb02);
    if (int c = g)
        traceInfoFini(&trace0835ddb01);
    if (int c = g)
        globalFini(&trace0835ddb00);
}

void staticInit0835ffd8(int initialize, int priority) __asm__("FUN_0835ffd8");

void staticInit0835ffd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace0835ffd80, name0835ffd80);
    if (int c = g)
        traceInfoInit(&trace0835ffd81, name0835ffd81);
    if (int c = g)
        traceInfoInit(&trace0835ffd82, name0835ffd82);
    if (int c = g)
        traceInfoInit(&trace0835ffd83, name0835ffd83);
    if (int c = g)
        traceInfoInit(&trace0835ffd84, name0835ffd84);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace0835ffd84);
    if (int c = g)
        traceInfoFini(&trace0835ffd83);
    if (int c = g)
        traceInfoFini(&trace0835ffd82);
    if (int c = g)
        traceInfoFini(&trace0835ffd81);
    if (int c = g)
        globalFini(&trace0835ffd80);
}

void staticInit08360f6c(int initialize, int priority) __asm__("FUN_08360f6c");

void staticInit08360f6c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace08360f6c0, name08360f6c0);
    if (int c = g)
        traceInfoInit(&trace08360f6c1, name08360f6c1);
    if (int c = g)
        traceInfoInit(&trace08360f6c2, name08360f6c2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace08360f6c2);
    if (int c = g)
        traceInfoFini(&trace08360f6c1);
    if (int c = g)
        globalFini(&trace08360f6c0);
}

void staticInit08363234(int initialize, int priority) __asm__("FUN_08363234");

void staticInit08363234(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace083632340, name083632340);
    if (int c = g)
        traceInfoInit(&trace083632341, name083632341);
    if (int c = g)
        traceInfoInit(&trace083632342, name083632342);
    if (int c = g)
        traceInfoInit(&trace083632343, name083632343);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083632343);
    if (int c = g)
        traceInfoFini(&trace083632342);
    if (int c = g)
        traceInfoFini(&trace083632341);
    if (int c = g)
        globalFini(&trace083632340);
}

void staticInit08363610(int initialize, int priority) __asm__("FUN_08363610");

void staticInit08363610(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace083636100, name083636100);
    if (int c = g)
        traceInfoInit(&trace083636101, name083636101);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083636101);
    if (int c = g)
        globalFini(&trace083636100);
}

void staticInit083638cc(int initialize, int priority) __asm__("FUN_083638cc");

void staticInit083638cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace083638cc0, name083638cc0);
    if (int c = g)
        traceInfoInit(&trace083638cc1, name083638cc1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace083638cc1);
    if (int c = g)
        globalFini(&trace083638cc0);
}

void staticInit08364fcc(int initialize, int priority) __asm__("FUN_08364fcc");

void staticInit08364fcc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        globalInit(&trace08364fcc0, name08364fcc0);
    if (int c = g)
        traceInfoInit(&trace08364fcc1, name08364fcc1);
    if (int c = g)
        traceInfoInit(&trace08364fcc2, name08364fcc2);
    if (int c = g)
        traceInfoInit(&trace08364fcc3, name08364fcc3);
    if (int c = g)
        traceInfoInit(&trace08364fcc4, name08364fcc4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace08364fcc4);
    if (int c = g)
        traceInfoFini(&trace08364fcc3);
    if (int c = g)
        traceInfoFini(&trace08364fcc2);
    if (int c = g)
        traceInfoFini(&trace08364fcc1);
    if (int c = g)
        globalFini(&trace08364fcc0);
}
