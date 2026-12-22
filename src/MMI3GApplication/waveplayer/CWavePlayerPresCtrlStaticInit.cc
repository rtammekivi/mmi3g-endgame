/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

struct CEvTime;
class CRequestInfo;
class CParameterInfo;
typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *trace, const char *name) __asm__("FUN_0807c028");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int direction) __asm__("FUN_0807b720");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void evTimeCopy(CEvTime *time, const CEvTime *from) __asm__("FUN_08084d7e");
void evTimeFini(CEvTime *time) __asm__("FUN_08084da2");

extern CEvTime wavePlayerTimeout __asm__("d_09d08970");
extern const CEvTime zeroTime __asm__("d_09a6b5e8");
extern const CHBTraceInfo traceCtor __asm__("d_09d08964");
extern const char textCtor[] __asm__("s_0971978c");
extern const CHBTraceInfo traceRequestAudioTrigger __asm__("d_09d08958");
extern const char textRequestAudioTrigger[] __asm__("s_097197cc");
extern const CHBTraceInfo traceRequestAudioTriggerDefaultTone __asm__("d_09d0894c");
extern const char textRequestAudioTriggerDefaultTone[] __asm__("s_09719818");
extern const CHBTraceInfo traceSendResponse __asm__("d_09d08940");
extern const char textSendResponse[] __asm__("s_09719870");
extern const CHBTraceInfo traceRequestSetPlayTone __asm__("d_09d08934");
extern const char textRequestSetPlayTone[] __asm__("s_097198b8");
extern const CHBTraceInfo traceProcessLogDevInfoEvent __asm__("d_09d08928");
extern const char textProcessLogDevInfoEvent[] __asm__("s_09719904");
extern const CHBTraceInfo traceProcessAMEvent __asm__("d_09d0891c");
extern const char textProcessAMEvent[] __asm__("s_09719954");
extern const CHBTraceInfo traceProcessFunctionID __asm__("d_09d08910");
extern const char textProcessFunctionID[] __asm__("s_0971999c");
extern const CHBTraceInfo traceOnAMAvailable __asm__("d_09d08904");
extern const char textOnAMAvailable[] __asm__("s_097199e8");
extern const CHBTraceInfo traceProcessWaveSetup __asm__("d_09d088f8");
extern const char textProcessWaveSetup[] __asm__("s_09719a30");
extern const CHBTraceInfo traceProcessWavePlay __asm__("d_09d088ec");
extern const char textProcessWavePlay[] __asm__("s_09719a7c");
extern const CHBTraceInfo traceSwitchState __asm__("d_09d088e0");
extern const char textSwitchState[] __asm__("s_09719ac4");
extern const CHBTraceInfo tracePreparePlayer __asm__("d_09d088d4");
extern const char textPreparePlayer[] __asm__("s_09719b08");
extern const CHBTraceInfo traceShowCurrentToneId __asm__("d_09d088c8");
extern const char textShowCurrentToneId[] __asm__("s_09719b50");
extern const CHBTraceInfo traceTestSaveToneId __asm__("d_09d088bc");
extern const char textTestSaveToneId[] __asm__("s_09719b9c");
extern const CHBTraceInfo traceOnDataSetGeneralToneID10Changed __asm__("d_09d088b0");
extern const char textOnDataSetGeneralToneID10Changed[] __asm__("s_09719be4");
extern const CHBTraceInfo traceProcessEmptyGeneralData __asm__("d_09d088a4");
extern const char textProcessEmptyGeneralData[] __asm__("s_09719c40");
extern const CHBTraceInfo traceProcessEmptyProfileData __asm__("d_09d08898");
extern const char textProcessEmptyProfileData[] __asm__("s_09719c90");
void handleTestPresCtrlFunctions() __asm__("FUN_089b89d0");
extern CRequestInfo infoTestPresCtrlFunctions __asm__("d_09d0887c");
extern const char traceTextProjectPresctrlWaveplayerTestCallback[] __asm__("s_09719ce0");
extern const char textTestPresCtrlFunctions[] __asm__("s_09719d0c");
void handleTestSystemtoneFunctions() __asm__("FUN_089b8a8c");
extern CRequestInfo infoTestSystemtoneFunctions __asm__("d_09d08860");
extern const char traceTextProjectPresctrlSystemtoneTestCallback[] __asm__("s_09719d24");
extern const char textTestSystemtoneFunctions[] __asm__("s_09719d50");

extern const int toneCount __asm__("d_095d0104");
extern short lastToneIndex __asm__("d_09d0885e");
extern short toneIndexCount __asm__("d_09d0885c");

void staticInitWavePlayerPresCtrl(int initialize, int priority) __asm__("FUN_089b9184");

void staticInitWavePlayerPresCtrl(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        evTimeCopy(&wavePlayerTimeout, &zeroTime);
    if (int c = g)
        traceInfoInit(&traceCtor, textCtor);
    if (int c = g)
        traceInfoInit(&traceRequestAudioTrigger, textRequestAudioTrigger);
    if (int c = g)
        traceInfoInit(&traceRequestAudioTriggerDefaultTone, textRequestAudioTriggerDefaultTone);
    if (int c = g)
        traceInfoInit(&traceSendResponse, textSendResponse);
    if (int c = g)
        traceInfoInit(&traceRequestSetPlayTone, textRequestSetPlayTone);
    if (int c = g)
        traceInfoInit(&traceProcessLogDevInfoEvent, textProcessLogDevInfoEvent);
    if (int c = g)
        traceInfoInit(&traceProcessAMEvent, textProcessAMEvent);
    if (int c = g)
        traceInfoInit(&traceProcessFunctionID, textProcessFunctionID);
    if (int c = g)
        traceInfoInit(&traceOnAMAvailable, textOnAMAvailable);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceProcessWaveSetup, textProcessWaveSetup);
    if (int c = g)
        traceInfoInit(&traceProcessWavePlay, textProcessWavePlay);
    if (int c = g)
        traceInfoInit(&traceSwitchState, textSwitchState);
    if (int c = g)
        traceInfoInit(&tracePreparePlayer, textPreparePlayer);
    if (int c = g)
        traceInfoInit(&traceShowCurrentToneId, textShowCurrentToneId);
    if (int c = g)
        traceInfoInit(&traceTestSaveToneId, textTestSaveToneId);
    if (int c = g)
        traceInfoInit(&traceOnDataSetGeneralToneID10Changed, textOnDataSetGeneralToneID10Changed);
    if (int c = g)
        traceInfoInit(&traceProcessEmptyGeneralData, textProcessEmptyGeneralData);
    if (int c = g)
        traceInfoInit(&traceProcessEmptyProfileData, textProcessEmptyProfileData);
    if (int c = g)
        requestInfoInit(&infoTestPresCtrlFunctions, handleTestPresCtrlFunctions, traceTextProjectPresctrlWaveplayerTestCallback, textTestPresCtrlFunctions);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        requestInfoInit(&infoTestSystemtoneFunctions, handleTestSystemtoneFunctions, traceTextProjectPresctrlSystemtoneTestCallback, textTestSystemtoneFunctions);
    if (int c = g)
        lastToneIndex = toneCount - 1;
    if (int c = g)
        toneIndexCount = lastToneIndex + 1;
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        requestInfoFini(&infoTestSystemtoneFunctions);
    if (int c = g)
        requestInfoFini(&infoTestPresCtrlFunctions);
    if (int c = g)
        traceInfoFini(&traceProcessEmptyProfileData);
    if (int c = g)
        traceInfoFini(&traceProcessEmptyGeneralData);
    if (int c = g)
        traceInfoFini(&traceOnDataSetGeneralToneID10Changed);
    if (int c = g)
        traceInfoFini(&traceTestSaveToneId);
    if (int c = g)
        traceInfoFini(&traceShowCurrentToneId);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&tracePreparePlayer);
    if (int c = g)
        traceInfoFini(&traceSwitchState);
    if (int c = g)
        traceInfoFini(&traceProcessWavePlay);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceProcessWaveSetup);
    if (int c = g)
        traceInfoFini(&traceOnAMAvailable);
    if (int c = g)
        traceInfoFini(&traceProcessFunctionID);
    if (int c = g)
        traceInfoFini(&traceProcessAMEvent);
    if (int c = g)
        traceInfoFini(&traceProcessLogDevInfoEvent);
    if (int c = g)
        traceInfoFini(&traceRequestSetPlayTone);
    if (int c = g)
        traceInfoFini(&traceSendResponse);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceRequestAudioTriggerDefaultTone);
    if (int c = g)
        traceInfoFini(&traceRequestAudioTrigger);
    if (int c = g)
        traceInfoFini(&traceCtor);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        evTimeFini(&wavePlayerTimeout);
}
