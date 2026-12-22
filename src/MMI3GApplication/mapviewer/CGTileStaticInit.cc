/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

class CGTileSource {
public:
    virtual ~CGTileSource();
    virtual void addReference();
    virtual bool isShared();
    virtual void release();

    void construct() __asm__("FUN_09262a18");
    void destroy() __asm__("FUN_09262a3c");
};

class CGTileSourceRef {
public:
    CGTileSourceRef(CGTileSource *source) : m_source(source) { m_source->addReference(); }
    ~CGTileSourceRef()
    {
        if (m_source)
            m_source->release();
    }

    CGTileSource *m_source;
};

struct CGTileBounds {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct CGTilePosition {
    int m_x;
    int m_y;
};

CGTileBounds emptyBounds() __asm__("FUN_09262fb8");

class CGTileLoader {
public:
    void construct() __asm__("FUN_0926283c");
    void destroy() __asm__("FUN_09262860");
};

class CGTileDecoder {
public:
    void construct() __asm__("FUN_092628ac");
    void destroy() __asm__("FUN_092628d0");
};

class CGTileOptions {
public:
    void construct() __asm__("FUN_09263adc");
};

class CGTileCache {
public:
    void construct(const CGTileOptions &options) __asm__("FUN_092675c0");
    void destroy() __asm__("FUN_09267588");
};

class CGTileLayer {
public:
    void construct(CGTileLoader *loader, const CGTilePosition &position, const CGTileBounds &bounds, const CGTileSourceRef &source, CGTileCache *cache, CGTileDecoder *decoder) __asm__("FUN_09262fe8");
    void destroy() __asm__("FUN_09262d08");
};

class CGTileList {
public:
    void construct() __asm__("FUN_09262cee");
    void destroy() __asm__("FUN_092633e0");
};

extern CGTileLoader tileLoader __asm__("d_09d83970");
extern CGTileDecoder tileDecoder __asm__("d_09d8396c");
extern CGTileSource tileSource __asm__("d_09d83968");
extern CGTileOptions tileOptions __asm__("d_09d83908");
extern CGTileCache tileCache __asm__("d_09d838e8");
extern CGTileLayer tileLayer __asm__("d_09d838a0");
extern CGTileList tileList __asm__("d_09d83890");
extern const CGTilePosition invalidTilePosition __asm__("d_099f916c");
extern const CHBTraceInfo traceCGTileConstructor __asm__("d_09d839a8");
extern const char textCGTileConstructor[] __asm__("s_099f94bc");
extern const CHBTraceInfo traceCGTileDestructor __asm__("d_09d8399c");
extern const char textCGTileDestructor[] __asm__("s_099f94e8");
extern const CHBTraceInfo traceCGTileRemoveReference __asm__("d_09d83990");
extern const char textCGTileRemoveReference[] __asm__("s_099f9514");
extern const CHBTraceInfo traceCGTileRemoveExtReference __asm__("d_09d83984");
extern const char textCGTileRemoveExtReference[] __asm__("s_099f9544");
extern const CHBTraceInfo traceCGTileIsOutdated __asm__("d_09d83978");
extern const char textCGTileIsOutdated[] __asm__("s_099f9578");

void staticInitCGTile(int initialize, int priority) __asm__("FUN_09263408");

void staticInitCGTile(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGTileConstructor, textCGTileConstructor);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGTileDestructor, textCGTileDestructor);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGTileRemoveReference, textCGTileRemoveReference);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGTileRemoveExtReference, textCGTileRemoveExtReference);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceCGTileIsOutdated, textCGTileIsOutdated);
    if (int now = priority == 0xffff && initialize == 1)
        tileLoader.construct();
    if (int now = priority == 0xffff && initialize == 1)
        tileDecoder.construct();
    if (int now = priority == 0xffff && initialize == 1)
        tileSource.construct();
    if (int now = priority == 0xffff && initialize == 1)
        tileOptions.construct();
    if (int now = priority == 0xffff && initialize == 1)
        tileCache.construct(tileOptions);
    if (int now = priority == 0xffff && initialize == 1)
        tileLayer.construct(&tileLoader, invalidTilePosition, emptyBounds(), CGTileSourceRef(&tileSource), &tileCache, &tileDecoder);
    if (int now = priority == 0xffff && initialize == 1)
        tileList.construct();
    if (int now = priority == 0xffff && initialize == 0)
        tileList.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        tileLayer.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        tileCache.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        tileSource.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        tileDecoder.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        tileLoader.destroy();
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGTileIsOutdated);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGTileRemoveExtReference);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGTileRemoveReference);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGTileDestructor);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceCGTileConstructor);
}
