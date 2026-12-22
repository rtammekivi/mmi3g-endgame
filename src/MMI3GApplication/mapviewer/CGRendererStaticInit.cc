/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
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
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceSetImageInstanceGroupType __asm__("d_09d8a5ac");
extern const char textSetImageInstanceGroupType[] __asm__("s_09a0d9e8");
extern const CHBTraceInfo traceRenderTemporaryIcons __asm__("d_09d8a5a0");
extern const char textRenderTemporaryIcons[] __asm__("s_09a0da28");
extern const CHBTraceInfo traceRender3DCarsor __asm__("d_09d8a594");
extern const char textRender3DCarsor[] __asm__("s_09a0da60");
extern const CHBTraceInfo traceRenderBitmapCarsor __asm__("d_09d8a588");
extern const char textRenderBitmapCarsor[] __asm__("s_09a0da94");
extern const CHBTraceInfo traceFillTmcSignInfos __asm__("d_09d8a57c");
extern const char textFillTmcSignInfos[] __asm__("s_09a0dacc");
extern CRequestInfo requestInfoMapViewerRendererSetHighlight __asm__("d_09d8a560");
void handleMapViewerRendererSetHighlight() __asm__("FUN_0931bb8c");
extern const char nameMapViewerRendererSetHighlight[] __asm__("s_09a0db00");
extern const char helpMapViewerRendererSetHighlight[] __asm__("s_09a0db20");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightR __asm__("d_09d8a550");
extern const char textR[] __asm__("s_09a0db54");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightG __asm__("d_09d8a540");
extern const char textG[] __asm__("s_09a0db58");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightB __asm__("d_09d8a530");
extern const char textB[] __asm__("s_09a0db5c");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightA __asm__("d_09d8a520");
extern const char textA[] __asm__("s_09a0db60");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightS0 __asm__("d_09d8a510");
extern const char textS0[] __asm__("s_09a0db64");
extern CParameterInfo parameterInfoMapViewerRendererSetHighlightS1 __asm__("d_09d8a500");
extern const char textS1[] __asm__("s_09a0db68");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldR __asm__("d_09d8a4f8");
extern const char textOldR[] __asm__("s_09a0db6c");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldG __asm__("d_09d8a4f0");
extern const char textOldG[] __asm__("s_09a0db74");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldB __asm__("d_09d8a4e8");
extern const char textOldB[] __asm__("s_09a0db7c");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldA __asm__("d_09d8a4e0");
extern const char textOldA[] __asm__("s_09a0db84");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldS0 __asm__("d_09d8a4d8");
extern const char textOldS0[] __asm__("s_09a0db8c");
extern CResultInfo resultInfoMapViewerRendererSetHighlightOldS1 __asm__("d_09d8a4d0");
extern const char textOldS1[] __asm__("s_09a0db94");

void staticInitGRenderer(int initialize, int priority) __asm__("FUN_0931d888");

void staticInitGRenderer(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetImageInstanceGroupType, textSetImageInstanceGroupType);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderTemporaryIcons, textRenderTemporaryIcons);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender3DCarsor, textRender3DCarsor);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderBitmapCarsor, textRenderBitmapCarsor);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceFillTmcSignInfos, textFillTmcSignInfos);
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullScreenPointGuard == 1) {
            nullScreenPoint.m_first = 0;
            nullScreenPoint.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerRendererSetHighlight, handleMapViewerRendererSetHighlight, nameMapViewerRendererSetHighlight, helpMapViewerRendererSetHighlight);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRendererSetHighlightR, &requestInfoMapViewerRendererSetHighlight, textR, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRendererSetHighlightG, &requestInfoMapViewerRendererSetHighlight, textG, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRendererSetHighlightB, &requestInfoMapViewerRendererSetHighlight, textB, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRendererSetHighlightA, &requestInfoMapViewerRendererSetHighlight, textA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRendererSetHighlightS0, &requestInfoMapViewerRendererSetHighlight, textS0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerRendererSetHighlightS1, &requestInfoMapViewerRendererSetHighlight, textS1, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRendererSetHighlightOldR, &requestInfoMapViewerRendererSetHighlight, textOldR, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRendererSetHighlightOldG, &requestInfoMapViewerRendererSetHighlight, textOldG, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRendererSetHighlightOldB, &requestInfoMapViewerRendererSetHighlight, textOldB, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRendererSetHighlightOldA, &requestInfoMapViewerRendererSetHighlight, textOldA, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRendererSetHighlightOldS0, &requestInfoMapViewerRendererSetHighlight, textOldS0, 1);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoMapViewerRendererSetHighlightOldS1, &requestInfoMapViewerRendererSetHighlight, textOldS1, 1);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRendererSetHighlightOldS1);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRendererSetHighlightOldS0);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRendererSetHighlightOldA);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRendererSetHighlightOldB);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRendererSetHighlightOldG);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoMapViewerRendererSetHighlightOldR);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRendererSetHighlightS1);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRendererSetHighlightS0);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRendererSetHighlightA);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRendererSetHighlightB);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRendererSetHighlightG);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerRendererSetHighlightR);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerRendererSetHighlight);
    if (int now = priority == 0xffff && initialize == 0)
        --nullScreenPointGuard;
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceFillTmcSignInfos);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderBitmapCarsor);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender3DCarsor);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderTemporaryIcons);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetImageInstanceGroupType);
}
