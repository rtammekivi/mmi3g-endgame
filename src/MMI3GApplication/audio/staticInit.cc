/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceAmpResolver __asm__("d_09cd9198");
extern const CHBTraceInfo traceAmpLC __asm__("d_09cd91b0");
extern const CHBTraceInfo traceAudioTable __asm__("d_09cd9514");
extern const char nameAmpResolver[] __asm__("s_09497278");
extern const char nameAmpLC[] __asm__("s_09498678");
extern const char nameAudioTable[] __asm__("s_094e05b4");

void staticInitAmpResolver(int initialize, int priority) __asm__("FUN_0836db58");

void staticInitAmpResolver(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAmpResolver, nameAmpResolver);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAmpResolver);
}

void staticInitAmpLC(int initialize, int priority) __asm__("FUN_083702cc");

void staticInitAmpLC(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAmpLC, nameAmpLC);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAmpLC);
}

void staticInitAudioTable(int initialize, int priority) __asm__("FUN_0837dacc");

void staticInitAudioTable(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAudioTable, nameAudioTable);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAudioTable);
}
