/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CParameterInfo;
class CRequestInfo;
class CResultInfo;
typedef void (*RequestHandler)();

void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructNullRect(CGNullRect *rect) __asm__("FUN_080bbd60");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");

extern CRequestInfo requestInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNames __asm__("d_09d85b80");
void handleMapViewerCommonNamingCGMapNameManagerPrintPlacedNames() __asm__("FUN_092867fc");
extern const char nameMapViewerCommonNamingCGMapNameManagerPrintPlacedNames[] __asm__("s_099ff6c8");
extern const char helpMapViewerCommonNamingCGMapNameManagerPrintPlacedNames[] __asm__("s_099ff704");
extern CParameterInfo parameterInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNamesMask __asm__("d_09d85b70");
extern const char textMask[] __asm__("s_099ff720");
extern CResultInfo resultInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNamesResult __asm__("d_09d85b68");
extern const char textResult[] __asm__("s_099ff728");
extern const CHBTraceInfo traceFindPOIPositions __asm__("d_09d85b5c");
extern const char textFindPOIPositions[] __asm__("s_099ff730");
extern const CHBTraceInfo traceTryReposition __asm__("d_09d85b50");
extern const char textTryReposition[] __asm__("s_099ff76c");
extern const CHBTraceInfo traceFindPositions __asm__("d_09d85b44");
extern const char textFindPositions[] __asm__("s_099ff7a4");
extern const CHBTraceInfo traceFindPositionsIntern __asm__("d_09d85b38");
extern const char textFindPositionsIntern[] __asm__("s_099ff7dc");
extern const CHBTraceInfo traceBeginFindPositions __asm__("d_09d85b2c");
extern const char textBeginFindPositions[] __asm__("s_099ff81c");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d85b20");
extern const char textProcessEvent[] __asm__("s_099ff858");
extern const CHBTraceInfo traceRequestPOIStringForInfo __asm__("d_09d85b14");
extern const char textRequestPOIStringForInfo[] __asm__("s_099ff890");
extern const CHBTraceInfo traceRequestPOIStringForInfoStep __asm__("d_09d85b08");
extern const char textRequestPOIStringForInfoStep[] __asm__("s_099ff8d4");
extern const CHBTraceInfo traceFindPresortedNamePosition __asm__("d_09d85afc");
extern const char textFindPresortedNamePosition[] __asm__("s_099ff91c");
extern const CHBTraceInfo traceFindPresortedStreetSigns __asm__("d_09d85af0");
extern const char textFindPresortedStreetSigns[] __asm__("s_099ff960");
extern const CHBTraceInfo traceFindPresortedPointName __asm__("d_09d85ae4");
extern const char textFindPresortedPointName[] __asm__("s_099ff9a4");
extern const CHBTraceInfo traceFindPresortedLineName __asm__("d_09d85ad8");
extern const char textFindPresortedLineName[] __asm__("s_099ff9e4");
extern const CHBTraceInfo traceDoSelectionChangeStuff __asm__("d_09d85acc");
extern const char textDoSelectionChangeStuff[] __asm__("s_099ffa24");
extern const CHBTraceInfo traceSetNewSelectedItem __asm__("d_09d85ac0");
extern const char textSetNewSelectedItem[] __asm__("s_099ffa64");
extern const CHBTraceInfo traceSetPOISelectionState __asm__("d_09d85ab4");
extern const char textSetPOISelectionState[] __asm__("s_099ffaa0");
extern const CHBTraceInfo traceDoUnpackPOIContainer __asm__("d_09d85aa8");
extern const char textDoUnpackPOIContainer[] __asm__("s_099ffae0");
extern const CHBTraceInfo traceSelectElementByLocationDescription __asm__("d_09d85a9c");
extern const char textSelectElementByLocationDescription[] __asm__("s_099ffb20");
extern const CHBTraceInfo traceResponseInfo __asm__("d_09d85a90");
extern const char textResponseInfo[] __asm__("s_099ffb6c");
extern const CHBTraceInfo traceFindPresortedGDBPointName __asm__("d_09d85a84");
extern const char textFindPresortedGDBPointName[] __asm__("s_099ffba4");
extern const CHBTraceInfo traceFindInfoForArea __asm__("d_09d85a78");
extern const char textFindInfoForArea[] __asm__("s_099ffbe8");
extern const CHBTraceInfo traceFindInfoForPosition __asm__("d_09d85a6c");
extern const char textFindInfoForPosition[] __asm__("s_099ffc24");
extern const CHBTraceInfo traceSelectPOI __asm__("d_09d85a60");
extern const char textSelectPOI[] __asm__("s_099ffc64");
extern const CHBTraceInfo traceFindTMCPositions __asm__("d_09d85a54");
extern const char textFindTMCPositions[] __asm__("s_099ffc98");
extern const CHBTraceInfo traceFindTopTargetPositions __asm__("d_09d85a48");
extern const char textFindTopTargetPositions[] __asm__("s_099ffcd4");
extern const CHBTraceInfo traceSetTMCSelectionState __asm__("d_09d85a3c");
extern const char textSetTMCSelectionState[] __asm__("s_099ffd14");
extern const CHBTraceInfo traceFindManeuverPointPositions __asm__("d_09d85a30");
extern const char textFindManeuverPointPositions[] __asm__("s_099ffd54");
extern const CHBTraceInfo traceSelectTarget __asm__("d_09d85a24");
extern const char textSelectTarget[] __asm__("s_099ffd98");

void staticInitGMapNameManager(int initialize, int priority) __asm__("FUN_09290ecc");

void staticInitGMapNameManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNames, handleMapViewerCommonNamingCGMapNameManagerPrintPlacedNames, nameMapViewerCommonNamingCGMapNameManagerPrintPlacedNames, helpMapViewerCommonNamingCGMapNameManagerPrintPlacedNames);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNamesMask, &requestInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNames, textMask, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNamesResult, &requestInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNames, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPOIPositions, textFindPOIPositions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTryReposition, textTryReposition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPositions, textFindPositions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPositionsIntern, textFindPositionsIntern);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceBeginFindPositions, textBeginFindPositions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestPOIStringForInfo, textRequestPOIStringForInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestPOIStringForInfoStep, textRequestPOIStringForInfoStep);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPresortedNamePosition, textFindPresortedNamePosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPresortedStreetSigns, textFindPresortedStreetSigns);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPresortedPointName, textFindPresortedPointName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPresortedLineName, textFindPresortedLineName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoSelectionChangeStuff, textDoSelectionChangeStuff);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetNewSelectedItem, textSetNewSelectedItem);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetPOISelectionState, textSetPOISelectionState);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDoUnpackPOIContainer, textDoUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSelectElementByLocationDescription, textSelectElementByLocationDescription);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseInfo, textResponseInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindPresortedGDBPointName, textFindPresortedGDBPointName);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindInfoForArea, textFindInfoForArea);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindInfoForPosition, textFindInfoForPosition);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSelectPOI, textSelectPOI);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindTMCPositions, textFindTMCPositions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindTopTargetPositions, textFindTopTargetPositions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetTMCSelectionState, textSetTMCSelectionState);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFindManeuverPointPositions, textFindManeuverPointPositions);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSelectTarget, textSelectTarget);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullRectGuard == 1) {
            constructNullRect(&nullRect);
        }
    if (int now = priority == 0xffff && initialize == 0)
        --nullRectGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSelectTarget);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindManeuverPointPositions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetTMCSelectionState);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindTopTargetPositions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindTMCPositions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSelectPOI);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindInfoForPosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindInfoForArea);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPresortedGDBPointName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSelectElementByLocationDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoUnpackPOIContainer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetPOISelectionState);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetNewSelectedItem);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDoSelectionChangeStuff);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPresortedLineName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPresortedPointName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPresortedStreetSigns);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPresortedNamePosition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestPOIStringForInfoStep);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestPOIStringForInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceBeginFindPositions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPositionsIntern);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPositions);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTryReposition);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFindPOIPositions);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNamesResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNamesMask);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerCommonNamingCGMapNameManagerPrintPlacedNames);
}
