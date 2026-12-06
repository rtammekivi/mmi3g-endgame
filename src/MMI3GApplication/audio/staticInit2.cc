/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo traceAudioMngPersistence __asm__("d_09cd918c");
extern const char nameAudioMngPersistence[] __asm__("s_09496fd4");
extern const CHBTraceInfo traceAmpLCFromAmp __asm__("d_09cd91a4");
extern const char nameAmpLCFromAmp[] __asm__("s_09498318");
extern const CHBTraceInfo traceAudioManagementInternalEvent __asm__("d_09cd91bc");
extern const char nameAudioManagementInternalEvent[] __asm__("s_094986bc");
extern const CHBTraceInfo traceAudioSourceSinkMappingAll __asm__("d_09cd9568");
extern const char nameAudioSourceSinkMappingAll[] __asm__("s_094e245c");
extern const CHBTraceInfo traceAmpLCToSC __asm__("d_09cd9574");
extern const char nameAmpLCToSC[] __asm__("s_094e2568");
extern const CHBTraceInfo traceAmpLCToAmp __asm__("d_09cd9580");
extern const char nameAmpLCToAmp[] __asm__("s_094e2bcc");
extern const CHBTraceInfo traceAudioTransitionHandler __asm__("d_09cd95e4");
extern const char nameAudioTransitionHandler[] __asm__("s_094e4494");

void staticInitAudioMngPersistence(int initialize, int priority) __asm__("FUN_0836a5a0");

void staticInitAudioMngPersistence(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAudioMngPersistence, nameAudioMngPersistence);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAudioMngPersistence);
}

void staticInitAmpLCFromAmp(int initialize, int priority) __asm__("FUN_0836f3ec");

void staticInitAmpLCFromAmp(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAmpLCFromAmp, nameAmpLCFromAmp);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAmpLCFromAmp);
}

void staticInitAudioManagementInternalEvent(int initialize, int priority) __asm__("FUN_083703b0");

void staticInitAudioManagementInternalEvent(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceAudioManagementInternalEvent, nameAudioManagementInternalEvent);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&traceAudioManagementInternalEvent);
}

void staticInitAudioSourceSinkMappingAll(int initialize, int priority) __asm__("FUN_08381f14");

void staticInitAudioSourceSinkMappingAll(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAudioSourceSinkMappingAll, nameAudioSourceSinkMappingAll);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAudioSourceSinkMappingAll);
}

void staticInitAmpLCToSC(int initialize, int priority) __asm__("FUN_083822e8");

void staticInitAmpLCToSC(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAmpLCToSC, nameAmpLCToSC);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAmpLCToSC);
}

void staticInitAmpLCToAmp(int initialize, int priority) __asm__("FUN_083838b0");

void staticInitAmpLCToAmp(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAmpLCToAmp, nameAmpLCToAmp);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAmpLCToAmp);
}

void staticInitAudioTransitionHandler(int initialize, int priority) __asm__("FUN_083875ec");

void staticInitAudioTransitionHandler(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceAudioTransitionHandler, nameAudioTransitionHandler);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceAudioTransitionHandler);
}
