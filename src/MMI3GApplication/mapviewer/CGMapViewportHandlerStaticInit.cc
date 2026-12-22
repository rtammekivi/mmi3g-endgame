/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceUpdate __asm__("d_09d8bd50");
extern const char textUpdate[] __asm__("s_09a167d0");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d8bd44");
extern const char textProcessEvent[] __asm__("s_09a16804");
extern const CHBTraceInfo traceNotifyMapSizeInfoData __asm__("d_09d8bd38");
extern const char textNotifyMapSizeInfoData[] __asm__("s_09a1683c");
extern const CHBTraceInfo traceSetViewport __asm__("d_09d8bd2c");
extern const char textSetViewport[] __asm__("s_09a16880");

void staticInitGMapViewportHandler(int initialize, int priority) __asm__("FUN_0935d084");

void staticInitGMapViewportHandler(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdate, textUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceNotifyMapSizeInfoData, textNotifyMapSizeInfoData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetViewport, textSetViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceNotifyMapSizeInfoData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdate);
}
