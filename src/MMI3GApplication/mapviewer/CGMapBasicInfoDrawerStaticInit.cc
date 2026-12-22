/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceProcessSignPost __asm__("d_09d0f2f0");
extern const char textProcessSignPost[] __asm__("s_098397a4");
extern const CHBTraceInfo traceCalculateDisplayedText __asm__("d_09d0f2e4");
extern const char textCalculateDisplayedText[] __asm__("s_098397dc");
extern const CHBTraceInfo traceReadFromSignPost __asm__("d_09d0f2d8");
extern const char textReadFromSignPost[] __asm__("s_0983981c");
extern const CHBTraceInfo traceDrawTurntoInfo __asm__("d_09d0f2cc");
extern const char textDrawTurntoInfo[] __asm__("s_09839854");
extern const CHBTraceInfo traceAddToString __asm__("d_09d0f2c0");
extern const char textAddToString[] __asm__("s_0983988c");
extern const CHBTraceInfo traceDrawLargeSign __asm__("d_09d0f2b4");
extern const char textDrawLargeSign[] __asm__("s_098398c0");
extern const CHBTraceInfo traceDrawSpeedLimit __asm__("d_09d0f2a8");
extern const char textDrawSpeedLimit[] __asm__("s_098398f4");

void staticInitGMapBasicInfoDrawer(int initialize, int priority) __asm__("FUN_08d54fe4");

void staticInitGMapBasicInfoDrawer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessSignPost, textProcessSignPost);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalculateDisplayedText, textCalculateDisplayedText);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadFromSignPost, textReadFromSignPost);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDrawTurntoInfo, textDrawTurntoInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAddToString, textAddToString);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDrawLargeSign, textDrawLargeSign);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDrawSpeedLimit, textDrawSpeedLimit);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDrawSpeedLimit);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDrawLargeSign);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAddToString);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDrawTurntoInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadFromSignPost);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalculateDisplayedText);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessSignPost);
}
