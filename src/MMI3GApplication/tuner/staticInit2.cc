/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo traceTTSPersistenceData0 __asm__("d_09d07ea8");
extern const char nameTTSPersistenceData0[] __asm__("s_09711e64");
extern const CHBTraceInfo traceTTSPersistenceData1 __asm__("d_09d07e9c");
extern const char nameTTSPersistenceData1[] __asm__("s_09711ea8");
extern const CHBTraceInfo traceTTSAudioHandler0 __asm__("d_09d07eb4");
extern const char nameTTSAudioHandler0[] __asm__("s_09712048");
extern const CHBTraceInfo traceTVTunerPresCtrlPersistence0 __asm__("d_09d0852c");
extern const char nameTVTunerPresCtrlPersistence0[] __asm__("s_09715ae4");
extern const CHBTraceInfo traceTVTunerPresCtrlPersistence1 __asm__("d_09d08520");
extern const char nameTVTunerPresCtrlPersistence1[] __asm__("s_09715b30");
extern const CHBTraceInfo traceTVTunerPresCtrlPersistence2 __asm__("d_09d08514");
extern const char nameTVTunerPresCtrlPersistence2[] __asm__("s_09715b78");
extern const CHBTraceInfo traceTVTunerPresCtrlPersistence3 __asm__("d_09d08508");
extern const char nameTVTunerPresCtrlPersistence3[] __asm__("s_09715bc0");
extern const CHBTraceInfo traceTVTunerPresCtrlPersistence4 __asm__("d_09d084fc");
extern const char nameTVTunerPresCtrlPersistence4[] __asm__("s_09715c04");
extern const CHBTraceInfo traceSGTextToSpeechDevice0 __asm__("d_09cdcea8");
extern const char nameSGTextToSpeechDevice0[] __asm__("s_09522558");

void staticInitTTSPersistenceData(int initialize, int priority) __asm__("FUN_089abafc");

void staticInitTTSPersistenceData(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceTTSPersistenceData0, nameTTSPersistenceData0);
    if (int c = g)
        traceInfoInit(&traceTTSPersistenceData1, nameTTSPersistenceData1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceTTSPersistenceData1);
    if (int c = g)
        traceInfoFini(&traceTTSPersistenceData0);
}

void staticInitTTSAudioHandler(int initialize, int priority) __asm__("FUN_089abde4");

void staticInitTTSAudioHandler(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceTTSAudioHandler0, nameTTSAudioHandler0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceTTSAudioHandler0);
}

void staticInitTVTunerPresCtrlPersistence(int initialize, int priority) __asm__("FUN_089b201c");

void staticInitTVTunerPresCtrlPersistence(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceTVTunerPresCtrlPersistence0, nameTVTunerPresCtrlPersistence0);
    if (int c = g)
        traceInfoInit(&traceTVTunerPresCtrlPersistence1, nameTVTunerPresCtrlPersistence1);
    if (int c = g)
        traceInfoInit(&traceTVTunerPresCtrlPersistence2, nameTVTunerPresCtrlPersistence2);
    if (int c = g)
        traceInfoInit(&traceTVTunerPresCtrlPersistence3, nameTVTunerPresCtrlPersistence3);
    if (int c = g)
        traceInfoInit(&traceTVTunerPresCtrlPersistence4, nameTVTunerPresCtrlPersistence4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceTVTunerPresCtrlPersistence4);
    if (int c = g)
        traceInfoFini(&traceTVTunerPresCtrlPersistence3);
    if (int c = g)
        traceInfoFini(&traceTVTunerPresCtrlPersistence2);
    if (int c = g)
        traceInfoFini(&traceTVTunerPresCtrlPersistence1);
    if (int c = g)
        traceInfoFini(&traceTVTunerPresCtrlPersistence0);
}

void staticInitSGTextToSpeechDevice(int initialize, int priority) __asm__("FUN_08487774");

void staticInitSGTextToSpeechDevice(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceSGTextToSpeechDevice0, nameSGTextToSpeechDevice0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceSGTextToSpeechDevice0);
}
