#ifndef CG25DRENDERER_H
#define CG25DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CGGRImageInstance.h"

extern const char fileCG25DRenderer[] __asm__("s_09a0c574");


struct SG25DSize {
    int m_width;
    int m_height;
};

struct SG25DPosition {
    int m_x;
    int m_y;
};

struct SG25DUpdateArea {
    SG25DPosition m_position;
    SG25DSize m_size;
};

struct SG25DOffset {
    SG25DOffset() : m_x(0), m_y(0) {}
    SG25DOffset(int x, int y) : m_x(x), m_y(y) {}
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }
    SG25DOffset &operator=(const SG25DOffset &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    SG25DOffset &operator=(const CScreenPoint &point)
    {
        m_x = point.x();
        m_y = point.y();
        return *this;
    }

    int m_x;
    int m_y;
};

struct SG25DInstanceGroup {
    SG25DInstanceGroup() {}
    ~SG25DInstanceGroup() {}

    CGGRImageInstanceGroup *m_group;
    SG25DOffset m_position;
    SG25DOffset m_size;
    int m_priority;
    float m_scale;
    SG25DOffset m_offset;
    int m_36;
};

class CGFaceRenderer;

class CG25DProjection : public CGGlobeProjection {
public:
    CG25DProjection(const SGGlobePoint &size, float scale);
    ~CG25DProjection();
    const double *matrix() const __asm__("FUN_09334d26");
    float distance() const __asm__("FUN_09334eda");
    SGFacePosition eye() const __asm__("FUN_09335e7c");
    SGFacePosition direction() const __asm__("FUN_093358c0");
    const SGGlobePose &pose() const { return m_pose; }

private:
    int m_0[28];
    SGGlobePose m_pose;
    int m_144[33];
};

class CG25DBuffers {
public:
    CG25DBuffers(CGSurfaceQnx *surface, CGGlobeSurfaces *surfaces, CGAGLQnx *graphics);
    ~CG25DBuffers();

    int m_0[2];
    CGGlobeModels *m_models;
    int m_12;
    float m_highlightWidth;
    CHBList<int> m_tiles;
    int m_36[28];
};

typedef CHBList<SG25DInstanceGroup> CG25DInstanceGroups;

template <> CG25DInstanceGroups::CHBList();
template <> CG25DInstanceGroups::~CHBList();
template <> SG25DInstanceGroup &CG25DInstanceGroups::operator[](int index);
template <> void CG25DInstanceGroups::resize(int count, const SG25DInstanceGroup &fill);
template <> CHBList<int>::CHBList();
template <> CHBList<int>::~CHBList();

struct CGTextureTile;
struct CGTileArea;
struct CGTilePoint;

struct CG25DTileList : public CHBList<int> {
    CG25DTileList() { m_default = 0; }
};

struct SG25DNamingState {
    SG25DNamingState();

    unsigned m_changes;
    int m_4;
    int m_hasMissingTiles;
    int m_isRedrawNeeded;
    CGGlobeBufferedRect m_bufferedRect;
};

class CG25DTileCache {
public:
    CG25DTileCache(CGAGLQnx *graphics, CGSurfaceQnx *target, CGSurfaceQnx *surface);
    ~CG25DTileCache();
    void setArea(const SG25DUpdateArea &area) __asm__("FUN_09324304");
    void setArea(const CScreenRect &area) __asm__("FUN_09324304");
    void allocate() __asm__("FUN_0932425c");
    void release() __asm__("FUN_09323cc8");
    int tileSize() const __asm__("FUN_09323a20");
    int borderSize() const __asm__("FUN_093234e8");
    CGTileArea viewArea() const __asm__("FUN_09323a30");
    const CGTextureTile &tile(const CGTilePoint &tile) const __asm__("FUN_093244f0");
    void setTileSize(const CScreenPoint &size) __asm__("FUN_093232cc");
    void invalidate() __asm__("FUN_09323f20");
    int update(CG25DBuffers *buffers, float zoom, const SG25DCorner *corners, const SG25DCorner *textureCorners, const CScreenPoint &position, const CScreenPoint &size, int &tileCount, int isForced, int fontCache, float minimumScale, int flags, int markers, int tileKind) __asm__("FUN_09325128");
    CGSurfaceQnx *surface() const { return m_surface; }

    int m_0[3];
    CGSurfaceQnx *m_surface;
    int m_16[32];
};

struct CG25DFaceRendererPointer {
    CG25DFaceRendererPointer(CGFaceRenderer *renderer) : m_renderer(renderer) {}

    CGFaceRenderer *m_renderer;
};

class CG25DRenderer : public CGGlobeRendererBase {
public:
    CG25DRenderer(CGImageFactory *factory, int kind, CGAGLQnx *graphics, void *images, CGFaceRenderer *faceRenderer, int unknown,
        CGSurfaceQnx *device, CGSurfaceQnx *surface, CGSurfaceQnx *painter, CGSurfaceQnx *listener, const CHBList<int> *configurations,
        CGSurfaceQnx *owner);
    virtual ~CG25DRenderer();
    void clearGroups() __asm__("FUN_09311628");
    void addBitmap(CGImage *image, const CGSurfaceColor &color, const CScreenPoint &position, float rotation, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, int originX, int originY, unsigned width, unsigned height, const CScreenPoint &centre) __asm__("FUN_0930e4e4");
    void toMap(SGGlobePoint &point) const __asm__("FUN_0930d540");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_0930d5a4");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_0930d610");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_0930d6b4");
    void updateArea(const SG25DUpdateArea &area) __asm__("FUN_0930d76c");
    CGGRImageInstanceGroup *beginGroup(int kind) __asm__("FUN_0930c694");
    void endGroup() __asm__("FUN_09311828");
    void drawSky() __asm__("FUN_0930cb14");
    void freeGraphicMemory() __asm__("FUN_0930db10");
    void allocateGraphicMemory() __asm__("FUN_0930dc74");
    void beginDrawing() __asm__("FUN_0930c574");
    void createStencil() __asm__("FUN_0930cda0");
    void beginFog() __asm__("FUN_0930d0a0");
    void setLights() __asm__("FUN_0930cbf4");
    void drawLight() __asm__("FUN_0930d264");
    void visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CGGlobeCamera &camera) const __asm__("FUN_093106b0");
    void renderTextures() __asm__("FUN_093103e4");
    void drawTextures() __asm__("FUN_0930c71c");
    void renderCityModel() __asm__("FUN_0930fbe0");
    void drawTexturedFaces() __asm__("FUN_0931003c");
    int render(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera *camera, int, int isForced, SGGlobeStyles *styles) __asm__("FUN_09311080");
    int setCamera(const CGGlobeCamera *camera) __asm__("FUN_0930e7d4");
    void doNaming(CGGRTile *const *tiles, int count, const CScreenPoint &offset) __asm__("FUN_0930ddc0");
    void drawInstances() __asm__("FUN_0930e688");
    void finishRender() __asm__("FUN_093119a8");
    void cycleFade(int isEnabled) __asm__("FUN_0930c528");

private:
    static int isEmpty(const CScreenSize &size) { return !size.width() || !size.height(); }
    CScreenPoint viewOffset() const { return CScreenPoint((int)m_projection.matrix()[2], (int)m_projection.matrix()[5]); }

    int m_824;
    CGGlobeSurfaces m_surfaces;
    CG25DBuffers m_buffers;
    int m_3496;
    CG25DTileCache m_tiles;
    int m_isTextureUpdated;
    int m_3648;
    CScreenRect m_area;
    int m_3668;
    float m_mapScale;
    int m_fogLevel;
    int m_3680;
    int m_3684;
    float m_3688;
    float m_3692;
    SG25DMatrix m_projectionMatrix;
    SG25DMatrix m_viewMatrix;
    SG25DMatrix m_3824;
    float m_3888;
    SGLightVector m_lightPosition;
    SG25DCorner m_corners[4];
    SG25DCorner m_textureCorners[4];
    CScreenPoint m_texturePosition;
    CScreenPoint m_textureSize;
    CScreenPoint m_3988;
    float m_textureScale;
    float m_skyScale;
    CG25DProjection m_projection;
    SGGlobeLayers m_layers;
    int m_4496[16];
    CScreenPoint m_4560;
    SG25DCorner m_4568;
    int m_isRendering;
    CG25DTileList m_visibleTiles;
    SG25DInstanceGroup m_newGroup;
    CHBList<SG25DInstanceGroup> m_groups;
    int m_isAreaChanged;
    int m_fade;
    int m_isFading;
    int m_4700;
    unsigned m_stencilTexture;
    SG25DNamingState m_naming;
    int m_tileCount;
    CG25DFaceRendererPointer m_faceRenderer;
};

#endif
