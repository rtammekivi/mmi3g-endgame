#ifndef CGGRTILERENDERER_H
#define CGGRTILERENDERER_H

#pragma interface

#include "CGGRTransform.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGRTileRenderer[] __asm__("s_09a06910");

class CGGRDrawContext;
class CGGRGraphics;
class CGGRStopFlag;
class CGMapRenderTarget;
struct SGGRJobContext;
class CGGRTileOverlay;
class CGGRTileSource;
class CGGRTextureImage;

inline int minimum(int a, int b)
{
    if (a >= b)
        a = b;
    return a;
}

inline int maximum(int a, int b)
{
    if (a <= b)
        a = b;
    return a;
}

struct SGGRLevelRange {
    SGGRLevelRange() __asm__("FUN_092b2040");
    void unite(const SGGRLevelRange &other)
    {
        m_minimum = minimum(m_minimum, other.m_minimum);
        m_maximum = maximum(m_maximum, other.m_maximum);
    }

    int m_minimum;
    int m_maximum;
};

class CGGRTileJob {
public:
    CGGRTileJob *next() const __asm__("FUN_092f306c");
    unsigned priority() const __asm__("FUN_092f30e8");
    virtual ~CGGRTileJob();
};

class CGGRLayerJob {
public:
    CGGRLayerJob *next() const __asm__("FUN_092f3108");
    virtual ~CGGRLayerJob();
    virtual const SGGRLevelRange &range() const;
    virtual int draw(CGGRDrawContext *context);
};

class CGGRTileJobPointer {
public:
    CGGRTileJobPointer(CGGRTileJob *job = 0) : m_job(job) {}
    operator CGGRTileJob *() const { return m_job; }
    CGGRTileJob *operator->() const { return m_job; }

private:
    CGGRTileJob *m_job;
};

inline int isEarlier(const CGGRTileJobPointer &job, const CGGRTileJobPointer &other)
{
    if (!job || !other) {
        hbAssertFailed(52, fileCGGRTileRenderer);
        return 0;
    }
    return job->priority() < other->priority();
}

class CGGRTileJobHeap {
public:
    CGGRTileJobHeap() __asm__("FUN_092b205c");
    void reset(int capacity) __asm__("FUN_092b2380");
    int isEmpty() const __asm__("FUN_092b2204");
    CGGRTileJob *top() const __asm__("FUN_092b2218");
    int parentOf(int index) const __asm__("FUN_092b2b54");
    int firstChildOf(int index) const __asm__("FUN_092b303c");
    int earlierChildOf(int index) const __asm__("FUN_092b3050");
    void set(CGGRTileJobPointer job, int index) __asm__("FUN_092b2b7a");
    void push(CGGRTileJobPointer job) __asm__("FUN_092b2b90");
    void pop() __asm__("FUN_092b30d4");

private:
    CGGRTileJobPointer *m_data;
    int m_count;
    int m_capacity;
};

class CGGRTile {
public:
    void prepare(SGGRJobContext *context, CGGRTileSource *source) __asm__("FUN_092d1880");
    void loadBuffers(SGGRJobContext *context) __asm__("FUN_092cf858");
    void updateLevel(SGGRJobContext &context) __asm__("FUN_092d0eb8");

    int m_0[5];
    CGGRTransform m_transform;
    int m_68;
    SGGRPosition m_from;
    SGGRPosition m_to;
    CGGRTileJob *m_changedJobs;
    int m_92[3];
    CGGRTileJob *m_jobs;
    int m_108[39];
    int m_isEmpty;
    int m_268[15];
    int m_isChanged;
};

template <class T> class CGGRList {
public:
    CGGRList() {}
    CGGRList(int growth);
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    T **m_data;
    T *m_default;
};

class CGGRTileJobList : public CGGRList<CGGRTileJob> {
public:
    CGGRTileJobList() __asm__("FUN_092b21ec");
    ~CGGRTileJobList() __asm__("FUN_092b23e4");
    CGGRTileJob *&operator[](int index) __asm__("FUN_092b2b20");
};

class CGGRTileList : public CGGRList<CGGRTile> {
public:
    CGGRTileList() : CGGRList<CGGRTile>(1) { m_default = 0; }
    CGGRTile *&operator[](int index) const __asm__("FUN_0805f3e4");
    void clear() { resize(0, 0); }
    void append(CGGRTile *tile) { insert(m_count, 1, &tile); }

private:
    void resize(int count, CGGRTile *const &tile) __asm__("FUN_080774b0");
    void insert(int index, int count, CGGRTile *const *tiles) __asm__("FUN_0805f480");
};

class CGGRLineRenderer {
public:
    CGGRLineRenderer();

private:
    int m_0[583];
};

class CGGRTextureImage {
public:
    CGGRTextureImage(int isRepeated, int isFiltered, int isOwner) __asm__("FUN_092cf0a0");
    void load(int width, int height, const void *pixels, int internalFormat, int format, int type) __asm__("FUN_092cf16c");

private:
    int m_0[8];
};

class CGGRTileRenderer {
public:
    CGGRTileRenderer();
    CGGRTextureImage *noTexture() __asm__("FUN_092b2174");
    void drawLayers(CGGRDrawContext *context) __asm__("FUN_092b22a8");
    void drawJobs(CGGRTileJob *job) __asm__("FUN_092b2c4c");
    void drawJob(CGGRTileJob *job) __asm__("FUN_092b224c");
    void collectJobs() __asm__("FUN_092b2cd8");
    void collectJobs(CGGRTileJobList &jobs) __asm__("FUN_092b2d5c");
    void draw(CGGRDrawContext *context, CGGRTileOverlay *overlay, int isMarked, CGGRTileSource *source)
        __asm__("FUN_092b32bc");
    void drawOverlay(CGGRDrawContext *context, CGGRTileSource *source, CGGRTileOverlay *overlay, unsigned char isMarked, CGGRTileJobList *jobs)
        __asm__("FUN_092b2e2c");
    void drawNextJobs() __asm__("FUN_092b3190");
    void drawTiles(const CGGRTransform &transform, CGGRTileSource *source, CGMapRenderTarget *target, float scale, const CGGRStopFlag *isStopped, CGGRGraphics *graphics, int flags, int kind, int level, int width, float longest, CGGRTileOverlay *overlay, unsigned char isMarked, int features)
        __asm__("FUN_092b33a4");
    SGGRJobContext createContext(const CGGRTransform &transform, CGGRTileSource *source, CGMapRenderTarget *target, float scale, const CGGRStopFlag *isStopped, CGGRGraphics *graphics, int flags, int kind, int level, int width, float longest, int features)
        __asm__("FUN_092b29e0");
    void setScale(const CGGRTransform &transform, CGMapRenderTarget *target) __asm__("FUN_092b26bc");
    void setTiles(const CGGRTileList &tiles) __asm__("FUN_092b35e0");
    void finish(CGGRDrawContext *context) __asm__("FUN_092b324c");

private:
    float m_scale;
    CGGRTileList m_tiles;
    CGGRTransform m_view;
    CGGRTransform m_screen;
    CGGRTransform m_projection;
    CGGRLineRenderer m_lineRenderer;
    CGGRTextureImage *m_noTexture;
    CGGRTileJobHeap m_jobs;
    CGGRLayerJob *m_firstLayer;
    CGGRLayerJob *m_lastLayer;
};

class CGGRDrawContext {
public:
    int m_0[76];
    int m_level;
};

#endif
