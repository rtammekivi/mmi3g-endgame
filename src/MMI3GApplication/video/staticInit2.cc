/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

extern const CHBTraceInfo traceVideoManagementDevCtrlTable0 __asm__("d_09cdbf14");
extern const char nameVideoManagementDevCtrlTable0[] __asm__("s_095137f8");
extern const CHBTraceInfo traceVideoManagementDevCtrlEvent0 __asm__("d_09cdbf68");
extern const char nameVideoManagementDevCtrlEvent0[] __asm__("s_09514124");
extern const CHBTraceInfo traceVideoWorker0 __asm__("d_09cdbf84");
extern const char nameVideoWorker0[] __asm__("s_0951444c");
extern const CHBTraceInfo traceVideoWorker1 __asm__("d_09cdbf78");
extern const char nameVideoWorker1[] __asm__("s_0951449c");
extern const CHBTraceInfo traceVideoWorker2 __asm__("d_09cdbf6c");
extern const char nameVideoWorker2[] __asm__("s_095144e8");
extern const CHBTraceInfo traceVideoChannel0 __asm__("d_09cdbfb4");
extern const char nameVideoChannel0[] __asm__("s_09517c68");
extern const CHBTraceInfo traceVideoChannel1 __asm__("d_09cdbfa8");
extern const char nameVideoChannel1[] __asm__("s_09517ca0");
extern const CHBTraceInfo traceVideoManager0 __asm__("d_09cdbefc");
extern const char nameVideoManager0[] __asm__("s_0951298c");
extern const CHBTraceInfo traceVideoManager1 __asm__("d_09cdbef0");
extern const char nameVideoManager1[] __asm__("s_095129c8");
extern const CHBTraceInfo traceVideoManager2 __asm__("d_09cdbee4");
extern const char nameVideoManager2[] __asm__("s_09512a00");
extern const CHBTraceInfo traceVideoManager3 __asm__("d_09cdbed8");
extern const char nameVideoManager3[] __asm__("s_09512a38");
extern const CHBTraceInfo traceVideoManager4 __asm__("d_09cdbecc");
extern const char nameVideoManager4[] __asm__("s_09512a74");

void staticInitVideoManagementDevCtrlTable(int initialize, int priority) __asm__("FUN_0842f014");

void staticInitVideoManagementDevCtrlTable(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoManagementDevCtrlTable0, nameVideoManagementDevCtrlTable0);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoManagementDevCtrlTable0);
}

void staticInitVideoManagementDevCtrlEvent(int initialize, int priority) __asm__("FUN_0843058c");

void staticInitVideoManagementDevCtrlEvent(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceVideoManagementDevCtrlEvent0, nameVideoManagementDevCtrlEvent0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&traceVideoManagementDevCtrlEvent0);
}

void staticInitVideoWorker(int initialize, int priority) __asm__("FUN_08430a4c");

void staticInitVideoWorker(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoWorker0, nameVideoWorker0);
    if (int c = g)
        traceInfoInit(&traceVideoWorker1, nameVideoWorker1);
    if (int c = g)
        traceInfoInit(&traceVideoWorker2, nameVideoWorker2);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoWorker2);
    if (int c = g)
        traceInfoFini(&traceVideoWorker1);
    if (int c = g)
        traceInfoFini(&traceVideoWorker0);
}

void staticInitVideoChannel(int initialize, int priority) __asm__("FUN_08436cbc");

void staticInitVideoChannel(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoChannel0, nameVideoChannel0);
    if (int c = g)
        traceInfoInit(&traceVideoChannel1, nameVideoChannel1);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoChannel1);
    if (int c = g)
        traceInfoFini(&traceVideoChannel0);
}

void staticInitVideoManager(int initialize, int priority) __asm__("FUN_0842c610");

void staticInitVideoManager(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceVideoManager0, nameVideoManager0);
    if (int c = g)
        traceInfoInit(&traceVideoManager1, nameVideoManager1);
    if (int c = g)
        traceInfoInit(&traceVideoManager2, nameVideoManager2);
    if (int c = g)
        traceInfoInit(&traceVideoManager3, nameVideoManager3);
    if (int c = g)
        traceInfoInit(&traceVideoManager4, nameVideoManager4);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceVideoManager4);
    if (int c = g)
        traceInfoFini(&traceVideoManager3);
    if (int c = g)
        traceInfoFini(&traceVideoManager2);
    if (int c = g)
        traceInfoFini(&traceVideoManager1);
    if (int c = g)
        traceInfoFini(&traceVideoManager0);
}
