/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CRequestInfo;
class CResultInfo;
typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceExecute __asm__("d_09d8a958");
extern const char textExecute[] __asm__("s_09a10a74");
extern const CHBTraceInfo traceCheckTilesReadyToRender __asm__("d_09d8a94c");
extern const char textCheckTilesReadyToRender[] __asm__("s_09a10aa4");
extern const CHBTraceInfo traceCollectDrawTiles __asm__("d_09d8a940");
extern const char textCollectDrawTiles[] __asm__("s_09a10ae4");
extern const CHBTraceInfo traceGenerateRouteTile __asm__("d_09d8a934");
extern const char textGenerateRouteTile[] __asm__("s_09a10b1c");
extern const CHBTraceInfo traceCollectRouteFragments __asm__("d_09d8a928");
extern const char textCollectRouteFragments[] __asm__("s_09a10b54");
extern const CHBTraceInfo traceCalcBaseShift __asm__("d_09d8a91c");
extern const char textCalcBaseShift[] __asm__("s_09a10b90");
extern const CHBTraceInfo traceSetCarPos __asm__("d_09d8a910");
extern const char textSetCarPos[] __asm__("s_09a10bc4");
extern const CHBTraceInfo traceCalcRouteRangeToUpdate __asm__("d_09d8a904");
extern const char textCalcRouteRangeToUpdate[] __asm__("s_09a10bf4");
extern const CHBTraceInfo traceFindCarPoint __asm__("d_09d8a8f8");
extern const char textFindCarPoint[] __asm__("s_09a10c30");
extern const CHBTraceInfo traceGenerateTempTile __asm__("d_09d8a8ec");
extern const char textGenerateTempTile[] __asm__("s_09a10c64");
extern const CHBTraceInfo traceGetRouteStyle __asm__("d_09d8a8e0");
extern const char textGetRouteStyle[] __asm__("s_09a10c9c");
extern const CHBTraceInfo traceUpdateTileList __asm__("d_09d8a8d4");
extern const char textUpdateTileList[] __asm__("s_09a10cd0");
extern const CHBTraceInfo traceGenerateDrawTile __asm__("d_09d8a8c8");
extern const char textGenerateDrawTile[] __asm__("s_09a10d04");
extern const CHBTraceInfo traceGenerateManeuverTile __asm__("d_09d8a8bc");
extern const char textGenerateManeuverTile[] __asm__("s_09a10d3c");
extern const CHBTraceInfo traceFindTileIndex __asm__("d_09d8a8b0");
extern const char textFindTileIndex[] __asm__("s_09a10d78");
extern const CHBTraceInfo traceValidateTileIndex __asm__("d_09d8a8a4");
extern const char textValidateTileIndex[] __asm__("s_09a10dac");
extern const CHBTraceInfo traceDoProcessTileInfo __asm__("d_09d8a898");
extern const char textDoProcessTileInfo[] __asm__("s_09a10de4");
extern const CHBTraceInfo traceCalcRotationSquare __asm__("d_09d8a88c");
extern const char textCalcRotationSquare[] __asm__("s_09a10e1c");
extern const CHBTraceInfo traceDetermineCarPos __asm__("d_09d8a880");
extern const char textDetermineCarPos[] __asm__("s_09a10e54");
extern const CHBTraceInfo traceFindSplitPoint __asm__("d_09d8a874");
extern const char textFindSplitPoint[] __asm__("s_09a10e8c");
extern CRequestInfo requestInfoMapViewerDrawBorders __asm__("d_09d8a858");
void handleMapViewerDrawBorders() __asm__("FUN_09338990");
extern const char nameMapViewerDrawBorders[] __asm__("s_09a10ec0");
extern const char helpMapViewerDrawBorders[] __asm__("s_09a10ed8");
extern CResultInfo resultInfoMapViewerDrawBordersResult __asm__("d_09d8a850");
extern const char textResult[] __asm__("s_09a10ef8");

void staticInitGDrawJob(int initialize, int priority) __asm__("FUN_0933ddc0");

void staticInitGDrawJob(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceExecute, textExecute);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCheckTilesReadyToRender, textCheckTilesReadyToRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCollectDrawTiles, textCollectDrawTiles);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGenerateRouteTile, textGenerateRouteTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCollectRouteFragments, textCollectRouteFragments);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalcBaseShift, textCalcBaseShift);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCarPos, textSetCarPos);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalcRouteRangeToUpdate, textCalcRouteRangeToUpdate);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindCarPoint, textFindCarPoint);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGenerateTempTile, textGenerateTempTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetRouteStyle, textGetRouteStyle);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateTileList, textUpdateTileList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGenerateDrawTile, textGenerateDrawTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGenerateManeuverTile, textGenerateManeuverTile);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindTileIndex, textFindTileIndex);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceValidateTileIndex, textValidateTileIndex);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoProcessTileInfo, textDoProcessTileInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalcRotationSquare, textCalcRotationSquare);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDetermineCarPos, textDetermineCarPos);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindSplitPoint, textFindSplitPoint);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerDrawBorders, handleMapViewerDrawBorders, nameMapViewerDrawBorders, helpMapViewerDrawBorders);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerDrawBordersResult, &requestInfoMapViewerDrawBorders, textResult, 2);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerDrawBordersResult);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerDrawBorders);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindSplitPoint);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDetermineCarPos);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalcRotationSquare);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoProcessTileInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceValidateTileIndex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindTileIndex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGenerateManeuverTile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGenerateDrawTile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateTileList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetRouteStyle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGenerateTempTile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindCarPoint);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalcRouteRangeToUpdate);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCarPos);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalcBaseShift);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCollectRouteFragments);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGenerateRouteTile);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCollectDrawTiles);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCheckTilesReadyToRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceExecute);
}
