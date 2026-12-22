/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CGGRImageArray;
class CGGRImageCache;
class CGGRImageMap;
class CGGRImageNodes;
class CGGRImagePool;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructImageArray(CGGRImageArray *images, int size) __asm__("FUN_08d11400");
void constructImageCache(CGGRImageCache *cache, int size) __asm__("FUN_08d0b5ac");
void destroyImageMap(CGGRImageMap *map) __asm__("FUN_08d10a5c");
void destroyImagePool(CGGRImagePool *pool) __asm__("FUN_08d0b584");
void destroyImageNodes(CGGRImageNodes *nodes) __asm__("FUN_08d0effc");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceSetStatusDraw __asm__("d_09d0cb38");
extern const char textSetStatusDraw[] __asm__("s_0983000c");
extern const CHBTraceInfo traceRender __asm__("d_09d0cb2c");
extern const char textRender[] __asm__("s_09830040");
extern CGGRImageArray gRImageArray __asm__("d_09d0cb10");
extern CGGRImageCache gRImageCache __asm__("d_09d0cacc");
extern CGGRImageMap gRImageMap __asm__("d_09d0cae4");
extern CGGRImagePool gRImagePool __asm__("d_09d0cad0");
extern CGGRImageNodes gRImageNodes __asm__("d_09d0cb14");

void staticInitGGRImageList(int initialize, int priority) __asm__("FUN_08d0f024");

void staticInitGGRImageList(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetStatusDraw, textSetStatusDraw);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRender, textRender);
    if (int now = priority == 0xffff && initialize == 1)
        constructImageArray(&gRImageArray, 1024);
    if (int now = priority == 0xffff && initialize == 1)
        constructImageCache(&gRImageCache, 1024);
    if (int now = priority == 0xffff && initialize == 0) {
        destroyImageMap(&gRImageMap);
        destroyImagePool(&gRImagePool);
    }
    if (int now = priority == 0xffff && initialize == 0)
        destroyImageNodes(&gRImageNodes);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRender);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetStatusDraw);
}
