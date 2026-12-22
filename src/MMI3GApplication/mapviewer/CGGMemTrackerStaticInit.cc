/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV13CGGMemTracker=0x0982d5d0 _ZN16CGGMemTrackerJobD2Ev=0x080830c8 _ZN17CGGMemTextureListD1Ev=0x08cf6e70 _ZN16CGGMemBufferListD1Ev=0x08cf6f1c _ZN16CGGMemSurfaceMapD1Ev=0x08cf6fc8 */
#pragma interface

#include "CHBTrace.h"

class CGMutex;
class CParameterInfo;
class CRequestInfo;
typedef void (*RequestHandler)();

class CGGMemTrackerJob {
public:
    virtual ~CGGMemTrackerJob();

    int m_data[3];
};

class CGGMemTextureList {
public:
    ~CGGMemTextureList();

    int m_data[10];
};

class CGGMemBufferList {
public:
    ~CGGMemBufferList();

    int m_data[9];
};

class CGGMemSurfaceMap {
public:
    ~CGGMemSurfaceMap();

    int m_data[8];
};

class CGGMemTracker : public CGGMemTrackerJob {
public:
    virtual ~CGGMemTracker() {}

    CGGMemTextureList m_textures;
    CGGMemBufferList m_buffers;
    CGGMemSurfaceMap m_surfaces;
    CGGMemSurfaceMap m_eglSurfaces;
};

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructMutex(CGMutex *mutex, int count, int flags) __asm__("FUN_080847d8");
void constructTracker(CGGMemTracker *tracker) __asm__("FUN_08cf701c");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void parameterInfoInit(CParameterInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b720");
void parameterInfoFini(CParameterInfo *info) __asm__("FUN_0807b794");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void destroyMutex(CGMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceCGGMemTrackerAllocMglTexImage2D __asm__("d_09d0b574");
extern const char textCGGMemTrackerAllocMglTexImage2D[] __asm__("s_0982da20");
extern const CHBTraceInfo traceCGGMemTrackerPrintMemoryUsage __asm__("d_09d0b568");
extern const char textCGGMemTrackerPrintMemoryUsage[] __asm__("s_0982da5c");
extern const CHBTraceInfo traceCGGMemTrackerAllocMglBufferDataOES __asm__("d_09d0b55c");
extern const char textCGGMemTrackerAllocMglBufferDataOES[] __asm__("s_0982da94");
extern const CHBTraceInfo traceCGGMemTrackerAllocMsurface __asm__("d_09d0b550");
extern const char textCGGMemTrackerAllocMsurface[] __asm__("s_0982dad4");
extern const CHBTraceInfo traceCGGMemTrackerFreeMsurface __asm__("d_09d0b544");
extern const char textCGGMemTrackerFreeMsurface[] __asm__("s_0982db0c");
extern const CHBTraceInfo traceCGGMemTrackerAllocMeglSurface __asm__("d_09d0b538");
extern const char textCGGMemTrackerAllocMeglSurface[] __asm__("s_0982db40");
extern const CHBTraceInfo traceCGGMemTrackerFreeMeglSurface __asm__("d_09d0b52c");
extern const char textCGGMemTrackerFreeMeglSurface[] __asm__("s_0982db78");
extern const CHBTraceInfo traceCGGMemTrackerFreeMglDeleteBuffersOES __asm__("d_09d0b520");
extern const char textCGGMemTrackerFreeMglDeleteBuffersOES[] __asm__("s_0982dbb0");
extern const CHBTraceInfo traceCGGMemTrackerFreeMglDeleteTextures __asm__("d_09d0b514");
extern const char textCGGMemTrackerFreeMglDeleteTextures[] __asm__("s_0982dbf0");
extern CGMutex mutex __asm__("d_09d0b50c");
extern CGGMemTracker gMemTracker __asm__("d_09d0b444");
extern CRequestInfo requestInfoMapViewerMemTrackPrintMemory __asm__("d_09d0b4f0");
void handleMapViewerMemTrackPrintMemory() __asm__("FUN_08cf7470");
extern const char nameMapViewerMemTrackPrintMemory[] __asm__("s_0982dc30");
extern const char helpMapViewerMemTrackPrintMemory[] __asm__("s_0982dc50");
extern CParameterInfo parameterInfoMapViewerMemTrackPrintMemoryOptions __asm__("d_09d0b4e0");
extern const char textOptions[] __asm__("s_0982dc6c");

void staticInitGGMemTracker(int initialize, int priority) __asm__("FUN_08cf8f94");

void staticInitGGMemTracker(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerAllocMglTexImage2D, textCGGMemTrackerAllocMglTexImage2D);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerPrintMemoryUsage, textCGGMemTrackerPrintMemoryUsage);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerAllocMglBufferDataOES, textCGGMemTrackerAllocMglBufferDataOES);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerAllocMsurface, textCGGMemTrackerAllocMsurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerFreeMsurface, textCGGMemTrackerFreeMsurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerAllocMeglSurface, textCGGMemTrackerAllocMeglSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerFreeMeglSurface, textCGGMemTrackerFreeMeglSurface);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerFreeMglDeleteBuffersOES, textCGGMemTrackerFreeMglDeleteBuffersOES);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGGMemTrackerFreeMglDeleteTextures, textCGGMemTrackerFreeMglDeleteTextures);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructTracker(&gMemTracker);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoMapViewerMemTrackPrintMemory, handleMapViewerMemTrackPrintMemory, nameMapViewerMemTrackPrintMemory, helpMapViewerMemTrackPrintMemory);
    if (int now = priority == 0xffff && initialize == 1)
        parameterInfoInit(&parameterInfoMapViewerMemTrackPrintMemoryOptions, &requestInfoMapViewerMemTrackPrintMemory, textOptions, 1);
    if (int now = priority == 0xffff && initialize == 0)
        parameterInfoFini(&parameterInfoMapViewerMemTrackPrintMemoryOptions);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoMapViewerMemTrackPrintMemory);
    if (int now = priority == 0xffff && initialize == 0)
        gMemTracker.CGGMemTracker::~CGGMemTracker();
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerFreeMglDeleteTextures);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerFreeMglDeleteBuffersOES);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerFreeMeglSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerAllocMeglSurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerFreeMsurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerAllocMsurface);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerAllocMglBufferDataOES);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerPrintMemoryUsage);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGGMemTrackerAllocMglTexImage2D);
}
