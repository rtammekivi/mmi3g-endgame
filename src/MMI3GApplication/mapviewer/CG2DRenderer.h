#ifndef CG2DRENDERER_H
#define CG2DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CG2DOverlay.h"
#include "CGGRTransform.h"
#include "CGSyncMutex.h"

extern const char fileCG2DRenderer[] __asm__("s_09a0ccec");

class CG2DTransform : public CGGRTransform {
public:
    CG2DTransform();
    CG2DTransform &operator=(const CGGRTransform &other)
    {
        CGGRTransform::operator=(other);
        return *this;
    }
    void apply(SGGlobePosition &position) const __asm__("FUN_08d5999c");
    double x() const { return m_values[0][2]; }
    double y() const { return m_values[1][2]; }
};

extern const char textMap[] __asm__("d_09a0cd00");
extern const CScreenRect nullRect __asm__("d_09d0f298");

struct SG2DSharedTiles {
    int m_0[254];
    int m_count;
};

class CG2DBuffer {
public:
    CG2DBuffer(void *mutex);
    ~CG2DBuffer();
    void lock(CGSyncMutex &mutex) __asm__("FUN_093210c0");
    void unlock(CGSyncMutex &mutex) __asm__("FUN_09321118");
    void clear() __asm__("FUN_09321094");
    void release(class CG2DRenderer *renderer) __asm__("FUN_093211e4");
    void beginDrawing(CGSurfaceQnx *surface) __asm__("FUN_09321150");
    void endDrawing(CGSurfaceQnx *surface) __asm__("FUN_09321168");
    void invalidate() __asm__("FUN_09321180");
    void create(class CG2DRenderer *renderer, int isCleared) __asm__("FUN_09321198");
    void reset(class CG2DRenderer *renderer, const class CG2DTransform &view, int isReset) __asm__("FUN_0932127c");
    void scroll(class CG2DRenderer *renderer, const CScreenPoint &offset) __asm__("FUN_093216f0");
    void update(class CG2DRenderer *renderer, const class CG2DTileList &tiles, const CScreenRect &area, const CScreenRect &shown,
        const struct SGGRRenderOptions &options) __asm__("FUN_09321738");

private:
    void *m_mutex;
};

struct CG2DNamingTiles : CGGlobeBuffer {
    CG2DNamingTiles(int size);
};

struct SG2DBounds {
    SG2DBounds();
    int hasExtent() const { return m_from.x() < m_to.x() || m_from.y() < m_to.y(); }
    SGGRPosition corner(unsigned corner) const __asm__("FUN_092cfd8c");
    void clear() __asm__("FUN_092d3674");

    SGGRPosition m_from;
    SGGRPosition m_to;
};

struct CG2DScrollState {
    CG2DScrollState() __asm__("FUN_09314c78");

    CScreenRect m_bufferArea;
    CScreenRect m_scrolledArea;
    CScreenPoint m_offset;
};

class CGGRTextureName;

struct CG3DRectangle;
class CG3DRectangleSet;
class CGGRTileList;
class CGGRCancelFlag;
struct SGGRRenderOptions;
template <class T> class CHBList;

class CG2DRenderer : public CGGlobeRendererBase {
public:
    CG2DRenderer(CGImageFactory *factory, void *bufferMutex, CGAGLQnx *graphics, void *images, int bufferWidth, int margin, int bufferKind, int unknown,
        CGSurfaceQnx *device, CGSurfaceQnx *painter, CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner, int isBuffered,
        float tileScale);
    virtual ~CG2DRenderer();
    virtual void renderGroupShadows(CGGRImageInstanceGroup *group, const CScreenRect &area);
    CG2DOverlay *createOverlay(int x, int y) __asm__("FUN_09313ab4");
    void releaseOverlay(CG2DOverlay *overlay) __asm__("FUN_0931741c");
    void releaseTexture(CGGRTextureName *texture) __asm__("FUN_09312f34");
    void beginDrawing(int isReset) __asm__("FUN_09312ff8");
    void sleep() __asm__("FUN_09313cec");
    void addOverlayImage(CGImage *image, const CGSurfaceColor &color, int x, int y, int originX, int originY, int width, int height, int isImage) __asm__("FUN_0931498c");
    void addRectangle(const CGSurfaceColor &color, const CScreenRect &area, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, const CGSurfaceColor &borderColor) __asm__("FUN_09314a84");
    void addBitmap(CGImage *image, const CGSurfaceColor &color, const CScreenPoint &position, float rotation, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, int originX, int originY, int width, int height, const CScreenPoint &centre) __asm__("FUN_09314b50");
    void setView(const CGGRTransform &view, int isMoved) __asm__("FUN_09314cd0");
    void clearGroups() __asm__("FUN_09319c58");
    void endOverlay() __asm__("FUN_09319d40");
    void removeGroup(CGGRImageInstanceGroup *group) __asm__("FUN_09319e8c");
    void render(const CScreenRect &area) __asm__("FUN_093165d0");
    int isDrawn(CGGRImageInstanceGroup *group) __asm__("FUN_09319de8");
    void addGroup(CGGRImageInstanceGroup *group) __asm__("FUN_0931ab58");
    enum { Covered = 1 };
    enum { SurfaceChange = 1, StyleChange, TileChange = 2068 };

    void copyBufferToScreen(const CG2DTransform &view) __asm__("FUN_09313f14");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_09313c88");
    void unitsToMap(SGGlobePoint &point) const __asm__("FUN_09313be4");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_09313b48");
    void toView(SGGlobePoint &point) const __asm__("FUN_0931320c");
    void computeExtension(const CGGlobeCamera &camera, CScreenPoint &low, CScreenPoint &high, int mode) __asm__("FUN_09314ed8");
    void visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CGGlobeCamera &camera, int mode) __asm__("FUN_09317594");
    CScreenRect visibleArea() const __asm__("FUN_09313eb8");
    CGGRImageInstanceGroup *beginGroup(int kind) __asm__("FUN_09312b48");
    void endGroup() __asm__("FUN_0931310c");
    void drawGroup(CGGRImageInstanceGroup *group, const CScreenRect &area) __asm__("FUN_09312e70");
    void drawGroupShadows(CGGRImageInstanceGroup *group, const CScreenRect &area) __asm__("FUN_09312ed0");
    void createSurface() __asm__("FUN_09312cb8");
    void render(const CGGRTileList &tiles, const CScreenRect &area, const CGGRCancelFlag &cancelFlag, SGGRRenderOptions &options, CHBList<CG3DRectangle> &plain, CHBList<CG3DRectangle> &shadowed) __asm__("FUN_0931aa40");
    void renderTiles(const CGGRTileList &tiles, CG3DRectangleSet &plain, CG3DRectangleSet &shadowed, const CScreenRect &area, const CGGRCancelFlag &cancelFlag, SGGRRenderOptions &options) __asm__("FUN_0931a3f0");
    void renderGroups(const CScreenRect &area, const CGGRCancelFlag &cancelFlag);
    void renderGroupsWithoutRedraw(const CG3DRectangleSet &areas, const CHBList<CGGRImageInstanceGroup *> &groups);
    int renderOverlapped(CGGRImageInstanceGroup *group, int kind, const CScreenRect &area, CG3DRectangleSet &areas);
    void prepareNamingTiles(const CGGRTileList &tiles, const CScreenRect &area, int &visibleCount);
    void doNaming(const CGGRTileList &tiles, SGGRRenderOptions &options, const CScreenRect &area) __asm__("FUN_09316e78");
    unsigned checkCoverage(const SGPolygonTile *const *tiles, unsigned count) __asm__("FUN_093147e8");
    void includeTile(CGGRTile *tile, CG3DRectangle &area) const;
    void newTilesArea(CG3DRectangle &readyArea, CG3DRectangle &area, unsigned &changes) __asm__("FUN_09318244");
    int invalidate(unsigned changes) __asm__("FUN_09313270");
    int renderHighlight() __asm__("FUN_093133b0");
    void finishRender() __asm__("FUN_093141d8");
    int render(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera &camera, unsigned changes, int isForced, SGGlobeStyles *styles) __asm__("FUN_09319364");
    void renderChanges() __asm__("FUN_093187d8");

private:
    void renderWithBuffer(const CG2DTransform &view, unsigned changes);
    void recreateBuffer();
    void collectTiles();
    void updateValidRect(const CG2DTransform &view);
    void resetBuffer(const CG2DTransform &view);
    void resetBufferMainPart();
    void clearValidBufferRect();
    void checkNewTiles();
    void updateRenderingNaming(const CScreenRect &area, const CScreenRect &shown, const SGGRRenderOptions &options);
    void handleSurfaceSize();
    void activateSurface();
    void clipGroups();
    CScreenRect bufferedArea(const CG2DTransform &view, const CScreenPoint &low, const CScreenPoint &high) const;
    CScreenPoint viewOffset() const { return CScreenPoint((int)m_view.x(), (int)m_view.y()); }

public:
    int m_bufferWidth;
    CG2DTransform m_target;
    CG2DTransform m_view;
    CG2DTransform m_inverse;
    CScreenPoint m_972;
    CScreenRect m_validRect;
    CScreenRect m_updateRect;
    CGGlobeSurfaces m_surfaces;
    int m_3532;
    int m_3536;
    CG2DTransform m_3540;
    CG2DTransform m_3588;
    int m_3636;
    CScreenPoint m_3640;
    int m_3648;
    int m_halfWidth;
    CScreenPoint m_3656;
    CScreenPoint m_3664;
    int m_margin;
    CGGlobeTileList m_visibleTiles;
    CScreenPoint m_3692;
    CGSurfaceQnx m_surface;
    CGSyncMutex m_tileMutex;
    CG2DGroupMap m_groups;
    CScreenPoint m_scroll;
    const CGGRCancelFlag *m_cancelFlag;
    int m_3912;
    int m_isBuffered;
    int m_hasTiles;
    CGGlobeBufferedRect m_bufferedRect;
    CG2DOverlayList m_overlays;
    CGSyncMutex m_mutex;
    CG2DOverlay *m_overlay;
    CGGRImageInstanceGroup *m_group;
    SG2DBounds m_drawnBounds;
    int m_3996;
    CG2DScrollState m_scrollState;
    CG2DNamingTiles m_namingTiles;
    int m_areVerticesEmpty;
    CG2DBuffer m_buffer;
    int m_4052;
    int m_4056;
    int m_bufferKind;
    SGGlobeVector m_offset;
    float m_scale;
    float m_tileScale;
    unsigned m_coverage;
    int m_groupCount;
    CScreenPoint m_4088;
};

#endif
