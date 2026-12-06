/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo trace089bea68 __asm__("d_09d08af8");
extern const char name089bea68[] __asm__("s_0971b880");
void staticInit089bea68(int initialize, int priority) __asm__("FUN_089bea64");

void staticInit089bea68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace089bea68, name089bea68);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace089bea68);
}

extern const CHBTraceInfo trace089c3268 __asm__("d_09d08c18");
extern const char name089c3268[] __asm__("s_0971ca7c");
void staticInit089c3268(int initialize, int priority) __asm__("FUN_089c3264");

void staticInit089c3268(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace089c3268, name089c3268);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace089c3268);
}

extern const CHBTraceInfo trace089c347c __asm__("d_09d08c24");
extern const char name089c347c[] __asm__("s_0971cab8");
void staticInit089c347c(int initialize, int priority) __asm__("FUN_089c3478");

void staticInit089c347c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace089c347c, name089c347c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace089c347c);
}

extern const CHBTraceInfo trace089c3910 __asm__("d_09d08c28");
extern const char name089c3910[] __asm__("s_0971cbc4");
void staticInit089c3910(int initialize, int priority) __asm__("FUN_089c390c");

void staticInit089c3910(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace089c3910, name089c3910);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace089c3910);
}

extern const CHBTraceInfo trace089c42dc __asm__("d_09d08c34");
extern const char name089c42dc[] __asm__("s_0971ccf0");
void staticInit089c42dc(int initialize, int priority) __asm__("FUN_089c42d8");

void staticInit089c42dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace089c42dc, name089c42dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace089c42dc);
}

extern const CHBTraceInfo trace089c4838 __asm__("d_09d08c40");
extern const char name089c4838[] __asm__("s_0971cd44");
void staticInit089c4838(int initialize, int priority) __asm__("FUN_089c4834");

void staticInit089c4838(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace089c4838, name089c4838);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace089c4838);
}

