/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef int (*ReadRing)();

const char *implVersion() __asm__("FUN_081e9204");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext) __asm__("FUN_08e45f30");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a7664c");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76640");
extern const char textReadRingSpeicher[] __asm__("s_0941264c");
extern const CHBTraceInfo traceRequestNavUpdateIdleMode __asm__("d_09a76634");
extern const char textRequestNavUpdateIdleMode[] __asm__("s_0941268c");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a76624");
int readRing() __asm__("FUN_081fcb58");
int readRing2() __asm__("FUN_081fcb3c");

void staticInitSNCPowerOnOffImpl(int initialize, int priority) __asm__("FUN_081e90f8");

void staticInitSNCPowerOnOffImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRingSpeicher, textReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestNavUpdateIdleMode, textRequestNavUpdateIdleMode);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher, readRing, readRing2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestNavUpdateIdleMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRingSpeicher);
}
