/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void regInit(const CHBTraceInfo *info, void *fn, const char *name, const char *desc) __asm__("FUN_0807c028");
void regFini(const CHBTraceInfo *info) __asm__("FUN_0807c174");
extern const CHBTraceInfo trace08366094A __asm__("d_09cd9120");
extern const char name08366094A[] __asm__("s_09494ad4");
extern const CHBTraceInfo trace083660940 __asm__("d_09cd9104");
extern char fn083660940[] __asm__("FUN_08365c60");
extern const char name083660940[] __asm__("s_09494b04");
extern const char desc083660940[] __asm__("s_09494b28");
extern const CHBTraceInfo trace08368930A __asm__("d_09cd9180");
extern const char name08368930A[] __asm__("s_0949656c");
extern const CHBTraceInfo trace083689300 __asm__("d_09cd9164");
extern char fn083689300[] __asm__("FUN_083687a4");
extern const char name083689300[] __asm__("s_094965ac");
extern const char desc083689300[] __asm__("s_094965d8");
extern const CHBTraceInfo trace083689301 __asm__("d_09cd9148");
extern char fn083689301[] __asm__("FUN_08368814");
extern const char name083689301[] __asm__("s_094965e8");
extern const char desc083689301[] __asm__("s_09496614");
extern const CHBTraceInfo trace083689302 __asm__("d_09cd912c");
extern char fn083689302[] __asm__("FUN_083688a8");
extern const char name083689302[] __asm__("s_09496624");
extern const char desc083689302[] __asm__("s_09496648");
extern const CHBTraceInfo trace08f80650A __asm__("d_09d76b4c");
extern const char name08f80650A[] __asm__("s_09936cec");
extern const CHBTraceInfo trace08f806500 __asm__("d_09d76b30");
extern char fn08f806500[] __asm__("FUN_08f7fa78");
extern const char name08f806500[] __asm__("s_09936d38");
extern const char desc08f806500[] __asm__("s_09936d54");

void staticInit08366094(int initialize, int priority) __asm__("FUN_08366094");

void staticInit08366094(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace08366094A, name08366094A);
    if (int c = g)
        regInit(&trace083660940, fn083660940, name083660940, desc083660940);
    g = priority == k && initialize == 0;
    if (int c = g)
        regFini(&trace083660940);
    if (int c = g)
        traceInfoFini(&trace08366094A);
}

void staticInit08368930(int initialize, int priority) __asm__("FUN_08368930");

void staticInit08368930(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace08368930A, name08368930A);
    if (int c = g)
        regInit(&trace083689300, fn083689300, name083689300, desc083689300);
    if (int c = g)
        regInit(&trace083689301, fn083689301, name083689301, desc083689301);
    if (int c = g)
        regInit(&trace083689302, fn083689302, name083689302, desc083689302);
    g = priority == k && initialize == 0;
    if (int c = g)
        regFini(&trace083689302);
    if (int c = g)
        regFini(&trace083689301);
    if (int c = g)
        regFini(&trace083689300);
    if (int c = g)
        traceInfoFini(&trace08368930A);
}

void staticInit08f80650(int initialize, int priority) __asm__("FUN_08f80650");

void staticInit08f80650(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace08f80650A, name08f80650A);
    if (int c = g)
        regInit(&trace08f806500, fn08f806500, name08f806500, desc08f806500);
    g = priority == k && initialize == 0;
    if (int c = g)
        regFini(&trace08f806500);
    if (int c = g)
        traceInfoFini(&trace08f80650A);
}
