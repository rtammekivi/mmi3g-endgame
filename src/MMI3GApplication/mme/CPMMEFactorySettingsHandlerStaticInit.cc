/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBMutex;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");

extern const CHBTraceInfo traceTMMEQueryExecutorSelect __asm__("d_09cf9a7c");
extern const char textTMMEQueryExecutorSelect[] __asm__("s_09608ae4");
extern const CHBTraceInfo traceTMMEQueryExecutorValuesChanged __asm__("d_09cf9a70");
extern const char textTMMEQueryExecutorValuesChanged[] __asm__("s_09608b1c");
extern const CHBTraceInfo traceTMMEQueryExecutorRelease __asm__("d_09cf9a64");
extern const char textTMMEQueryExecutorRelease[] __asm__("s_09608b5c");
extern const CHBTraceInfo traceTMMEQueryExecutorReleaseAll __asm__("d_09cf9a58");
extern const char textTMMEQueryExecutorReleaseAll[] __asm__("s_09608b94");
extern const CHBTraceInfo traceTPMMEDMSListenerStateChanged __asm__("d_09cf9a4c");
extern const char textTPMMEDMSListenerStateChanged[] __asm__("s_09608bd0");
extern const CHBTraceInfo traceTPMMEDMSListenerSelect __asm__("d_09cf9a40");
extern const char textTPMMEDMSListenerSelect[] __asm__("s_09608c1c");
extern const CHBTraceInfo traceTPMMEDMSListenerValuesChanged __asm__("d_09cf9a34");
extern const char textTPMMEDMSListenerValuesChanged[] __asm__("s_09608c60");
extern CHBMutex mutex __asm__("d_09cf99e4");
extern const CHBTraceInfo traceCtor __asm__("d_09cf9a28");
extern const char textCtor[] __asm__("s_09608cac");
extern const CHBTraceInfo traceDtor __asm__("d_09cf9a1c");
extern const char textDtor[] __asm__("s_09608cec");
extern const CHBTraceInfo traceGetInstance __asm__("d_09cf9a10");
extern const char textGetInstance[] __asm__("s_09608d2c");
extern const CHBTraceInfo traceRegisterFactorySettingsHandlerListener __asm__("d_09cf9a04");
extern const char textRegisterFactorySettingsHandlerListener[] __asm__("s_09608d74");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09cf99f8");
extern const char textProcessEvent[] __asm__("s_09608dd4");
extern const CHBTraceInfo traceDeleteThis __asm__("d_09cf99ec");
extern const char textDeleteThis[] __asm__("s_09608e1c");

void staticInitPMMEFactorySettingsHandler(int initialize, int priority) __asm__("FUN_087ae380");

void staticInitPMMEFactorySettingsHandler(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorSelect, textTMMEQueryExecutorSelect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorValuesChanged, textTMMEQueryExecutorValuesChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorRelease, textTMMEQueryExecutorRelease);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTMMEQueryExecutorReleaseAll, textTMMEQueryExecutorReleaseAll);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTPMMEDMSListenerStateChanged, textTPMMEDMSListenerStateChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTPMMEDMSListenerSelect, textTPMMEDMSListenerSelect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTPMMEDMSListenerValuesChanged, textTPMMEDMSListenerValuesChanged);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCtor, textCtor);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDtor, textDtor);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetInstance, textGetInstance);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRegisterFactorySettingsHandlerListener, textRegisterFactorySettingsHandlerListener);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDeleteThis, textDeleteThis);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDeleteThis);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRegisterFactorySettingsHandlerListener);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetInstance);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDtor);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCtor);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTPMMEDMSListenerValuesChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTPMMEDMSListenerSelect);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTPMMEDMSListenerStateChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorReleaseAll);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorRelease);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorValuesChanged);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTMMEQueryExecutorSelect);
}
