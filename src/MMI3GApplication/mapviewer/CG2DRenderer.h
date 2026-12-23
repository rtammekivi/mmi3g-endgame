#ifndef CG2DRENDERER_H
#define CG2DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CGGRImageInstance.h"
#include "CGSyncMutex.h"

extern const char fileCG2DRenderer[] __asm__("s_09a0ccec");

class CG2DTransform {
public:
    void apply(SGGlobePosition &position) const __asm__("FUN_08d5999c");
    double x() const { return m_values[2]; }
    double y() const { return m_values[5]; }

private:
    double m_values[6];
};

struct SG2DSharedTiles {
    int m_0[254];
    int m_count;
};

class CG2DBuffer {
public:
    ~CG2DBuffer();
    void beginDrawing(CGSurfaceQnx *surface) __asm__("FUN_09321150");
    void endDrawing(CGSurfaceQnx *surface) __asm__("FUN_09321168");
    void invalidate() __asm__("FUN_09321180");
    void create(class CG2DRenderer *renderer, int isCleared) __asm__("FUN_09321198");

private:
    int m_0[9];
};

class CG2DOverlay {
public:
    CG2DOverlay(const SGGlobePosition &position);
    ~CG2DOverlay();

private:
    int m_0[13];
};

class CG2DOverlayList {
public:
    ~CG2DOverlayList();
    int find(CG2DOverlay *const &overlay) const __asm__("FUN_0930a134");
    void remove(int first, int last) __asm__("FUN_0930a198");

private:
    int m_0[6];
};

struct CG2DTileCache {
    ~CG2DTileCache();

    int m_0[12];
    CGGlobeProjection *m_projection;
    int m_52[2];
    int m_hasTiles;
};

struct CG2DVertices {
    ~CG2DVertices() { operator delete(m_vertices); }

    int m_0;
    void *m_vertices;
    int m_8;
};

class CGGRTextureName;

class CG2DRenderer : public CGGlobeRendererBase {
public:
    virtual ~CG2DRenderer();
    CG2DOverlay *createOverlay(int x, int y) __asm__("FUN_09313ab4");
    void releaseOverlay(CG2DOverlay *overlay) __asm__("FUN_0931741c");
    void releaseTexture(CGGRTextureName *texture) __asm__("FUN_09312f34");
    void beginDrawing(int isReset) __asm__("FUN_09312ff8");
    enum { SurfaceChange = 1, StyleChange, TileChange = 2068 };

    void fromMap(SGGlobePoint &point) const __asm__("FUN_09313c88");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_09313be4");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_09313b48");
    void toView(SGGlobePoint &point) const __asm__("FUN_0931320c");
    CScreenRect visibleArea() const __asm__("FUN_09313eb8");
    CGGRImageInstanceGroup *beginGroup(int kind) __asm__("FUN_09312b48");
    void endGroup() __asm__("FUN_0931310c");
    void drawGroup(CGGRImageInstanceGroup *group, const CScreenRect &area) __asm__("FUN_09312e70");
    void drawGroupShadows(CGGRImageInstanceGroup *group, const CScreenRect &area) __asm__("FUN_09312ed0");
    void createSurface() __asm__("FUN_09312cb8");
    int invalidate(unsigned changes) __asm__("FUN_09313270");

private:
    CScreenPoint viewOffset() const { return CScreenPoint((int)m_view.x(), (int)m_view.y()); }

    int m_824[13];
    CG2DTransform m_view;
    CG2DTransform m_inverse;
    int m_972[10];
    CGGlobeSurfaces m_surfaces;
    int m_3532[36];
    CGGlobeTileList m_visibleTiles;
    int m_3692[2];
    CGSurfaceQnx m_surface;
    CGSyncMutex m_tileMutex;
    CG2DTileCache m_tiles;
    CGGlobeBufferedRect m_bufferedRect;
    CG2DOverlayList m_overlays;
    CGSyncMutex m_mutex;
    CG2DOverlay *m_overlay;
    CGGRImageInstanceGroup *m_group;
    int m_3980[14];
    CG2DVertices m_vertices;
    CG2DBuffer m_buffer;
    int m_groupCount;
};

#endif
