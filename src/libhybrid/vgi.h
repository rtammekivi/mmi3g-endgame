#ifndef VGI_H
#define VGI_H

#include "vg.h"

#define VG_BAD_HANDLE_ERROR 0x1000
#define VGI_QUEUE_TAG 0xdefa110cu
#define VG_PATH_CAPABILITY_ERROR 0x1003
#define VG_UNSUPPORTED_PATH_FORMAT_ERROR 0x1005

typedef struct VGIFormat {
    unsigned rBits : 4;
    unsigned gBits : 4;
    unsigned bBits : 4;
    unsigned aBits : 4;
    unsigned lBits : 4;
    unsigned order : 3;
    unsigned rgb : 1;
    unsigned unk0_24 : 8;
    unsigned rShift : 5;
    unsigned gShift : 5;
    unsigned bShift : 5;
    unsigned aShift : 5;
    unsigned lShift : 5;
    unsigned unk4_25 : 5;
    unsigned flags : 2;
} VGIFormat;

typedef struct VGIImageRef {
    int refs;
} VGIImageRef;

typedef struct VGISurface {
    int refs;
    int unk04;
    VGIImageRef *image;
    int unk0c[25];
    int bound;
} VGISurface;


typedef struct VGILevel {
    char *data;
    int stride;
    int width;
    int height;
} VGILevel;

typedef struct VGIImage {
    int unk00;
    int unk04;
    void *unk08;
    VGIFormat format;
    int unk14;
    int width;
    int height;
    int refs;
    int stride;
    int unk28;
    int numLevels;
    int unk30[2];
    int ownsData;
    int unk3c;
    struct VGIImage *parent;
    struct VGIImage *firstChild;
    struct VGIImage *next;
    VGILevel levels[12];
    char *data;
} VGIImage;

typedef struct VGIObject {
    int refs;
    VGIImage *target;
} VGIObject;

typedef struct VGIPathCache {
    const void *src;
    void *a;
    void *b;
    int unk0c;
    void *c;
    int unk14;
    void *unk18;
} VGIPathCache;

typedef struct VGIParams {
    int matrixMode;
    int fillRule;
    int imageQuality;
    int renderingQuality;
    int blendMode;
    int imageMode;
    int scissors[128];
    int numScissors;
    float strokeWidth;
    int capStyle;
    int joinStyle;
    float miterLimit;
    float dashes[16];
    int numDashes;
    float dashPhase;
    int unk274;
    float tileFill[4];
    float clearColor[4];
    int masking;
    int scissoring;
    int pixelLayout;
    int unk2a4[2];
    int filterPremultiplied;
    int filterChannels;
    float matrices[4][9];
} VGIParams;

typedef struct VGIContext {
    union {
        int unk000[209];
        VGIParams params;
    };
    VGPaint fillPaint;
    VGPaint strokePaint;
    int unk34c;
    struct VGIQueue *handles;
    struct VGIObject *unk354;
    void *unk358;
    void *unk35c;
    VGIImageRef *image;
    void *fence;
    void *unk368;
    char unk36c[320];
    void *unk4ac;
    VGIPathCache pathCache;
    void *unk4cc;
    int unk4d0;
    int font;
    char unk4d8[104];
} VGIContext;

typedef struct VGIBinding {
    int unk00;
    void *refs[5];
    VGISurface *draw;
    VGISurface *read;
    VGISurface *mask;
    void *fence;
} VGIBinding;

typedef struct VGIState {
    int unk000[22];
    int unk058;
    int unk05c;
    void *unk060;
    void *unk064;
    int unk068[152];
    void *unk2c8;
    int unk2cc;
    void *paintImage;
    int unk2d4[10];
    VGIBinding bind;
} VGIState;

typedef struct VGITableNode {
    int refs;
    void *obj;
    struct VGITableNode *next;
} VGITableNode;

typedef struct VGITable {
    VGITableNode *bucket[256];
    int count;
} VGITable;

typedef struct VGIQueue {
    int unk0;
    int head;
    int tail;
    VGIState states[64];
    void *tables[3];
    void *font;
} VGIQueue;

typedef struct VGIPath {
    int unk00[4];
    int datatype;
    int unk14[2];
    int caps;
    int unk20;
    int numSegments;
    int unk28[2];
    int unk30;
} VGIPath;

typedef struct VGIPaint {
    int unk00;
    int unk04;
    void *unk08;
    unsigned short color[4];
    int unk14[9];
    float r;
    float g;
    float b;
    float a;
    int unk48;
    void *unk4c;
    int unk50[2];
    int numStops;
    int unk5c[3];
    VGIObject *image;
    void *unk6c;
    int unk70;
} VGIPaint;

typedef struct VGIPaintRef {
    int unk00;
    VGIPaint *paint;
    void *unk08;
} VGIPaintRef;

typedef struct VGIConfig {
    int width;
    int height;
    int rBits;
    int gBits;
    int bBits;
    int aBits;
    int lBits;
    int rShift;
    int gShift;
    int bShift;
    int aShift;
    char *data;
    int stride;
    char *maskData;
    int maskStride;
    int alphaFormat;
    int colorSpace;
    int unk44[4];
    int bytesPerPixel;
} VGIConfig;


extern const signed char vgiConfigs[20][12] __asm__("d_00048d2c") __attribute__((visibility("hidden")));
extern const VGIFormat vgiFormats[] __asm__("d_00048d24") __attribute__((visibility("hidden")));
#define VGI_FORMAT_RGBA8888 0

typedef struct VGIColor16 {
    unsigned short c[4];
} VGIColor16;

extern VGIContext *vgiGetContext(unsigned api);
extern void vgiLock(unsigned api);
extern void vgiUnlock(unsigned api);
extern void vgiSetError(VGIContext *ctx, int error) __asm__("FUN_0002521c");
extern int vgiIsAligned(const void *p, int align) __asm__("FUN_00025236");
extern int vgiIsPath(VGIContext *ctx, VGPath path) __asm__("FUN_0002b86c");
extern int vgiIsPaint(VGIContext *ctx, VGPaint paint) __asm__("FUN_0002b8b0");
extern VGIPath *vgiPathObject(VGPath path);
struct VGILenCache;
extern int vgiPathLength(VGIPath *p, struct VGILenCache *cache, int start, int n, float *length);
extern int vgiPointAlongPath(VGIPath *p, void *cache, int start, int n, float distance, float *point,
    float *tangent) __asm__("FUN_00033fd4");
extern int vgiPathBounds(VGIPath *p, float *minX, float *minY, float *maxX, float *maxY);
extern void *vgiPaintCreate(void) __asm__("FUN_0002f2ac");
extern void vgiPaintDestroy(void *p) __asm__("FUN_0002f2f8");
extern VGPaint vgiRegisterPaint(VGIContext *ctx, void *p) __asm__("FUN_0002bc04");
extern void vgiReleasePaint(VGIContext *ctx, VGPaint paint) __asm__("FUN_0002b954");
extern void vgiClearPaints(VGIContext *ctx, int modes) __asm__("FUN_0002b984");
extern void vgiSetFillPaint(VGIContext *ctx, VGPaint paint) __asm__("FUN_0002bc34");
extern void vgiSetStrokePaint(VGIContext *ctx, VGPaint paint) __asm__("FUN_0002bc50");
extern VGIPaint *vgiPaintObject(VGPaint paint) __asm__("FUN_0002fcb8");
extern void vgiPaintChanged(VGIContext *ctx, VGIPaint *p) __asm__("FUN_0002bb10");
extern void vgiColorSet(unsigned short *c, unsigned rgba, const VGIFormat *f) __asm__("FUN_0002a500");
extern float vgiByteToFloat(unsigned char b) __asm__("FUN_0002d100");
extern void vgiPaintUsed(VGIContext *ctx, VGIPaint *p) __asm__("FUN_0002b9f8");
extern unsigned vgiColorPack(const unsigned short *c, const VGIFormat *f) __asm__("FUN_0002a6ec");
extern int vgiFtoi(int bits);
extern int vgiFormatEqual(const VGIFormat *a, const VGIFormat *b) __asm__("FUN_0002a150");
extern void vgiColorUnpremultiply(unsigned short *c) __asm__("FUN_0002a240");
extern VGIColor16 vgiColorLerp(const unsigned short *a, const unsigned short *b, unsigned short t)
    __asm__("FUN_0002a300");
extern void vgiColorPremultiply(unsigned short *c) __asm__("FUN_0002a3c8");
extern void vgiColorConvert(unsigned short *c, int flags) __asm__("FUN_0002a40c");
extern unsigned short vgiLinearToGamma(unsigned short x) __asm__("FUN_0002d034");
extern unsigned short vgiGammaToLinear(unsigned short x) __asm__("FUN_0002d098");
extern void vgiImageRelease(VGITableNode *image, int how) __asm__("FUN_00037858");
extern VGIImageRef *vgiPaintImage(void *p) __asm__("FUN_0002fcc6");
extern int vgiQueuePop(VGIQueue *q, int wait) __asm__("FUN_0002ab6c");
extern unsigned vgiTableHash(unsigned h) __asm__("FUN_000378d4");
extern void vgiTableDestroy(VGITable *table, int kind);
extern void vgiFontDestroy(void *font);
extern void vgiFreeTagged(unsigned tag, void *p) __asm__("FUN_00024db8");
extern void *vgiAllocTagged(unsigned tag, int size) __asm__("FUN_00024d8c");
extern void *vgiTableCreate(void) __asm__("FUN_000378fc");
extern void *vgiFontCreate(void);
extern void vgiFenceWait(void *fence);
extern void vgiStateSetSurfaces(VGIState *st, void *fence, VGISurface *draw, VGISurface *read, VGISurface *mask)
    __asm__("FUN_0002a858");
extern void vgiStateRelease(VGIState *st) __asm__("FUN_0002a8ac");
extern int vgiTableFind(VGITable *table, void *h) __asm__("FUN_000379c4");
extern int vgiTableAdd(VGITable *table, void *h) __asm__("FUN_00037a10");
extern int vgiTableRemove(VGITable *table, void *h, int kind) __asm__("FUN_00037a94");
extern void vgiQueueDestroy(VGIQueue *q);
extern int vgiQueueFind(VGIQueue *q, void *h, int kind);
extern int vgiQueueAdd(VGIQueue *q, void *h, int kind);
extern int vgiQueueRemove(VGIQueue *q, void *h, int kind);
extern void vgiQueuePush(VGIQueue *q, void *fence, VGISurface *draw, VGISurface *read, VGISurface *mask);
extern void vgiQueueReplace(VGIQueue *q, VGISurface *to, VGISurface *from);
extern void vgiQueueWaitSurface(VGIQueue *q, VGISurface *s);
extern void vgiQueueWaitObject(VGIQueue *q, VGISurface *s);
extern void vgiPathDataDestroy(void *p);
extern void vgiFreeTagged2(unsigned tag, void *p) __asm__("FUN_00024ee0");
extern void vgiUnk40ec4(void *p);
extern void vgiPathCacheDestroy(VGIPathCache *c);
extern void vgiPaintInit(VGIPaint *p);
extern void vgiPaintCopy(VGIPaint *to, VGIPaint *from);
extern void vgiContextDestroy(VGIContext *ctx);
extern void vgiContextFinish(VGIContext *ctx);
extern int vgiContextSetTarget(VGIContext *ctx, VGIObject *t);
extern int vgiIsImage(VGIContext *ctx, VGHandle h);
extern VGHandle vgiRegisterImage(VGIContext *ctx, void *p);
extern void vgiReleaseImage(VGIContext *ctx, VGHandle h);
extern void vgiReleasePath(VGIContext *ctx, VGPath h);
extern void vgiPathInit(VGIPath *p, int caps);
extern void vgiContextSetSurfaces(VGIContext *ctx, void *a, void *b);
extern void vgiFormatToConfig(const VGIFormat *f, VGIConfig *c);
extern VGIContext *vgiContextCreate(VGIContext *share);
extern int vgiApiTryLock(int a, int b) __asm__("FUN_00024f3e");
extern void vgiApiUnlock(int a, int b) __asm__("FUN_00024f4c");
extern void vgiPendingFlush(void *p);
extern VGIImage *vgiImageCreate(const VGIFormat *f, int w, int h, int stride, char *data);
extern void vgiImageDestroy(VGIImage *img);
extern int vgiUnk371e8(int w);
extern int vgiUnk2c964(void);
extern void *vgiRasterCreate(int w, int h, void *(*realloc)(void *, unsigned));
extern int vgiRasterDestroy(void *r);
extern void *vgiReallocTagged(unsigned tag, void *p, unsigned size) __asm__("FUN_00024de8");

static __inline__ int vgiAddSaturate(int a, int b)
{
    int s = a + b;
    return s >= a ? s : 0x7fffffff;
}

#endif
