/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CParameterInfo;
class CRequestInfo;
class CResultInfo;

struct CGMarkedValue {
    void set(int value) { m_value = value; }

    int m_value;
};

typedef void (*RequestHandler)();

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructString(CHBString *string, const char *text) __asm__("FUN_08078040");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void destroyString(CHBString *string) __asm__("FUN_08077774");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceInit __asm__("d_09d8a234");
extern const char textInit[] __asm__("s_09a0c1b4");
extern const CHBTraceInfo traceRender __asm__("d_09d8a228");
extern const char textRender[] __asm__("s_09a0c1e0");
extern const CHBTraceInfo traceFinishRender __asm__("d_09d8a21c");
extern const char textFinishRender[] __asm__("s_09a0c210");
extern const CHBTraceInfo traceSwitchRenderToMap __asm__("d_09d8a210");
extern const char textSwitchRenderToMap[] __asm__("s_09a0c244");
extern const CHBTraceInfo traceEndNewImageInstanceGroup __asm__("d_09d8a204");
extern const char textEndNewImageInstanceGroup[] __asm__("s_09a0c280");
extern const CHBTraceInfo traceRenderTemporaryIcons __asm__("d_09d8a1f8");
extern const char textRenderTemporaryIcons[] __asm__("s_09a0c2c0");
extern const CHBTraceInfo traceUpdateViewingFrustum __asm__("d_09d8a1ec");
extern const char textUpdateViewingFrustum[] __asm__("s_09a0c2fc");
extern CGMarkedValue markedValues[2] __asm__("d_09d8a1e4");
extern CHBString rendererName __asm__("d_09d8a160");
extern const char text25DMap[] __asm__("s_09a0c338");
extern CRequestInfo requestInfoMapViewer25D2SetDbgFlags __asm__("d_09d8a1c8");
void handleMapViewer25D2SetDbgFlags() __asm__("FUN_09307a34");
extern const char nameMapViewer25D2SetDbgFlags[] __asm__("s_09a0c340");
extern const char helpMapViewer25D2SetDbgFlags[] __asm__("s_09a0c35c");
extern CParameterInfo parameterInfoMapViewer25D2SetDbgFlagsParam __asm__("d_09d8a1b8");
extern const char textParam[] __asm__("s_09a0c37c");
extern CResultInfo resultInfoMapViewer25D2SetDbgFlagsPrevFlags __asm__("d_09d8a1b0");
extern const char textPrevFlags[] __asm__("s_09a0c384");
extern CRequestInfo requestInfoMapViewer25D2MarkDispPos __asm__("d_09d8a194");
void handleMapViewer25D2MarkDispPos() __asm__("FUN_09307a80");
extern const char nameMapViewer25D2MarkDispPos[] __asm__("s_09a0c390");
extern const char helpMapViewer25D2MarkDispPos[] __asm__("s_09a0c3ac");
extern CParameterInfo parameterInfoMapViewer25D2MarkDispPosX __asm__("d_09d8a184");
extern const char textX[] __asm__("s_09a0c3c4");
extern CParameterInfo parameterInfoMapViewer25D2MarkDispPosY __asm__("d_09d8a174");
extern const char textY[] __asm__("s_09a0c3c8");
extern CResultInfo resultInfoMapViewer25D2MarkDispPosPrevx __asm__("d_09d8a16c");
extern const char textPrevx[] __asm__("s_09a0c3cc");
extern CResultInfo resultInfoMapViewer25D2MarkDispPosPrevy __asm__("d_09d8a164");
extern const char textPrevy[] __asm__("s_09a0c3d4");

void staticInitCG25DRenderer2(int initialize, int priority) __asm__("FUN_0930c01c");

void staticInitCG25DRenderer2(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInit, textInit);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender, textRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFinishRender, textFinishRender);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSwitchRenderToMap, textSwitchRenderToMap);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceEndNewImageInstanceGroup, textEndNewImageInstanceGroup);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderTemporaryIcons, textRenderTemporaryIcons);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceUpdateViewingFrustum, textUpdateViewingFrustum);
    if (int now = priority == 0xffff && initialize == 1) {
        int none = -1;
        markedValues[0].set(none);
        markedValues[1].set(none);
    }
    if (int now = priority == 0xffff && initialize == 1)
        constructString(&rendererName, text25DMap);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer25D2SetDbgFlags, handleMapViewer25D2SetDbgFlags, nameMapViewer25D2SetDbgFlags, helpMapViewer25D2SetDbgFlags);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer25D2SetDbgFlagsParam, &requestInfoMapViewer25D2SetDbgFlags, textParam, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer25D2SetDbgFlagsPrevFlags, &requestInfoMapViewer25D2SetDbgFlags, textPrevFlags, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewer25D2MarkDispPos, handleMapViewer25D2MarkDispPos, nameMapViewer25D2MarkDispPos, helpMapViewer25D2MarkDispPos);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer25D2MarkDispPosX, &requestInfoMapViewer25D2MarkDispPos, textX, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewer25D2MarkDispPosY, &requestInfoMapViewer25D2MarkDispPos, textY, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer25D2MarkDispPosPrevx, &requestInfoMapViewer25D2MarkDispPos, textPrevx, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewer25D2MarkDispPosPrevy, &requestInfoMapViewer25D2MarkDispPos, textPrevy, 1);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer25D2MarkDispPosPrevy);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer25D2MarkDispPosPrevx);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer25D2MarkDispPosY);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer25D2MarkDispPosX);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer25D2MarkDispPos);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewer25D2SetDbgFlagsPrevFlags);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewer25D2SetDbgFlagsParam);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewer25D2SetDbgFlags);
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
    if (int now = priority == 0xffff && initialize == 0)
        destroyString(&rendererName);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceUpdateViewingFrustum);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderTemporaryIcons);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceEndNewImageInstanceGroup);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSwitchRenderToMap);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFinishRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInit);
}
