/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CParameterInfo;
class CRequestInfo;
class CResultInfo;
typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void constructString(CHBString *string, const char *text) __asm__("FUN_08078040");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceProcessEvent __asm__("d_09a6c6ac");
extern const char textProcessEvent[] __asm__("s_093e1944");
extern const CHBTraceInfo traceProcessEventForTimer __asm__("d_09a6c6a0");
extern const char textProcessEventForTimer[] __asm__("s_093e1970");
extern const CHBTraceInfo traceSelectDisplayManeuver __asm__("d_09a6c694");
extern const char textSelectDisplayManeuver[] __asm__("s_093e19a4");
extern const CHBTraceInfo traceTryToCreateJunction __asm__("d_09a6c688");
extern const char textTryToCreateJunction[] __asm__("s_093e19d8");
extern const CHBTraceInfo traceSetVisible __asm__("d_09a6c67c");
extern const char textSetVisible[] __asm__("s_093e1a0c");
extern const CHBTraceInfo traceRequestNextIntersection __asm__("d_09a6c670");
extern const char textRequestNextIntersection[] __asm__("s_093e1a34");
extern const CHBTraceInfo traceSelectSign __asm__("d_09a6c664");
extern const char textSelectSign[] __asm__("s_093e1a6c");
extern const CHBTraceInfo traceSetDistanceToNextManeuver __asm__("d_09a6c658");
extern const char textSetDistanceToNextManeuver[] __asm__("s_093e1a94");
extern const CHBTraceInfo traceSetRouteInfoData __asm__("d_09a6c64c");
extern const char textSetRouteInfoData[] __asm__("s_093e1acc");
extern CRequestInfo requestInfoMapViewerJVDistanceToNextManeuver __asm__("d_09a6c630");
void handleMapViewerJVDistanceToNextManeuver() __asm__("FUN_080c0878");
extern const char nameMapViewerJVDistanceToNextManeuver[] __asm__("s_093e1afc");
extern const char helpMapViewerJVDistanceToNextManeuver[] __asm__("s_093e1b20");
extern CParameterInfo parameterInfoMapViewerJVDistanceToNextManeuverDistance __asm__("d_09a6c620");
extern const char textDistance[] __asm__("s_093e1b34");
extern CResultInfo resultInfoMapViewerJVDistanceToNextManeuverResult __asm__("d_09a6c618");
extern const char textResult[] __asm__("s_093e1b40");
extern CHBString stringJv __asm__("d_09a6c614");
extern const char textJv[] __asm__("s_093e1b48");
extern CRequestInfo requestInfoMapViewerJVPlotIZ __asm__("d_09a6c5f8");
void handleMapViewerJVPlotIZ() __asm__("FUN_080c0788");
extern const char nameMapViewerJVPlotIZ[] __asm__("s_093e1b4c");
extern const char helpMapViewerJVPlotIZ[] __asm__("s_093e1b60");
extern CParameterInfo parameterInfoMapViewerJVPlotIZFolder __asm__("d_09a6c5e8");
extern const char textFolder[] __asm__("s_093e1b88");
extern CParameterInfo parameterInfoMapViewerJVPlotIZState __asm__("d_09a6c5d8");
extern const char textState[] __asm__("s_093e1b90");
extern CResultInfo resultInfoMapViewerJVPlotIZResult __asm__("d_09a6c5d0");

void staticInitGMapJVView(int initialize, int priority) __asm__("FUN_080c2ff8");

void staticInitGMapJVView(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEvent, textProcessEvent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceProcessEventForTimer, textProcessEventForTimer);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSelectDisplayManeuver, textSelectDisplayManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceTryToCreateJunction, textTryToCreateJunction);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetVisible, textSetVisible);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestNextIntersection, textRequestNextIntersection);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSelectSign, textSelectSign);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetDistanceToNextManeuver, textSetDistanceToNextManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetRouteInfoData, textSetRouteInfoData);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVDistanceToNextManeuver, handleMapViewerJVDistanceToNextManeuver, nameMapViewerJVDistanceToNextManeuver, helpMapViewerJVDistanceToNextManeuver);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVDistanceToNextManeuverDistance, &requestInfoMapViewerJVDistanceToNextManeuver, textDistance, 2);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVDistanceToNextManeuverResult, &requestInfoMapViewerJVDistanceToNextManeuver, textResult, 2);
    if (int now = priority == 0xffff && initialize == 1)
        constructString(&stringJv, textJv);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerJVPlotIZ, handleMapViewerJVPlotIZ, nameMapViewerJVPlotIZ, helpMapViewerJVPlotIZ);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVPlotIZFolder, &requestInfoMapViewerJVPlotIZ, textFolder, 2);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerJVPlotIZState, &requestInfoMapViewerJVPlotIZ, textState, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerJVPlotIZResult, &requestInfoMapViewerJVPlotIZ, textResult, 2);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVPlotIZResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVPlotIZState);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVPlotIZFolder);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVPlotIZ);
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&stringJv);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerJVDistanceToNextManeuverResult);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerJVDistanceToNextManeuverDistance);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerJVDistanceToNextManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetRouteInfoData);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetDistanceToNextManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSelectSign);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestNextIntersection);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetVisible);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceTryToCreateJunction);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSelectDisplayManeuver);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEventForTimer);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceProcessEvent);
}
