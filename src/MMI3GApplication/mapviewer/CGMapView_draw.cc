/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN15CGMapViewCameraC1ERKS_=0x08d30ae8 _ZN15CMapPerspectiveC1Ev=0x08d314ec __fpscr_values=0x09a61230 _ZN17CGMapObjectHandleC1Ev=0x0925a6d4 _ZN17CGMapObjectHandleD1Ev=0x0925a6fc _ZN7CHBListIiEixEi=0x08113974 _ZN7CHBListI14CGMapRectPointEC1Ei=0x08d13198 _ZN7CHBListI14CGMapRectPointEC1Ev=0x08d12aa8 _ZN7CHBListI14CGMapRectPointED1Ev=0x08d12e04 _ZN7CHBListI14CGMapRectPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI14CGMapRectPointEixEi=0x08d136b0 _ZN7CHBListI10CGMapPointEC1Ei=0x08d36118 _ZN7CHBListI10CGMapPointED1Ev=0x08c89970 _ZN7CHBListI10CGMapPointE6insertEiiPKS0_=0x08d176d8 _ZN7CHBListIdEC1Ev=0x08124b04 _ZN7CHBListIdED1Ev=0x08124b30 _ZN7CHBListIdE6insertEiiPKd=0x08124f24 _ZN7CHBListIdEixEi=0x08d36d88 _ZN7CHBListIfEC1Ev=0x081231d0 _ZN7CHBListIfED1Ev=0x08111b1c _ZN7CHBListIfE6insertEiiPKf=0x08120f3c _ZN14CGMapTileQueryC1ERK7CHBListI14CGMapRectPointES4_jijS1_ii=0x08d357e8 _ZN12CGMapTileSetC1Ev=0x08d151bc _ZN12CGMapTileSetD1Ev=0x08d15180 _ZN14CGMapTileEntryC1ERKiRK7CHBListI14CGMapRectPointE=0x08d149a0 _ZN14CGMapTileEntryD1Ev=0x08d131f8 _ZN14CGMapRenderJobC1EP16CGMapViewSurface=0x09336e90 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGMapView.h"
#include "CHBTrace.h"

double sqrt(double value) __asm__("FUN_08048dcc");
int roundToInt(double value) __asm__("FUN_09259a98");

extern const CHBTraceInfo drawTrace __asm__("d_09d0d318");
extern const char changedFormat[] __asm__("s_09833e28");
extern const char matchedText[] __asm__("s_09833e44");
extern const char givenText[] __asm__("s_09833e58");
extern const char waitFormat[] __asm__("s_09833e6c");
extern const char zoomLevelsFormat[] __asm__("s_09833e84");
extern const char drawnFormat[] __asm__("s_09833eb8");

struct CMapPerspective {
    CMapPerspective();

    float m_angle;
    float m_tilt;
    float m_nearPlane;
    float m_farPlane;
    float m_range;
    float m_scale;
};

template <> int &CHBList<int>::operator[](int index);
template <> CHBList<CGMapRectPoint>::CHBList(int capacity);
template <> CHBList<CGMapRectPoint>::CHBList();
template <> CHBList<CGMapRectPoint>::~CHBList();
template <> CGMapRectPoint &CHBList<CGMapRectPoint>::operator[](int index);
template <> void CHBList<CGMapRectPoint>::insert(int index, int count, const CGMapRectPoint *points);
template <> CHBList<CGMapPoint>::CHBList(int capacity);
template <> CHBList<CGMapPoint>::~CHBList();
template <> void CHBList<CGMapPoint>::insert(int index, int count, const CGMapPoint *points);
template <> CHBList<double>::CHBList();
template <> CHBList<double>::~CHBList();
template <> double &CHBList<double>::operator[](int index);
template <> void CHBList<double>::insert(int index, int count, const double *values);
template <> CHBList<float>::CHBList();
template <> CHBList<float>::~CHBList();
template <> void CHBList<float>::insert(int index, int count, const float *values);

template <class T> static inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

static inline const CGMapRectPoint &positionOf(const CGMapVisibleTile &tile)
{
    return reinterpret_cast<const CGMapRectPoint &>(tile);
}

static inline CGMapRectPoint toPoint(const CGMapPosition &position)
{
    return CGMapRectPoint(int(position.m_x), int(position.m_y));
}

struct CGMapCornerPosition : CGMapPosition {
    CGMapCornerPosition(double x, double y) : CGMapPosition(x, y) {}
    ~CGMapCornerPosition() {}
};

class CGMapTileQuery;

class CGMapNameSource {
public:
    void setDistances(const CHBList<double> &scales, const CHBList<double> &distances, const CHBList<float> &tilts) __asm__("FUN_0925ecf4");
    void request(const CGMapTileQuery &query) __asm__("FUN_0925d0bc");
};

static inline CGMapNameSource &nameSourceOf(CGMapCarTracker *tracker)
{
    return reinterpret_cast<CGMapNameSource &>(const_cast<CGMapSelectionNames &>(tracker->names()));
}

class CGMapViewHooks {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3(); virtual void reserved4();
    virtual void drawn(const CGMapViewWindow &window, const CGMapRequestToken &token);
    virtual void reserved6(); virtual void reserved7(); virtual void reserved8(); virtual void reserved9(); virtual void reserved10();
    virtual void reserved11(); virtual void reserved12(); virtual void reserved13(); virtual void reserved14(); virtual void reserved15();
    virtual void reserved16(); virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22();
    virtual void prepareDrawing();
    virtual void stylesPrepared();
};

class CGMapTileQuery {
public:
    CGMapTileQuery(const CHBList<CGMapRectPoint> &tiles, const CHBList<CGMapRectPoint> &corners, unsigned scale, int area, unsigned distance, CGMapRectPoint center, int isJobPending, int motion);

private:
    CHBList<CGMapRectPoint> m_tiles;
    CHBList<CGMapRectPoint> m_corners;
    int m_data[7];
};

struct CGMapTileEntry {
    CGMapTileEntry(const int &level, const CHBList<CGMapRectPoint> &positions);
    ~CGMapTileEntry();

    int m_level;
    CHBList<CGMapRectPoint> m_positions;
};

class CGMapTileSet {
public:
    CGMapTileSet();
    ~CGMapTileSet();
    int indexOf(const CGMapTileEntry &entry) const __asm__("FUN_08d18774");
    int find(const int &level) const { return indexOf(CGMapTileEntry(level, CHBList<CGMapRectPoint>())); }
    CGMapTileEntry &at(int index) __asm__("FUN_08d14610");

private:
    int m_data[11];
};

struct CGMapScaleLevel {
    float m_scale;
    int m_level;
};

class CGMapScaleLevelTable {
public:
    int count() const { return m_count; }
    const CGMapScaleLevel &at(int index) const __asm__("FUN_08d37a70");

private:
    int m_count;
};

static inline const CGMapScaleLevelTable &scaleLevelsOf(const CGMapStyleSet &styles)
{
    return *reinterpret_cast<const CGMapScaleLevelTable *>(reinterpret_cast<const char *>(&styles) + 2156);
}

void collectTiles(const CGMapVisibleTileList &visible, CGMapTileSet &tiles, const CGMapScaleLevelTable &levels) __asm__("FUN_09257488");

class CGMapTileListener {
public:
    void tilesChanged(const CGMapTileSet &tiles) __asm__("FUN_08d19ae0");
    void centerChanged(const CGMapRectPoint &center) __asm__("FUN_08d12ac8");
};

class CGMapAreaListener {
public:
    void tilesChanged(const CHBList<CGMapPoint> &tiles, unsigned char level) __asm__("FUN_093478ec");
};

class CGMapRenderer {
public:
    int state() const __asm__("FUN_0933ee94");
};

class CGMapDrawSurface {
public:
    void draw(const CGMapProjection &projection, const CGMapVisibleTileList &tiles, int area, const CGCarPosition &car, CGMapTileListener *tileListener, CGMapAreaListener *areaListener, int level, int direction, int drawnTiles, int isContentChanged, int zoomState, int changes, int isFollowing, const CGMapPosition &centerOffset, int isPrimaryRouteVisible, int motion) __asm__("FUN_09339394");
    void setCarPoint(const CGMapRectPoint &point) __asm__("FUN_09336d72");
    void setSelectionChanged(int isChanged) __asm__("FUN_09336d96");
    void clearPois() __asm__("FUN_09336dc8");
    void setPois(int pois) __asm__("FUN_09336daa");

    char m_reserved[304];
    CGMapRenderer *m_renderer;
    char m_reservedBounds[460 - 308];
    int m_bounds[15];
    int m_isJobPending;
    char m_reservedNames[624 - 524];
    int m_nameCount;
    int m_names[1];
};

class CGMapNameReader {
public:
    int readNames(int *names) const __asm__("FUN_0933ed70");
    void readBounds(int *bounds) const __asm__("FUN_0933ee0c");
};

class CGMapStylePreparation {
public:
    void selectKind(int kind, int style) __asm__("FUN_0926c998");
    void prepare(int area, int kind, int style, int isTrafficVisible, int state, int kinds) __asm__("FUN_0926d794");
};

struct CGMapSelectionState {
    CGMapSelectionState &operator=(const CGMapSelectionState &other)
    {
        if (this != &other) {
            m_items = other.m_items;
            m_state = other.m_state;
        }
        return *this;
    }

    struct Items {
        Items &operator=(const Items &other) __asm__("FUN_08d38fc0");

        int m_data[7];
    };

    Items m_items;
    int m_state;
};

struct CGCarDirection {
    int m_reserved;
    int m_direction;
};

class CGMapRenderJob {
public:
    CGMapRenderJob(CGMapViewSurface *surface);

private:
    int m_data[15];
};

void CGMapView::draw()
{
    CHBTrace trace(&drawTrace);
    if (trace.isEnabled(64))
        trace.debug(changedFormat, changesText().c_str());
    if (m_isSuspended)
        hbAssertFailed(247, mapViewFile);
    m_isSuspended = 1;
    if (m_drawing.m_isDrawing)
        hbAssertFailed(250, mapViewFile);
    m_drawing.m_isDrawing = 1;
    if (!m_drawing.isSet(CGMapDrawing::Enabled))
        hbAssertFailed(254, mapViewFile);
    if (m_isInterrupted) {
        m_drawing.m_changes |= ChangedContent;
        m_isCurrent = 1;
    }
    int kindState = reinterpret_cast<CHBList<int> &>(m_kindStates)[m_options.m_quality];
    m_options.m_reservedState = updateZoomState(m_options.m_quality, kindState);
    reinterpret_cast<CGMapStylePreparation &>(m_styles).selectKind(m_options.m_quality, m_options.m_style);
    int isMatched = 0;
    if (m_targetState.m_isSet) {
        CGMapObjectHandle object;
        short index = -1;
        CGMapRectPoint position;
        if (findObject(reinterpret_cast<const CGMapTileKey &>(m_targetState.m_tile), m_targetState.m_route, toPoint(m_targetState.m_position), object, index, position)) {
            CGMapViewCamera camera(m_camera.camera());
            camera.setCenter(position);
            m_camera.moveTo(camera, m_drawing.isSet(CGMapDrawing::Enabled) ^ 1, 0);
            isMatched = 1;
        }
    }
    trace.info(isMatched ? matchedText : givenText);
    CGMapViewHooks *hooks = reinterpret_cast<CGMapViewHooks *>(this);
    hooks->prepareDrawing();
    reinterpret_cast<CGMapStylePreparation &>(m_styles).prepare(m_visibleArea, m_options.m_quality, m_options.m_style, m_options.m_isTrafficVisible, reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->m_renderer->state(), 1 << m_options.m_quality);
    hooks->stylesPrepared();
    if (m_carTracker && m_drawing.m_changes & ~0x180) {
        if (m_visibleTiles.count() != 4) {
            hbAssertFailed(313, mapViewFile);
        } else {
            CHBList<CGMapRectPoint> tiles(4);
            CHBList<CGMapRectPoint> corners(4);
            append(tiles, positionOf(m_visibleTiles[0]));
            append(tiles, positionOf(m_visibleTiles[1]));
            append(tiles, positionOf(m_visibleTiles[2]));
            append(tiles, positionOf(m_visibleTiles[3]));
            unsigned distance = 0;
            if (!m_isJobPending) {
                if (m_options.m_quality == 0) {
                    CGMapCornerPosition positions[4] = {
                        CGMapCornerPosition(0, 0),
                        CGMapCornerPosition(m_projection.viewport().extent().x(), 0),
                        CGMapCornerPosition(m_projection.viewport().extent().x(), m_projection.viewport().extent().y()),
                        CGMapCornerPosition(0, m_projection.viewport().extent().y())
                    };
                    for (unsigned i = 0; i < 4; i++) {
                        m_projection.toVisible(positions[i]);
                        append(corners, toPoint(positions[i]));
                    }
                } else {
                    distance = (unsigned)m_projection.distance();
                    append(corners, positionOf(m_visibleTiles[0]));
                    append(corners, positionOf(m_visibleTiles[1]));
                    append(corners, positionOf(m_visibleTiles[2]));
                    append(corners, positionOf(m_visibleTiles[3]));
                }
            }
            float scale = m_projection.camera().m_scale;
            if (zoomLevels().count() && zoomLevels()[0] > 0 && scale > 1) {
                if (!m_hasDistances) {
                    if (perspectiveDistance(zoomLevels()[0]) == 0) {
                        if (!m_hasDefaultDistances) {
                            CHBList<double> distances;
                            CMapPerspective perspective;
                            CHBList<float> tilts;
                            for (int i = 0; i < zoomLevels().count(); i++) {
                                append(tilts, 0.0f);
                                append(distances, zoomLevels()[i]);
                            }
                            nameSourceOf(m_carTracker).setDistances(zoomLevels(), distances, tilts);
                            m_hasDefaultDistances = 1;
                        }
                    } else {
                        CHBList<double> distances;
                        CMapPerspective perspective;
                        CHBList<float> tilts;
                        for (int i = 0; i < zoomLevels().count(); i++) {
                            if (m_styles.findPerspective((unsigned)zoomLevels()[i], perspective))
                                append(tilts, perspective.m_tilt);
                            else
                                append(tilts, 0.0f);
                            append(distances, (double)perspectiveDistance(zoomLevels()[i]));
                        }
                        nameSourceOf(m_carTracker).setDistances(zoomLevels(), distances, tilts);
                        m_hasDistances = 1;
                    }
                }
                m_drawnMotion = m_isUserMotion;
                trace.info(waitFormat, m_drawnMotion);
                CGMapRectPoint center;
                center.setX(int(m_camera.current().center().m_x));
                center.setY(int(m_camera.current().center().m_y));
                CGMapTileQuery query(tiles, corners, (unsigned)scale, m_visibleArea, distance, center, m_isJobPending, m_drawnMotion);
                nameSourceOf(m_carTracker).request(query);
            } else {
                hbAssertFailed(359, mapViewFile);
                trace.error(zoomLevelsFormat, zoomLevels().count(), zoomLevels().count() ? zoomLevels()[0] : -1.0, scale);
            }
        }
    }
    m_isUserMotion = 0;
    if (m_tileListener) {
        CGMapTileSet tiles;
        const CGMapScaleLevelTable &levels = scaleLevelsOf(m_styles);
        collectTiles(m_visibleTiles, tiles, levels);
        for (int i = 0; i < levels.count(); i++) {
            int index = tiles.find(levels.at(i).m_level);
            if (index >= 0) {
                CHBList<CGMapRectPoint> &positions = tiles.at(index).m_positions;
                for (int j = 0; j < positions.count(); j++)
                    positions[j] = CGMapRectPoint(int(positions[j].m_x * 1250.0 / 9.0), int(positions[j].m_y * 90.0));
            }
        }
        m_tileListener->tilesChanged(tiles);
        m_tileListener->centerChanged(CGMapRectPoint(roundToInt(m_projection.camera().center().m_x * 1250.0 / 9.0), roundToInt(m_projection.camera().center().m_y * 90.0)));
    }
    unsigned char level = 0;
    if (m_areaListener) {
        CHBList<CGMapPoint> tiles(m_visibleTiles.count());
        for (int i = 0; i < m_visibleTiles.count(); i++) {
            const CGMapVisibleTile &tile = m_visibleTiles[i];
            append(tiles, CGMapPoint(int(tile.m_x * 1250.0 / 9.0), int(tile.m_y * 90.0)));
        }
        const double *matrix = m_projection.matrix();
        double width = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]) * 1250.0 / 9.0 / 10000000.0 * 3600.0;
        double limit = 1296000.0;
        level = 31;
        while (level > 0 && width < limit) {
            level--;
            limit *= 0.5;
        }
        level++;
        m_areaListener->tilesChanged(tiles, level);
    }
    m_drawTimer.stop();
    if (m_window.m_surface && m_carTracker) {
        if (m_carPosition) {
            int changes = takeChanges();
            int direction = m_viewMode.m_mode != 2 ? reinterpret_cast<CGCarDirection *>(m_carPosition)->m_direction : 1;
            reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->draw(m_projection, m_visibleTiles, m_visibleArea, m_window.m_carPosition, m_tileListener, m_areaListener, level, direction, m_drawnTiles, m_drawing.isChanged(ChangedContent), m_options.m_reservedState, changes, m_viewMode.m_mode == 3 || m_viewMode.m_mode == 5, m_centerOffset, m_isPrimaryRouteVisible, m_drawnMotion);
            if (m_viewMode.m_mode == 1 && !m_camera.isAnimating())
                reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->setCarPoint(toPoint(m_projection.carOffset()));
            reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->m_isJobPending = m_isJobPending;
        }
        CGMapDrawSurface *surface = reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface);
        surface->m_nameCount = reinterpret_cast<CGMapNameReader *>(m_carTracker)->readNames(surface->m_names);
        reinterpret_cast<CGMapNameReader *>(m_carTracker)->readBounds(reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->m_bounds);
        updateTrailMarkers();
        reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->setSelectionChanged(m_isSelectionChanged);
        if (m_isSelectionChanged) {
            reinterpret_cast<CGMapSelectionState &>(m_drawnSelection) = reinterpret_cast<CGMapSelectionState &>(m_selection);
            m_isSelectionChanged = 0;
        }
    }
    if (m_window.m_surface) {
        reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->clearPois();
        if (m_hasSelectedPois) {
            reinterpret_cast<CGMapDrawSurface *>(m_window.m_surface)->setPois(m_selectedPois);
            clearSelectedPois();
        }
        m_changedRoute = m_visibleRoute;
        if (m_job)
            hbAssertFailed(582, mapViewFile);
        m_job = reinterpret_cast<CGMapDrawJob *>(new CGMapRenderJob(m_window.m_surface));
    }
    m_window.m_isReady = 0;
    m_drawing.m_drawnChanges = m_drawing.m_changes;
    trace.info(drawnFormat, m_drawing.m_drawnChanges);
    m_drawing.m_changes = 0;
    if (m_viewMode.m_token.value() == CGMapRequestToken::None)
        m_scrolling.releaseWindow(m_window);
    else
        hooks->drawn(m_window, m_viewMode.m_token);
    m_isSuspended = 0;
}
