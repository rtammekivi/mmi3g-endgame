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

extern const CHBTraceInfo traceZoomToRoutes __asm__("d_09d8a9d0");
extern const char textZoomToRoutes[] __asm__("s_09a11170");
extern const CHBTraceInfo traceUpdateOverviewViewport __asm__("d_09d8a9c4");
extern const char textUpdateOverviewViewport[] __asm__("s_09a111a0");
extern const CHBTraceInfo traceSetCarPos __asm__("d_09d8a9b8");
extern const char textSetCarPos[] __asm__("s_09a111dc");
extern const CHBTraceInfo traceCalcBitmapFrame __asm__("d_09d8a9ac");
extern const char textCalcBitmapFrame[] __asm__("s_09a11208");
extern const CHBTraceInfo traceCalcOverviewBoxAndScale __asm__("d_09d8a9a0");
extern const char textCalcOverviewBoxAndScale[] __asm__("s_09a1123c");
extern const CHBTraceInfo traceZoomToBoxAndScale __asm__("d_09d8a994");
extern const char textZoomToBoxAndScale[] __asm__("s_09a11278");
extern const CHBTraceInfo traceGenerateOverviewViewport __asm__("d_09d8a988");
extern const char textGenerateOverviewViewport[] __asm__("s_09a112ac");
extern CRequestInfo requestInfoMapViewerRouteBrowserDiscreteScales __asm__("d_09d8a96c");
void handleMapViewerRouteBrowserDiscreteScales() __asm__("FUN_0933f29c");
extern const char nameMapViewerRouteBrowserDiscreteScales[] __asm__("s_09a112e8");
extern const char helpMapViewerRouteBrowserDiscreteScales[] __asm__("s_09a11310");
extern CResultInfo resultInfoMapViewerRouteBrowserDiscreteScalesResult __asm__("d_09d8a964");
extern const char textResult[] __asm__("s_09a11334");

void staticInitGProvider(int initialize, int priority) __asm__("FUN_09340228");

void staticInitGProvider(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceZoomToRoutes, textZoomToRoutes);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateOverviewViewport, textUpdateOverviewViewport);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetCarPos, textSetCarPos);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalcBitmapFrame, textCalcBitmapFrame);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCalcOverviewBoxAndScale, textCalcOverviewBoxAndScale);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceZoomToBoxAndScale, textZoomToBoxAndScale);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGenerateOverviewViewport, textGenerateOverviewViewport);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRouteBrowserDiscreteScales, handleMapViewerRouteBrowserDiscreteScales, nameMapViewerRouteBrowserDiscreteScales, helpMapViewerRouteBrowserDiscreteScales);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRouteBrowserDiscreteScalesResult, &requestInfoMapViewerRouteBrowserDiscreteScales, textResult, 2);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRouteBrowserDiscreteScalesResult);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRouteBrowserDiscreteScales);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGenerateOverviewViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceZoomToBoxAndScale);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalcOverviewBoxAndScale);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCalcBitmapFrame);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetCarPos);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateOverviewViewport);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceZoomToRoutes);
}
