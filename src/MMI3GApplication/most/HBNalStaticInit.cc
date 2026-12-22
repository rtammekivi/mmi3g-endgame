/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBMutex;
class CNalClientList;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void constructClientList(CNalClientList *list) __asm__("FUN_0806244c");
void destroyClientList(CNalClientList *list) __asm__("FUN_080624a4");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceInit __asm__("d_09d8c574");
extern const char textInit[] __asm__("s_09a19284");
extern const CHBTraceInfo traceEnterNetwork __asm__("d_09d8c568");
extern const char textEnterNetwork[] __asm__("s_09a192ac");
extern const CHBTraceInfo traceService __asm__("d_09d8c55c");
extern const char textService[] __asm__("s_09a192dc");
extern const CHBTraceInfo traceSendMessage __asm__("d_09d8c550");
extern const char textSendMessage[] __asm__("s_09a19308");
extern const CHBTraceInfo traceSendFBlockList __asm__("d_09d8c544");
extern const char textSendFBlockList[] __asm__("s_09a19338");
extern const CHBTraceInfo traceStartTimer __asm__("d_09d8c538");
extern const char textStartTimer[] __asm__("s_09a19368");
extern const CHBTraceInfo traceStartMhpTxDelayTimer __asm__("d_09d8c52c");
extern const char textStartMhpTxDelayTimer[] __asm__("s_09a19394");
extern const CHBTraceInfo traceServiceNeeded __asm__("d_09d8c520");
extern const char textServiceNeeded[] __asm__("s_09a193cc");
extern const CHBTraceInfo traceMlbCtrlServiceNeeded __asm__("d_09d8c514");
extern const char textMlbCtrlServiceNeeded[] __asm__("s_09a193fc");
extern const CHBTraceInfo traceMlbDataServiceNeeded __asm__("d_09d8c508");
extern const char textMlbDataServiceNeeded[] __asm__("s_09a19434");
extern const CHBTraceInfo traceI2cServiceNeeded __asm__("d_09d8c4fc");
extern const char textI2cServiceNeeded[] __asm__("s_09a1946c");
extern const CHBTraceInfo traceSetTxGain __asm__("d_09d8c4f0");
extern const char textSetTxGain[] __asm__("s_09a194a0");
extern const CHBTraceInfo traceSetBoundary __asm__("d_09d8c4e4");
extern const char textSetBoundary[] __asm__("s_09a194cc");
extern const CHBTraceInfo tracePacketizerConnect __asm__("d_09d8c4d8");
extern const char textPacketizerConnect[] __asm__("s_09a194fc");
extern const CHBTraceInfo tracePacketizerClose __asm__("d_09d8c4cc");
extern const char textPacketizerClose[] __asm__("s_09a19530");
extern const CHBTraceInfo traceConfigStatus __asm__("d_09d8c4c0");
extern const char textConfigStatus[] __asm__("s_09a19564");
extern const CHBTraceInfo traceSetExclusiveTransmissionMode __asm__("d_09d8c4b4");
extern const char textSetExclusiveTransmissionMode[] __asm__("s_09a19594");
extern const CHBTraceInfo traceBusStatus __asm__("d_09d8c4a8");
extern const char textBusStatus[] __asm__("s_09a195d4");
extern CHBMutex mutex __asm__("d_09d8c490");
extern CHBMutex mutex2 __asm__("d_09d8c488");
extern CNalClientList nalClientList __asm__("d_09d8c478");

void staticInitHBNal(int initialize, int priority) __asm__("FUN_09371c14");

void staticInitHBNal(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInit, textInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceEnterNetwork, textEnterNetwork);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceService, textService);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendMessage, textSendMessage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendFBlockList, textSendFBlockList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartTimer, textStartTimer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStartMhpTxDelayTimer, textStartMhpTxDelayTimer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceServiceNeeded, textServiceNeeded);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMlbCtrlServiceNeeded, textMlbCtrlServiceNeeded);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMlbDataServiceNeeded, textMlbDataServiceNeeded);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceI2cServiceNeeded, textI2cServiceNeeded);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetTxGain, textSetTxGain);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetBoundary, textSetBoundary);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&tracePacketizerConnect, textPacketizerConnect);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&tracePacketizerClose, textPacketizerClose);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceConfigStatus, textConfigStatus);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetExclusiveTransmissionMode, textSetExclusiveTransmissionMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceBusStatus, textBusStatus);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex2, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructClientList(&nalClientList);
    if (int now = priority == 0xffff && initialize == 0)
        destroyClientList(&nalClientList);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceBusStatus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetExclusiveTransmissionMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceConfigStatus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&tracePacketizerClose);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&tracePacketizerConnect);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetBoundary);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetTxGain);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceI2cServiceNeeded);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMlbDataServiceNeeded);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMlbCtrlServiceNeeded);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceServiceNeeded);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartMhpTxDelayTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStartTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendFBlockList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendMessage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceService);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceEnterNetwork);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInit);
}
