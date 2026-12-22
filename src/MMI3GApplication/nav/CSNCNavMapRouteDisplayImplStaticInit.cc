/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef int (*ReadRing)();

const char *implVersion() __asm__("FUN_081e6b74");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext) __asm__("FUN_08e45f30");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a76558");
extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a7654c");
extern const char textStoreDataInRingspeicher[] __asm__("s_09411724");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09a76540");
extern const char textProcessEvent[] __asm__("s_09411774");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76534");
extern const char textReadRingSpeicher[] __asm__("s_094117b8");
extern const CHBTraceInfo traceReadMRDGetSegments __asm__("d_09a76528");
extern const char textReadMRDGetSegments[] __asm__("s_09411800");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a76518");
int readRing() __asm__("FUN_081fca08");
int readRing2() __asm__("FUN_081fc9ec");

void staticInitSNCNavMapRouteDisplayImpl(int initialize, int priority) __asm__("FUN_081e683c");

void staticInitSNCNavMapRouteDisplayImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStoreDataInRingspeicher, textStoreDataInRingspeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRingSpeicher, textReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadMRDGetSegments, textReadMRDGetSegments);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher, readRing, readRing2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadMRDGetSegments);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStoreDataInRingspeicher);
}
