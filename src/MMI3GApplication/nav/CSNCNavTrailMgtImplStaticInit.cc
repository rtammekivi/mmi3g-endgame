/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef int (*ReadRing)();

const char *implVersion() __asm__("FUN_081f5080");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext) __asm__("FUN_08e45f30");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a76af8");
extern const CHBTraceInfo traceRequestWPRecording __asm__("d_09a76aec");
extern const char textRequestWPRecording[] __asm__("s_09416a20");
extern const CHBTraceInfo traceRequestWPTrailStore __asm__("d_09a76ae0");
extern const char textRequestWPTrailStore[] __asm__("s_09416a64");
extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a76ad4");
extern const char textStoreDataInRingspeicher[] __asm__("s_09416aac");
extern const CHBTraceInfo traceForwardRequest __asm__("d_09a76ac8");
extern const char textForwardRequest[] __asm__("s_09416af4");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76abc");
extern const char textReadRingSpeicher[] __asm__("s_09416b34");
extern const CHBTraceInfo traceReadWPRecording __asm__("d_09a76ab0");
extern const char textReadWPRecording[] __asm__("s_09416b78");
extern const CHBTraceInfo traceReadWPTrailStore __asm__("d_09a76aa4");
extern const char textReadWPTrailStore[] __asm__("s_09416bbc");
extern const CHBTraceInfo traceReadWPError __asm__("d_09a76a98");
extern const char textReadWPError[] __asm__("s_09416c00");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a76a88");
int readRing() __asm__("FUN_081fca5c");
int readRing2() __asm__("FUN_081fca40");

void staticInitSNCNavTrailMgtImpl(int initialize, int priority) __asm__("FUN_081f4e90");

void staticInitSNCNavTrailMgtImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPRecording, textRequestWPRecording);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPTrailStore, textRequestWPTrailStore);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStoreDataInRingspeicher, textStoreDataInRingspeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceForwardRequest, textForwardRequest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRingSpeicher, textReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPRecording, textReadWPRecording);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrailStore, textReadWPTrailStore);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPError, textReadWPError);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher, readRing, readRing2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrailStore);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPRecording);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceForwardRequest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStoreDataInRingspeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPTrailStore);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPRecording);
}
