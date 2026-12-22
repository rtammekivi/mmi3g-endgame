/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CGMutex;
class CGNalHeap;
class CGNalList;
class CHBCondition;

void constructMutex(CGMutex *mutex, int count, int flags) __asm__("FUN_080847d8");
void destroyMutex(CGMutex *mutex) __asm__("FUN_080847ec");
void constructCondition(CHBCondition *condition) __asm__("FUN_0807ff34");
void destroyCondition(CHBCondition *condition) __asm__("FUN_0807ff4c");
void constructHeap(CGNalHeap *heap) __asm__("FUN_093c7804");
void destroyHeap(CGNalHeap *heap) __asm__("FUN_093c7884");
void constructList(CGNalList *list, int capacity) __asm__("FUN_08de13ac");
void destroyList(CGNalList *list) __asm__("FUN_0805f374");

struct CGNalMutex {
    int m_data[2];
};

extern CGNalMutex nalMutexes[26] __asm__("d_09d8d7f8");
extern CHBCondition nalCondition __asm__("d_09d8d7ec");
extern CGNalHeap nalHeap __asm__("d_09d8c664");
extern CGMutex nalMutex __asm__("d_09d8d7e4");
extern CGNalList nalList __asm__("d_09d8d7d4");
extern const CHBTraceInfo traceHBNalSysInit __asm__("d_09d8d940");
extern const char textHBNalSysInit[] __asm__("s_09a19c94");
extern const CHBTraceInfo traceHBNalSysDeinit __asm__("d_09d8d934");
extern const char textHBNalSysDeinit[] __asm__("s_09a19cc0");
extern const CHBTraceInfo traceHBNalSysOnInitialized __asm__("d_09d8d928");
extern const char textHBNalSysOnInitialized[] __asm__("s_09a19cec");
extern const CHBTraceInfo traceHBNalSysLldStart __asm__("d_09d8d91c");
extern const char textHBNalSysLldStart[] __asm__("s_09a19d20");
extern const CHBTraceInfo traceHBNalSysLldReset __asm__("d_09d8d910");
extern const char textHBNalSysLldReset[] __asm__("s_09a19d50");
extern const CHBTraceInfo traceHBNalSysLldHandleRxMessage __asm__("d_09d8d904");
extern const char textHBNalSysLldHandleRxMessage[] __asm__("s_09a19d80");
extern const CHBTraceInfo traceHBNalSysLldSendMlbMessage __asm__("d_09d8d8f8");
extern const char textHBNalSysLldSendMlbMessage[] __asm__("s_09a19db8");
extern const CHBTraceInfo traceHBNalSysNalSysLldTransmitI2C __asm__("d_09d8d8ec");
extern const char textHBNalSysNalSysLldTransmitI2C[] __asm__("s_09a19df0");
extern const CHBTraceInfo traceHBNalSysNalSysAttachI2cInterrupt __asm__("d_09d8d8e0");
extern const char textHBNalSysNalSysAttachI2cInterrupt[] __asm__("s_09a19e2c");
extern const CHBTraceInfo traceHBNalSysNalSysLldI2cReceived __asm__("d_09d8d8d4");
extern const char textHBNalSysNalSysLldI2cReceived[] __asm__("s_09a19e6c");
extern const CHBTraceInfo traceHBNalSysNalSysLldBufferFreed __asm__("d_09d8d8c8");
extern const char textHBNalSysNalSysLldBufferFreed[] __asm__("s_09a19ea8");

void staticInitHBNalSys(int initialize, int priority) __asm__("FUN_09372f44");

void staticInitHBNalSys(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysInit, textHBNalSysInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysDeinit, textHBNalSysDeinit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysOnInitialized, textHBNalSysOnInitialized);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysLldStart, textHBNalSysLldStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysLldReset, textHBNalSysLldReset);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysLldHandleRxMessage, textHBNalSysLldHandleRxMessage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysLldSendMlbMessage, textHBNalSysLldSendMlbMessage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysNalSysLldTransmitI2C, textHBNalSysNalSysLldTransmitI2C);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysNalSysAttachI2cInterrupt, textHBNalSysNalSysAttachI2cInterrupt);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysNalSysLldI2cReceived, textHBNalSysNalSysLldI2cReceived);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHBNalSysNalSysLldBufferFreed, textHBNalSysNalSysLldBufferFreed);
    if (int now = priority == 0xffff && initialize == 1) {
        CGNalMutex *mutex = nalMutexes;
        for (int i = 25;; --i) {
            if (i == -1)
                break;
            constructMutex((CGMutex *)mutex, 1, 0);
            ++mutex;
        }
    }
    if (int now = priority == 0xffff && initialize == 1)
        constructCondition(&nalCondition);
    if (int now = priority == 0xffff && initialize == 1)
        constructHeap(&nalHeap);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&nalMutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructList(&nalList, 10);
    if (int now = priority == 0xffff && initialize == 0)
        destroyList(&nalList);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&nalMutex);
    if (int now = priority == 0xffff && initialize == 0)
        destroyHeap(&nalHeap);
    if (int now = priority == 0xffff && initialize == 0)
        destroyCondition(&nalCondition);
    if (int now = priority == 0xffff && initialize == 0) {
        CGNalMutex *mutex = nalMutexes + 26;
        for (;;) {
            if (mutex == nalMutexes)
                break;
            --mutex;
            destroyMutex((CGMutex *)mutex);
        }
    }
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysNalSysLldBufferFreed);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysNalSysLldI2cReceived);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysNalSysAttachI2cInterrupt);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysNalSysLldTransmitI2C);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysLldSendMlbMessage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysLldHandleRxMessage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysLldReset);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysLldStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysOnInitialized);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysDeinit);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHBNalSysInit);
}
