/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CHBPointerList;
class CNavCoreAdapterThread;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructAdapterThread(CNavCoreAdapterThread *thread) __asm__("FUN_08e88730");
void constructMessageList(CHBPointerList *list) __asm__("FUN_08e88804");
int currentMilliseconds() __asm__("FUN_08e883a4");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void destroyList(CHBPointerList *list) __asm__("FUN_0805f374");
void destroyAdapterThread(CNavCoreAdapterThread *thread) __asm__("FUN_08e88bfc");

extern const CHBTraceInfo traceNCMoCCAv2AdpaterMain __asm__("d_09d131ec");
extern const char textNCMoCCAv2AdpaterMain[] __asm__("s_09875ff0");
extern CNavCoreAdapterThread navCoreAdapterThread __asm__("d_09d131dc");
extern CHBPointerList pointerList __asm__("d_09d131cc");
extern const CHBTraceInfo traceCNavCoreWorkerThreadMain __asm__("d_09d131c0");
extern const char textCNavCoreWorkerThreadMain[] __asm__("s_09876020");
extern const CHBTraceInfo traceCNavCoreMoCCAv2WrapperThreadMain __asm__("d_09d131b4");
extern const char textCNavCoreMoCCAv2WrapperThreadMain[] __asm__("s_09876054");
extern int startMilliseconds __asm__("d_09d131b0");

void staticInitNCMoCCAv2Adpater(int initialize, int priority) __asm__("FUN_08e88c1c");

void staticInitNCMoCCAv2Adpater(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceNCMoCCAv2AdpaterMain, textNCMoCCAv2AdpaterMain);
    if (int now = priority == 0xffff && initialize == 1)
        constructAdapterThread(&navCoreAdapterThread);
    if (int now = priority == 0xffff && initialize == 1)
        constructMessageList(&pointerList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCNavCoreWorkerThreadMain, textCNavCoreWorkerThreadMain);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCNavCoreMoCCAv2WrapperThreadMain, textCNavCoreMoCCAv2WrapperThreadMain);
    if (int now = priority == 0xffff && initialize == 1)
        startMilliseconds = currentMilliseconds();
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCNavCoreMoCCAv2WrapperThreadMain);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCNavCoreWorkerThreadMain);
    if (int now = priority == 0xffff && initialize == 0)
        destroyList(&pointerList);
    if (int now = priority == 0xffff && initialize == 0)
        destroyAdapterThread(&navCoreAdapterThread);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceNCMoCCAv2AdpaterMain);
}

void constructNCMoCCAv2Adpater() __asm__("FUN_08e88d7c");

void constructNCMoCCAv2Adpater()
{
    staticInitNCMoCCAv2Adpater(1, 0xffff);
}
