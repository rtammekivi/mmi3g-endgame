/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_08e300b4");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09d10e30");
extern const CHBTraceInfo traceSetPosPosition __asm__("d_09d10e24");
extern const char textSetPosPosition[] __asm__("s_09867978");
extern const CHBTraceInfo traceResponseGPSRawData __asm__("d_09d10e18");
extern const char textResponseGPSRawData[] __asm__("s_098679b8");
extern const CHBTraceInfo traceResponsePosPosition __asm__("d_09d10e0c");
extern const char textResponsePosPosition[] __asm__("s_098679fc");
extern const CHBTraceInfo traceResponsePosPositionDescription __asm__("d_09d10e00");
extern const char textResponsePosPositionDescription[] __asm__("s_09867a44");
extern const CHBTraceInfo traceResponsePosVicinityDescription __asm__("d_09d10df4");
extern const char textResponsePosVicinityDescription[] __asm__("s_09867a94");

void staticInitNavExLogdevPositioning(int initialize, int priority) __asm__("FUN_08e2d9a4");

void staticInitNavExLogdevPositioning(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetPosPosition, textSetPosPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseGPSRawData, textResponseGPSRawData);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponsePosPosition, textResponsePosPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponsePosPositionDescription, textResponsePosPositionDescription);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponsePosVicinityDescription, textResponsePosVicinityDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponsePosVicinityDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponsePosPositionDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponsePosPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseGPSRawData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetPosPosition);
}
