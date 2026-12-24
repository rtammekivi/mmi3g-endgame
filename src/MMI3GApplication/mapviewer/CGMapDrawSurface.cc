/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN16CGMapDrawSurfaceC1ERK15CGMapProjectionRK20CGMapVisibleTileListiP13CGMapRendereriRK13CGCarPositionP17CGMapTileListenerP17CGMapAreaListeneriiiiiiiiiRK13CGMapPositioni=0x093396b8 _ZN18CGProjectionCameraC1ERKS_=0x08d30ae8 _ZN20CGProjectionViewportC1ERKS_=0x08121ba0 _ZN20CGMapVisibleTileListC1ERKS_=0x093392c0 _ZN16CGDrawObjectListC1Ev=0x092d2da8 _ZN17CGDrawSegmentListC1Ei=0x09338b68 _ZN20CGDrawTileObjectListC1Ev=0x09338bd0 _ZN15CGDrawPlaceListC1Ei=0x092818ac _ZN16CGDrawTargetListC1Ei=0x09281754 _ZN14CGDrawPoiStateC1Ev=0x080d2cc8 _ZN17CGDrawTilePointerC1Ev=0x0925a5d0 */
#define CGMAPPOSITION_MEMBER_COPY
#include "CGMapProjection.h"
#include "CGCarPosition.h"

class CGMapRenderer;
class CGMapTileListener;
class CGMapAreaListener;

struct CGMapVisibleTileList {
    CGMapVisibleTileList(const CGMapVisibleTileList &other);
    CGMapVisibleTileList &operator=(const CGMapVisibleTileList &other) __asm__("FUN_09339354");

    int m_values[6];
};

struct CGDrawSegmentList {
    CGDrawSegmentList(int count);

    int m_values[6];
};

struct CGDrawTileObjectList {
    CGDrawTileObjectList();

    int m_values[6];
};

struct CGDrawPlaceList {
    CGDrawPlaceList(int count);

    int m_values[8];
};

struct CGDrawObjectList {
    CGDrawObjectList();

    int m_values[4];
};

struct CGDrawTargetList {
    CGDrawTargetList(int count);

    int m_values[8];
};

struct CGDrawPoiState {
    CGDrawPoiState();

    int m_values[8];
};

struct CGDrawTilePointer {
    CGDrawTilePointer();

    void *m_content;
};

struct CGDrawMotion {
    CGDrawMotion() : m_point(0), m_distance(0), m_kind(0), m_first(0), m_last(0) {}

    int m_point;
    int m_distance;
    int m_kind;
    int m_first;
    int m_last;
};

class CGMapDrawSurface {
public:
    CGMapDrawSurface(const CGMapProjection &projection, const CGMapVisibleTileList &tiles, int area,
                     CGMapRenderer *renderer, int pool, const CGCarPosition &car, CGMapTileListener *tileListener,
                     CGMapAreaListener *areaListener, int direction, int drawnTiles, int names, int labels, int routes,
                     int styles, int frames, int contentKind, int zoomKind, const CGMapPosition &centerOffset, int display);
    void draw(const CGMapProjection &projection, const CGMapVisibleTileList &tiles, int area, const CGCarPosition &car,
              CGMapTileListener *tileListener, CGMapAreaListener *areaListener, int level, int direction,
              int drawnTiles, int isContentChanged, int zoomState, int changes, int isFollowing,
              const CGMapPosition &centerOffset, int isPrimaryRouteVisible, int motion) __asm__("FUN_09339394");

private:
    CGMapProjection m_projection;
    CGMapVisibleTileList m_tiles;
    int m_area;
    CGMapRenderer *m_renderer;
    int m_pool;
    CGCarPosition m_car;
    CGMapTileListener *m_tileListener;
    CGMapAreaListener *m_areaListener;
    int m_level;
    int m_direction;
    int m_drawnTiles;
    int m_names;
    int m_labels;
    int m_routes;
    int m_styles;
    int m_frames;
    int m_isContentChanged;
    CGDrawSegmentList m_segments;
    CGDrawTileObjectList m_tileObjects;
    CGDrawPlaceList m_places;
    int m_firstJob;
    int m_isJobPending;
    int m_contentKind;
    int m_zoomState;
    int m_changes;
    CGProjectionSize m_shift;
    int m_isFollowing;
    CGMapPosition m_centerOffset;
    CGProjectionSize m_offset;
    int m_isFinished;
    int m_isPrimaryRouteVisible;
    int m_isSelectionChanged;
    int m_display;
    CGDrawObjectList m_objects;
    int m_counts[5];
    int m_nameCount;
    CGDrawTargetList m_targets;
    CGDrawPoiState m_pois;
    CGDrawTilePointer m_carTile;
    short m_carElement;
    CGDrawMotion m_motion;
};

CGMapDrawSurface::CGMapDrawSurface(const CGMapProjection &projection, const CGMapVisibleTileList &tiles, const int area,
                                   CGMapRenderer *const renderer, const int pool, const CGCarPosition &car,
                                   CGMapTileListener *tileListener, CGMapAreaListener *areaListener, int direction,
                                   int drawnTiles, const int names, const int labels, const int routes, const int styles, const int frames,
                                   const int contentKind, const int zoomKind, const CGMapPosition &centerOffset, const int display)
    : m_projection(projection), m_tiles(tiles), m_area(area), m_renderer(renderer), m_pool(pool), m_car(car),
      m_tileListener(tileListener), m_areaListener(areaListener), m_level(0), m_direction(direction),
      m_drawnTiles(drawnTiles), m_names(names), m_labels(labels), m_routes(routes), m_styles(styles),
      m_frames(frames), m_isContentChanged(0), m_segments(0), m_places(0), m_firstJob(0), m_isJobPending(0),
      m_contentKind(contentKind), m_zoomState(0), m_changes(0), m_isFollowing(zoomKind), m_centerOffset(centerOffset),
      m_isFinished(0), m_isPrimaryRouteVisible(0), m_isSelectionChanged(0), m_display(display), m_nameCount(0),
      m_targets(4), m_carElement(-1)
{
    for (unsigned i = 0; i < 5; ++i)
        m_counts[i] = 0;
}

void CGMapDrawSurface::draw(const CGMapProjection &projection, const CGMapVisibleTileList &tiles, int area,
                            const CGCarPosition &car, CGMapTileListener *tileListener,
                            CGMapAreaListener *areaListener, int level, int direction, int drawnTiles,
                            int isContentChanged, int zoomState, int changes, int isFollowing,
                            const CGMapPosition &centerOffset, int isPrimaryRouteVisible, int motion)
{
    m_projection = projection;
    m_tiles = tiles;
    m_area = area;
    m_car = car;
    m_tileListener = tileListener;
    m_areaListener = areaListener;
    m_level = level;
    m_direction = direction;
    m_drawnTiles = drawnTiles;
    m_isContentChanged = isContentChanged;
    m_zoomState = zoomState;
    m_changes = changes;
    m_isFollowing = isFollowing;
    m_centerOffset = centerOffset;
    m_isFinished = 0;
    m_isPrimaryRouteVisible = isPrimaryRouteVisible;
    m_motion.m_kind = motion;
}
