/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef int (*ReadRing)();

const char *implVersion() __asm__("FUN_081b526c");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext) __asm__("FUN_08e45f30");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a75e04");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a75df8");
extern const char textProcessEvent[] __asm__("s_09409b40");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a75de8");
int readRing() __asm__("FUN_081fc9d0");
int readRing2() __asm__("FUN_081fc9b4");

void staticInitSNCTMCTuner(int initialize, int priority) __asm__("FUN_081b50bc");

void staticInitSNCTMCTuner(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher, readRing, readRing2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
}
