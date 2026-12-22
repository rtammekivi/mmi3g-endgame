/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef int (*ReadRing)();

const char *implVersion() __asm__("FUN_081e5d04");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext) __asm__("FUN_08e45f30");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a7650c");
extern const CHBTraceInfo traceRequestIZDistanceToManeuverId __asm__("d_09a76500");
extern const char textRequestIZDistanceToManeuverId[] __asm__("s_09411278");
extern const CHBTraceInfo traceRequestIntersectionDescription __asm__("d_09a764f4");
extern const char textRequestIntersectionDescription[] __asm__("s_094112c4");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a764e8");
extern const char textReadRingSpeicher[] __asm__("s_09411310");
extern const CHBTraceInfo traceReadIntersectionZoomDescription __asm__("d_09a764dc");
extern const char textReadIntersectionZoomDescription[] __asm__("s_0941134c");
extern const CHBTraceInfo traceSendIsMapCallBackFunctions __asm__("d_09a764d0");
extern const char textSendIsMapCallBackFunctions[] __asm__("s_09411398");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a764c0");
int readRing() __asm__("FUN_081fcae8");
int readRing2() __asm__("FUN_081fcacc");

void staticInitSNCNavMapImpl(int initialize, int priority) __asm__("FUN_081e5840");

void staticInitSNCNavMapImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestIZDistanceToManeuverId, textRequestIZDistanceToManeuverId);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestIntersectionDescription, textRequestIntersectionDescription);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRingSpeicher, textReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadIntersectionZoomDescription, textReadIntersectionZoomDescription);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSendIsMapCallBackFunctions, textSendIsMapCallBackFunctions);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher, readRing, readRing2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSendIsMapCallBackFunctions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadIntersectionZoomDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestIntersectionDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestIZDistanceToManeuverId);
}
