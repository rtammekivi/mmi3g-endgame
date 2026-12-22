/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef void *(*RingAddress)();

const char *implVersion() __asm__("FUN_081b6724");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructAddressRing(CNavCoreRingSpeicher *ring, RingAddress address, RingAddress nextAddress) __asm__("FUN_08e45f64");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a75e34");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a75e28");
extern const char textProcessEvent[] __asm__("s_09409fec");
extern const CHBTraceInfo traceWriteRingSpeicher __asm__("d_09a75e1c");
extern const char textWriteRingSpeicher[] __asm__("s_0940a038");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a75e0c");
void *ringAddress() __asm__("FUN_081fc134");
void *ringAddress2() __asm__("FUN_081fc148");

void staticInitSNCSDTP(int initialize, int priority) __asm__("FUN_081b6550");

void staticInitSNCSDTP(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceWriteRingSpeicher, textWriteRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        constructAddressRing(&navCoreRingSpeicher, ringAddress, ringAddress2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceWriteRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
}
