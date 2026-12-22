/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCarUpdateInit __asm__("d_09d0ce54");
extern const char textCarUpdateInit[] __asm__("s_09832614");
extern const CHBTraceInfo traceCarUpdateInLastSecond __asm__("d_09d0ce48");
extern const char textCarUpdateInLastSecond[] __asm__("s_09832650");
extern const CHBTraceInfo traceProcessHydraEvent __asm__("d_09d0ce3c");
extern const char textProcessHydraEvent[] __asm__("s_09832694");
extern const CHBTraceInfo traceChangeUpdateInterval __asm__("d_09d0ce30");
extern const char textChangeUpdateInterval[] __asm__("s_098326d4");

void staticInitGCarPositionData(int initialize, int priority) __asm__("FUN_08d20a0c");

void staticInitGCarPositionData(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCarUpdateInit, textCarUpdateInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCarUpdateInLastSecond, textCarUpdateInLastSecond);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessHydraEvent, textProcessHydraEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceChangeUpdateInterval, textChangeUpdateInterval);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceChangeUpdateInterval);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessHydraEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCarUpdateInLastSecond);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCarUpdateInit);
}
