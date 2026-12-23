#ifndef CG2DRENDERER_H
#define CG2DRENDERER_H

#pragma interface

#include "CGGlobeRenderer.h"
#include "CGGRImageInstance.h"
#include "CGGRTransform.h"
#include "CGSyncMutex.h"
#include "CHBSortedList.h"

extern const char fileCG2DRenderer[] __asm__("s_09a0ccec");

class CG2DTransform : public CGGRTransform {
public:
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
    ~CG2DBuffer();
    void lock(CGSyncMutex &mutex) __asm__("FUN_093210c0");
    void unlock(CGSyncMutex &mutex) __asm__("FUN_09321118");
    void clear() __asm__("FUN_09321094");
    void release(class CG2DRenderer *renderer) __asm__("FUN_093211e4");
    void beginDrawing(CGSurfaceQnx *surface) __asm__("FUN_09321150");
    void endDrawing(CGSurfaceQnx *surface) __asm__("FUN_09321168");
    void invalidate() __asm__("FUN_09321180");
    void create(class CG2DRenderer *renderer, int isCleared) __asm__("FUN_09321198");

private:
    int m_0[9];
};

class CG2DOverlayImage {
public:
    CG2DOverlayImage(CGImage *image, const CScreenRect &area, const SGGlobePoint &origin, const CGSurfaceColor &color);

private:
    int m_0[8];
};

class CG2DOverlay {
public:
    CG2DOverlay(const SGGlobePosition &position);
    ~CG2DOverlay();
    void add(CG2DOverlayImage *image) __asm__("FUN_09321c28");
    void addShadow(CG2DOverlayImage *image) __asm__("FUN_09321c54");

private:
    int m_0[13];
};

template <> CG2DOverlay *&CHBList<CG2DOverlay *>::operator[](int index);
template <> void CHBList<CG2DOverlay *>::resize(int count, CG2DOverlay *const &fill);
template <> CHBList<CG2DOverlay *>::~CHBList();

class CG2DOverlayList : public CHBList<CG2DOverlay *> {
public:
    ~CG2DOverlayList();
    int insertSorted(CG2DOverlay *const &overlay) __asm__("FUN_0930b7ec");
    int find(CG2DOverlay *const &overlay) const __asm__("FUN_0930a134");
    void remove(int first, int last) __asm__("FUN_0930a198");

private:
    int m_16[2];
};

typedef CHBList<CGGRImageInstanceGroup *> CG2DGroupList;

template <> CG2DGroupList::CHBList();
template <> CG2DGroupList::~CHBList();
template <> CGGRImageInstanceGroup *&CG2DGroupList::operator[](int index);
template <> void CG2DGroupList::resize(int count, CGGRImageInstanceGroup *const &fill);
template <> void CG2DGroupList::insert(int index, int count, CGGRImageInstanceGroup *const *values);
int findGroup(const CG2DGroupList *groups, CGGRImageInstanceGroup *const &group) __asm__("FUN_09307344");

typedef CHBMapEntry<int, CG2DGroupList> CG2DGroupEntry;

template <> CG2DGroupEntry::CHBMapEntry(const int &kind, const CG2DGroupList &groups);
template <> CG2DGroupEntry::~CHBMapEntry();

class CG2DGroupMap {
public:
    ~CG2DGroupMap();
    int count() const { return m_count; }
    CG2DGroupEntry &operator[](int index) __asm__("FUN_0930868c");
    int find(const CG2DGroupEntry &entry) const __asm__("FUN_0930ba84");
    int insertSorted(const CG2DGroupEntry &entry) __asm__("FUN_0930be2c");
    int find(const int &kind) const { return find(CG2DGroupEntry(kind, CG2DGroupList())); }

private:
    int m_count;
    int m_4[9];
};

struct CG2DVertices {
    ~CG2DVertices() { operator delete(m_vertices); }

    void *m_vertices;
    int m_4;
};

struct CG2DScrollState {
    CG2DScrollState() __asm__("FUN_09314c78");

    CScreenRect m_bufferArea;
    CScreenRect m_scrolledArea;
    CScreenPoint m_offset;
};

class CGGRTextureName;

class CG2DRenderer : public CGGlobeRendererBase {
public:
    virtual ~CG2DRenderer();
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
    int isDrawn(CGGRImageInstanceGroup *group) __asm__("FUN_09319de8");
    void addGroup(CGGRImageInstanceGroup *group) __asm__("FUN_0931ab58");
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
    int m_972[2];
    CScreenRect m_validRect;
    CScreenRect m_updateRect;
    CGGlobeSurfaces m_surfaces;
    int m_3532[36];
    CGGlobeTileList m_visibleTiles;
    int m_3692[2];
    CGSurfaceQnx m_surface;
    CGSyncMutex m_tileMutex;
    CG2DGroupMap m_groups;
    CScreenPoint m_scroll;
    CGGlobeProjection *m_projection;
    int m_3912[2];
    int m_hasTiles;
    CGGlobeBufferedRect m_bufferedRect;
    CG2DOverlayList m_overlays;
    CGSyncMutex m_mutex;
    CG2DOverlay *m_overlay;
    CGGRImageInstanceGroup *m_group;
    int m_3980[5];
    CG2DScrollState m_scrollState;
    CG2DVertices m_vertices;
    CG2DBuffer m_buffer;
    int m_groupCount;
};

#endif
