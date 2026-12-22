/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavCoreRingSpeicher;
typedef int (*ReadRing)();

const char *implVersion() __asm__("FUN_081f76f8");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructRing(CNavCoreRingSpeicher *ring, ReadRing read, ReadRing readNext) __asm__("FUN_08e45f30");
void destroyRing(CNavCoreRingSpeicher *ring) __asm__("FUN_081b3e64");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a76c9c");
extern const CHBTraceInfo traceRequestWPTrackpointDataGet __asm__("d_09a76c90");
extern const char textRequestWPTrackpointDataGet[] __asm__("s_0941781c");
extern const CHBTraceInfo traceRequestWPWayPointCreate __asm__("d_09a76c84");
extern const char textRequestWPWayPointCreate[] __asm__("s_0941786c");
extern const CHBTraceInfo traceRequestWPTrackpointDataClean __asm__("d_09a76c78");
extern const char textRequestWPTrackpointDataClean[] __asm__("s_094178b8");
extern const CHBTraceInfo traceRequestWPTrackpointSetOperatingMode __asm__("d_09a76c6c");
extern const char textRequestWPTrackpointSetOperatingMode[] __asm__("s_09417908");
extern const CHBTraceInfo traceRequestWPWayPointCleanAttribute __asm__("d_09a76c60");
extern const char textRequestWPWayPointCleanAttribute[] __asm__("s_09417960");
extern const CHBTraceInfo traceRequestWPTrackpointMemoryUtilization __asm__("d_09a76c54");
extern const char textRequestWPTrackpointMemoryUtilization[] __asm__("s_094179b4");
extern const CHBTraceInfo traceRequestWPTrackpointNavigationDataGet __asm__("d_09a76c48");
extern const char textRequestWPTrackpointNavigationDataGet[] __asm__("s_09417a0c");
extern const CHBTraceInfo traceNYI __asm__("d_09a76c3c");
extern const char textNYI[] __asm__("s_09417a64");
extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a76c30");
extern const char textStoreDataInRingspeicher[] __asm__("s_09417a9c");
extern const CHBTraceInfo traceForwardRequest __asm__("d_09a76c24");
extern const char textForwardRequest[] __asm__("s_09417ae8");
extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76c18");
extern const char textReadRingSpeicher[] __asm__("s_09417b28");
extern const CHBTraceInfo traceReadWPTrackpointDataGet __asm__("d_09a76c0c");
extern const char textReadWPTrackpointDataGet[] __asm__("s_09417b6c");
extern const CHBTraceInfo traceReadWPTrackpointNavigationDataGet __asm__("d_09a76c00");
extern const char textReadWPTrackpointNavigationDataGet[] __asm__("s_09417bb8");
extern const CHBTraceInfo traceReadWPWayPointCreate __asm__("d_09a76bf4");
extern const char textReadWPWayPointCreate[] __asm__("s_09417c0c");
extern const CHBTraceInfo traceReadWPTrackpointDataClean __asm__("d_09a76be8");
extern const char textReadWPTrackpointDataClean[] __asm__("s_09417c54");
extern const CHBTraceInfo traceReadWPTrackpointSetOperatingMode __asm__("d_09a76bdc");
extern const char textReadWPTrackpointSetOperatingMode[] __asm__("s_09417ca0");
extern const CHBTraceInfo traceReadWPTrackpointMemoryUtilization __asm__("d_09a76bd0");
extern const char textReadWPTrackpointMemoryUtilization[] __asm__("s_09417cf4");
extern const CHBTraceInfo traceReadWPWayPointCleanAttribute __asm__("d_09a76bc4");
extern const char textReadWPWayPointCleanAttribute[] __asm__("s_09417d48");
extern const CHBTraceInfo traceReadWPTrackpointUpdate __asm__("d_09a76bb8");
extern const char textReadWPTrackpointUpdate[] __asm__("s_09417d98");
extern const CHBTraceInfo traceReadWPTrackInfo __asm__("d_09a76bac");
extern const char textReadWPTrackInfo[] __asm__("s_09417de4");
extern const CHBTraceInfo traceReadWPTrackpointLatest __asm__("d_09a76ba0");
extern const char textReadWPTrackpointLatest[] __asm__("s_09417e28");
extern const CHBTraceInfo traceReadWPTrackpointMode __asm__("d_09a76b94");
extern const char textReadWPTrackpointMode[] __asm__("s_09417e74");
extern const CHBTraceInfo traceReadWPError __asm__("d_09a76b88");
extern const char textReadWPError[] __asm__("s_09417ebc");
extern CNavCoreRingSpeicher navCoreRingSpeicher __asm__("d_09a76b78");
int readRing() __asm__("FUN_081fca5c");
int readRing2() __asm__("FUN_081fca40");

void staticInitSNCWPNavigationImpl(int initialize, int priority) __asm__("FUN_081f7284");

void staticInitSNCWPNavigationImpl(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPTrackpointDataGet, textRequestWPTrackpointDataGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPWayPointCreate, textRequestWPWayPointCreate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPTrackpointDataClean, textRequestWPTrackpointDataClean);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPTrackpointSetOperatingMode, textRequestWPTrackpointSetOperatingMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPWayPointCleanAttribute, textRequestWPWayPointCleanAttribute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPTrackpointMemoryUtilization, textRequestWPTrackpointMemoryUtilization);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestWPTrackpointNavigationDataGet, textRequestWPTrackpointNavigationDataGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceNYI, textNYI);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceStoreDataInRingspeicher, textStoreDataInRingspeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceForwardRequest, textForwardRequest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadRingSpeicher, textReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointDataGet, textReadWPTrackpointDataGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointNavigationDataGet, textReadWPTrackpointNavigationDataGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPWayPointCreate, textReadWPWayPointCreate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointDataClean, textReadWPTrackpointDataClean);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointSetOperatingMode, textReadWPTrackpointSetOperatingMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointMemoryUtilization, textReadWPTrackpointMemoryUtilization);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPWayPointCleanAttribute, textReadWPWayPointCleanAttribute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointUpdate, textReadWPTrackpointUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackInfo, textReadWPTrackInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointLatest, textReadWPTrackpointLatest);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPTrackpointMode, textReadWPTrackpointMode);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceReadWPError, textReadWPError);
    if (int now = priority == 0xffff && initialize == 1)
        constructRing(&navCoreRingSpeicher, readRing, readRing2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyRing(&navCoreRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPError);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointLatest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPWayPointCleanAttribute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointMemoryUtilization);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointSetOperatingMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointDataClean);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPWayPointCreate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointNavigationDataGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadWPTrackpointDataGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceReadRingSpeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceForwardRequest);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceStoreDataInRingspeicher);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceNYI);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPTrackpointNavigationDataGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPTrackpointMemoryUtilization);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPWayPointCleanAttribute);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPTrackpointSetOperatingMode);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPTrackpointDataClean);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPWayPointCreate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestWPTrackpointDataGet);
}
