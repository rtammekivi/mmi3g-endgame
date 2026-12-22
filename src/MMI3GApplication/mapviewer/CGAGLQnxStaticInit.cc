/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CGSurfaceMap;
class CGSurfacePair;
class CHBMutex;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void constructSurfacePair(CGSurfacePair *pair) __asm__("FUN_08d06758");
void constructSurfaceMap(CGSurfaceMap *map, int size) __asm__("FUN_085ad2a4");
void destroySurfaceMap(CGSurfaceMap *map) __asm__("FUN_085acc7c");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCleanup __asm__("d_09d0ca48");
extern const char textCleanup[] __asm__("s_0982f66c");
extern const CHBTraceInfo traceCGAGLQnx __asm__("d_09d0ca3c");
extern const char textCGAGLQnx[] __asm__("s_0982f698");
extern const CHBTraceInfo traceBlit1 __asm__("d_09d0ca30");
extern const char textBlit1[] __asm__("s_0982f6c4");
extern const CHBTraceInfo traceBlit2 __asm__("d_09d0ca24");
extern const char textBlit2[] __asm__("s_0982f6ec");
extern const CHBTraceInfo traceMakeCurrent __asm__("d_09d0ca18");
extern const char textMakeCurrent[] __asm__("s_0982f714");
extern const CHBTraceInfo traceRecreateSurface __asm__("d_09d0ca0c");
extern const char textRecreateSurface[] __asm__("s_0982f744");
extern const CHBTraceInfo traceAttachWindowSurface __asm__("d_09d0ca00");
extern const char textAttachWindowSurface[] __asm__("s_0982f778");
extern const CHBTraceInfo traceInitSurface __asm__("d_09d0c9f4");
extern const char textInitSurface[] __asm__("s_0982f7b0");
extern const CHBTraceInfo traceRenderImage __asm__("d_09d0c9e8");
extern const char textRenderImage[] __asm__("s_0982f7e0");
extern const CHBTraceInfo traceCGSurfaceQnxAttachWindowSurface __asm__("d_09d0c9dc");
extern const char textCGSurfaceQnxAttachWindowSurface[] __asm__("s_0982f810");
extern const CHBTraceInfo traceGetColorDepth __asm__("d_09d0c9d0");
extern const char textGetColorDepth[] __asm__("s_0982f854");
extern const CHBTraceInfo traceCGSurfaceQnxEmptyWindowSurfaceCache __asm__("d_09d0c9c4");
extern const char textCGSurfaceQnxEmptyWindowSurfaceCache[] __asm__("s_0982f884");
extern const CHBTraceInfo traceInitPBufferSurface __asm__("d_09d0c9b8");
extern const char textInitPBufferSurface[] __asm__("s_0982f8cc");
extern const CHBTraceInfo traceMakeUncurrent __asm__("d_09d0c9ac");
extern const char textMakeUncurrent[] __asm__("s_0982f900");
extern const CHBTraceInfo traceRenderSolidRectangle __asm__("d_09d0c9a0");
extern const char textRenderSolidRectangle[] __asm__("s_0982f930");
extern const CHBTraceInfo traceRenderRectangle __asm__("d_09d0c994");
extern const char textRenderRectangle[] __asm__("s_0982f968");
extern const CHBTraceInfo traceClearSurface __asm__("d_09d0c988");
extern const char textClearSurface[] __asm__("s_0982f99c");
extern const CHBTraceInfo traceCGGlobalGFInitializationGet __asm__("d_09d0c97c");
extern const char textCGGlobalGFInitializationGet[] __asm__("s_0982f9cc");
extern const CHBTraceInfo traceCGGlobalGFInitializationGetZBufferConfig __asm__("d_09d0c970");
extern const char textCGGlobalGFInitializationGetZBufferConfig[] __asm__("s_0982fa04");
extern const CHBTraceInfo traceCGGlobalGFInitializationGetConfig __asm__("d_09d0c964");
extern const char textCGGlobalGFInitializationGetConfig[] __asm__("s_0982fa48");
extern const CHBTraceInfo traceCGGlobalGFInitializationFree __asm__("d_09d0c958");
extern const char textCGGlobalGFInitializationFree[] __asm__("s_0982fa84");
extern const CHBTraceInfo traceRenderAlphaRectangle __asm__("d_09d0c94c");
extern const char textRenderAlphaRectangle[] __asm__("s_0982fabc");
extern const CHBTraceInfo traceSetClipping __asm__("d_09d0c940");
extern const char textSetClipping[] __asm__("s_0982faf4");
extern const CHBTraceInfo traceDisableClipping __asm__("d_09d0c934");
extern const char textDisableClipping[] __asm__("s_0982fb24");
extern const CHBTraceInfo traceCGSurfaceQnxCreateGFSurface __asm__("d_09d0c928");
extern const char textCGSurfaceQnxCreateGFSurface[] __asm__("s_0982fb58");
extern const CHBTraceInfo traceCGSurfaceQnxCreateEGLSurface __asm__("d_09d0c91c");
extern const char textCGSurfaceQnxCreateEGLSurface[] __asm__("s_0982fb98");
extern const CHBTraceInfo traceCGSurfaceQnxDetachWindowSurface __asm__("d_09d0c910");
extern const char textCGSurfaceQnxDetachWindowSurface[] __asm__("s_0982fbd8");
extern CHBMutex mutex __asm__("d_09d0c908");
extern CGSurfacePair surfacePair __asm__("d_09d0c8ec");
extern CGSurfacePair surfacePair2 __asm__("d_09d0c8e4");
extern CHBMutex mutex2 __asm__("d_09d0c8ac");
extern CGSurfaceMap surfaceMap __asm__("d_09d0c894");

void staticInitGAGLQnx(int initialize, int priority) __asm__("FUN_08d0aa10");

void staticInitGAGLQnx(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCleanup, textCleanup);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGAGLQnx, textCGAGLQnx);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceBlit1, textBlit1);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceBlit2, textBlit2);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMakeCurrent, textMakeCurrent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRecreateSurface, textRecreateSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceAttachWindowSurface, textAttachWindowSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitSurface, textInitSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderImage, textRenderImage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGSurfaceQnxAttachWindowSurface, textCGSurfaceQnxAttachWindowSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetColorDepth, textGetColorDepth);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGSurfaceQnxEmptyWindowSurfaceCache, textCGSurfaceQnxEmptyWindowSurfaceCache);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceInitPBufferSurface, textInitPBufferSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceMakeUncurrent, textMakeUncurrent);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderSolidRectangle, textRenderSolidRectangle);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderRectangle, textRenderRectangle);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceClearSurface, textClearSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobalGFInitializationGet, textCGGlobalGFInitializationGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobalGFInitializationGetZBufferConfig, textCGGlobalGFInitializationGetZBufferConfig);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobalGFInitializationGetConfig, textCGGlobalGFInitializationGetConfig);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGlobalGFInitializationFree, textCGGlobalGFInitializationFree);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRenderAlphaRectangle, textRenderAlphaRectangle);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetClipping, textSetClipping);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDisableClipping, textDisableClipping);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGSurfaceQnxCreateGFSurface, textCGSurfaceQnxCreateGFSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGSurfaceQnxCreateEGLSurface, textCGSurfaceQnxCreateEGLSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGSurfaceQnxDetachWindowSurface, textCGSurfaceQnxDetachWindowSurface);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructSurfacePair(&surfacePair);
    if (int now = priority == 0xffff && initialize == 1)
        constructSurfacePair(&surfacePair2);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex2, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructSurfaceMap(&surfaceMap, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroySurfaceMap(&surfaceMap);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGSurfaceQnxDetachWindowSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGSurfaceQnxCreateEGLSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGSurfaceQnxCreateGFSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDisableClipping);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetClipping);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderAlphaRectangle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobalGFInitializationFree);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobalGFInitializationGetConfig);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobalGFInitializationGetZBufferConfig);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGlobalGFInitializationGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceClearSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderRectangle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderSolidRectangle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMakeUncurrent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitPBufferSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGSurfaceQnxEmptyWindowSurfaceCache);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetColorDepth);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGSurfaceQnxAttachWindowSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRenderImage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceInitSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceAttachWindowSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRecreateSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceMakeCurrent);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceBlit2);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceBlit1);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGAGLQnx);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCleanup);
}
