/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBIntList;
class CHBMutex;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void constructIntList(CHBIntList *list) __asm__("FUN_08073e7c");
void destroyIntList(CHBIntList *list) __asm__("FUN_0804d504");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCreateColorStream __asm__("d_09d8370c");
extern const char textCreateColorStream[] __asm__("s_099f0320");
extern const CHBTraceInfo traceCreateAlphaStream __asm__("d_09d83700");
extern const char textCreateAlphaStream[] __asm__("s_099f0374");
extern const CHBTraceInfo traceCreateMaskStream __asm__("d_09d836f4");
extern const char textCreateMaskStream[] __asm__("s_099f03c8");
extern const CHBTraceInfo traceScanAdditionalData __asm__("d_09d836e8");
extern const char textScanAdditionalData[] __asm__("s_099f041c");
extern CHBMutex mutex __asm__("d_09d836e0");
extern CHBIntList intList __asm__("d_09d836d0");
extern CHBIntList intList2 __asm__("d_09d836c0");
extern CHBIntList intList3 __asm__("d_09d836b0");

void staticInitHBXimBitmapImplementation(int initialize, int priority) __asm__("FUN_092436ac");

void staticInitHBXimBitmapImplementation(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCreateColorStream, textCreateColorStream);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCreateAlphaStream, textCreateAlphaStream);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCreateMaskStream, textCreateMaskStream);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceScanAdditionalData, textScanAdditionalData);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructIntList(&intList);
    if (int now = priority == 0xffff && initialize == 1)
        constructIntList(&intList2);
    if (int now = priority == 0xffff && initialize == 1)
        constructIntList(&intList3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyIntList(&intList3);
    if (int now = priority == 0xffff && initialize == 0)
        destroyIntList(&intList2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyIntList(&intList);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceScanAdditionalData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCreateMaskStream);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCreateAlphaStream);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCreateColorStream);
}
