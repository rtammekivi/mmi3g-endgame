/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceRequestGDTImport __asm__("d_09a76830");
extern const char textRequestGDTImport[] __asm__("s_09413f74");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a76824");
extern const char textProcessEvent[] __asm__("s_09413fb4");
extern const CHBTraceInfo traceHandleReorderTripDefinition __asm__("d_09a76818");
extern const char textHandleReorderTripDefinition[] __asm__("s_09413ff0");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a7680c");
extern const char textReadRingSpeicher[] __asm__("s_0941403c");
extern const CHBTraceInfo traceReadRIGetRouteSections __asm__("d_09a76800");
extern const char textReadRIGetRouteSections[] __asm__("s_0941407c");
extern const CHBTraceInfo traceReadRPRouteCalculate __asm__("d_09a767f4");
extern const char textReadRPRouteCalculate[] __asm__("s_094140c4");
extern const CHBTraceInfo traceReadRPReorderTripDefinition __asm__("d_09a767e8");
extern const char textReadRPReorderTripDefinition[] __asm__("s_09414108");
extern const CHBTraceInfo traceReadGDTImport __asm__("d_09a767dc");
extern const char textReadGDTImport[] __asm__("s_09414154");

void staticInitNavRouteFromGRM(int initialize, int priority) __asm__("FUN_081ed540");

void staticInitNavRouteFromGRM(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestGDTImport, textRequestGDTImport);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceHandleReorderTripDefinition, textHandleReorderTripDefinition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRingSpeicher, textReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRIGetRouteSections, textReadRIGetRouteSections);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRPRouteCalculate, textReadRPRouteCalculate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRPReorderTripDefinition, textReadRPReorderTripDefinition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadGDTImport, textReadGDTImport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadGDTImport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRPReorderTripDefinition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRPRouteCalculate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRIGetRouteSections);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceHandleReorderTripDefinition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestGDTImport);
}
