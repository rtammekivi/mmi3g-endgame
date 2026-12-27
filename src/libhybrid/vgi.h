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
    int filterFlags;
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


extern const signed char vgiConfigs[20][12] __attribute__((visibility("hidden")));
extern const VGIFormat vgiFormats[] __attribute__((visibility("hidden")));
#define VGI_FORMAT_RGBA8888 0

typedef struct VGIColor16 {
    unsigned short c[4];
} VGIColor16;

extern VGIContext *vgiGetContext(unsigned api);
extern void vgiLock(unsigned api);
extern void vgiUnlock(unsigned api);
extern void vgiSetError(VGIContext *ctx, int error);
extern int vgiIsAligned(const void *p, int align);
extern int vgiIsPath(VGIContext *ctx, VGPath path);
extern int vgiIsPaint(VGIContext *ctx, VGPaint paint);
extern VGIPath *vgiPathObject(VGPath path);
struct VGILenCache;
extern int vgiPathLength(VGIPath *p, struct VGILenCache *cache, int start, int n, float *length);
extern int vgiPointAlongPath(VGIPath *p, void *cache, int start, int n, float distance, float *point,
    float *tangent);
extern int vgiPathBounds(VGIPath *p, float *minX, float *minY, float *maxX, float *maxY);
extern void *vgiPaintCreate(void);
extern void vgiPaintDestroy(void *p);
extern VGPaint vgiRegisterPaint(VGIContext *ctx, void *p);
extern void vgiReleasePaint(VGIContext *ctx, VGPaint paint);
extern void vgiClearPaints(VGIContext *ctx, int modes);
extern void vgiSetFillPaint(VGIContext *ctx, VGPaint paint);
extern void vgiSetStrokePaint(VGIContext *ctx, VGPaint paint);
extern VGIPaint *vgiPaintObject(VGPaint paint);
extern void vgiPaintChanged(VGIContext *ctx, VGIPaint *p);
extern void vgiColorSet(unsigned short *c, unsigned rgba, const VGIFormat *f);
extern float vgiByteToFloat(unsigned char b);
extern void vgiPaintUsed(VGIContext *ctx, VGIPaint *p);
extern unsigned vgiColorPack(const unsigned short *c, const VGIFormat *f);
extern int vgiFtoi(int bits);
extern int vgiFormatEqual(const VGIFormat *a, const VGIFormat *b);
extern void vgiColorUnpremultiply(unsigned short *c);
extern VGIColor16 vgiColorLerp(const unsigned short *a, const unsigned short *b, unsigned short t);
extern void vgiColorPremultiply(unsigned short *c);
extern void vgiColorConvert(unsigned short *c, int flags);
extern unsigned short vgiLinearToGamma(unsigned short x);
extern unsigned short vgiGammaToLinear(unsigned short x);
extern void vgiImageRelease(VGITableNode *image, int how);
extern VGIImageRef *vgiPaintImage(void *p);
extern int vgiQueuePop(VGIQueue *q, int wait);
extern unsigned vgiTableHash(unsigned h);
extern void vgiTableDestroy(VGITable *table, int kind);
extern void vgiFontDestroy(void *font);
extern void vgiFreeTagged(unsigned tag, void *p);
extern void *vgiAllocTagged(unsigned tag, int size);
extern void *vgiTableCreate(void);
extern void *vgiFontCreate(void);
extern void vgiFenceWait(void *fence);
extern void vgiStateSetSurfaces(VGIState *st, void *fence, VGISurface *draw, VGISurface *read, VGISurface *mask);
extern void vgiStateRelease(VGIState *st);
extern int vgiTableFind(VGITable *table, void *h);
extern int vgiTableAdd(VGITable *table, void *h);
extern int vgiTableRemove(VGITable *table, void *h, int kind);
extern void vgiQueueDestroy(VGIQueue *q);
extern int vgiQueueFind(VGIQueue *q, void *h, int kind);
extern int vgiQueueAdd(VGIQueue *q, void *h, int kind);
extern int vgiQueueRemove(VGIQueue *q, void *h, int kind);
extern void vgiQueuePush(VGIQueue *q, void *fence, VGISurface *draw, VGISurface *read, VGISurface *mask);
extern void vgiQueueReplace(VGIQueue *q, VGISurface *to, VGISurface *from);
extern void vgiQueueWaitSurface(VGIQueue *q, VGISurface *s);
extern void vgiQueueWaitObject(VGIQueue *q, VGISurface *s);
extern void vgiPathDataDestroy(void *p);
extern void vgiFreeTagged2(unsigned tag, void *p);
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
extern int vgiApiTryLock(int a, int b);
extern void vgiApiUnlock(int a, int b);
extern void vgiPendingFlush(void *p);
extern VGIImage *vgiImageCreate(const VGIFormat *f, int w, int h, int stride, char *data);
extern void vgiImageDestroy(VGIImage *img);
extern int vgiUnk371e8(int w);
extern int vgiUnk2c964(void);
extern void *vgiRasterCreate(int w, int h, void *(*realloc)(void *, unsigned));
extern int vgiRasterDestroy(void *r);
extern void *vgiReallocTagged(unsigned tag, void *p, unsigned size);

static __inline__ int vgiAddSaturate(int a, int b)
{
    int s = a + b;
    return s >= a ? s : 0x7fffffff;
}

#endif
