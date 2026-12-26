#ifndef CGMAPVIEW_H
#define CGMAPVIEW_H
#pragma interface

#include "CHBJobThread.h"
#include "CGCarPosition.h"
#include "CGMapRect.h"
#include "CGMapRestriction.h"
#include "CGMap2DCtrl.h"

int pthread_mutex_lock(int *mutex);
int pthread_mutex_unlock(int *mutex);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mapViewFile[] __asm__("s_09833bcc");

class CGMapViewSurface;
class CGMapShapeListener;
class CGMapDrawContext;

struct CGMapNameItem {
    int m_x;
    int m_y;
    unsigned short m_id;
    unsigned short m_iconId;
    int m_state;
    int m_isHighlighted;
};

class CGMapPoiLayer {
public:
    int select(int id) __asm__("FUN_09285c8c");
    int hide(const int &id, int count) __asm__("FUN_09285854");
    int setObjectStates(const CHBList<CGMapObjectState> &states) __asm__("FUN_09284414");
    void setVisible(int kind, int isVisible) { m_isVisible[kind] = isVisible; }
    int setFlagsVisible(int isVisible) 
    {
        int categories = m_filter.m_categories;
        if (isVisible)
            categories |= Flags;
        else
            categories &= ~Flags;
        return m_filter.setCategories(categories);
    }

private:
    enum { Flags = 8 };

    struct CGMapPoiFilter {
        int setCategories(int categories)
        {
            int isChanged = categories != m_categories;
            m_categories = categories;
            return isChanged;
        }

        int m_reserved[7];
        int m_categories;
    };

    char m_reserved[15700];
    int m_isVisible[10];
    CGMapPoiFilter m_filter;
    int m_tail;
};

class CGMapMarkerLayer {
public:
    int clearFlags() __asm__("FUN_0928d98c");
    int clearRoutes() __asm__("FUN_0928d9e8");
    int clearTraffic() __asm__("FUN_0928da50");
    int clearAll() __asm__("FUN_0928dadc");
    int setPriority(int priority, int id) __asm__("FUN_092868d0");
    int setStyle(int style, int id) __asm__("FUN_09286988");
    int setVisible(int id, int isVisible) __asm__("FUN_09286a5c");
    void setMode(int mode) __asm__("FUN_0928679c");
    void setPosition(const int &id, int position, int scale) __asm__("FUN_0928ea04");
    void remove(const int &id) __asm__("FUN_0928fb50");
    void insert(const int &id, int request, int type) __asm__("FUN_0928fba0");
    int highlight(int id, int state, void *selection) __asm__("FUN_0928fd08");
    void setDensity(int density) { m_density.set(density); }
    int setFlagsVisible(int isVisible)
    {
        int isChanged = m_areFlagsVisible != isVisible;
        m_areFlagsVisible = isVisible;
        return isChanged;
    }
    void setKindVisible(int kind, int isVisible)
    {
        m_isKindVisible[kind] = isVisible;
        m_isAnyKindVisible = m_isKindVisible[2] || m_isKindVisible[3] || m_isKindVisible[4] || m_isKindVisible[5] || m_isKindVisible[7];
    }
    int insertText(int surface, int higherId, int lowerId, CGMapPoint position, unsigned short category, int width, int height, int style, unsigned short rotation, int isVisible) __asm__("FUN_0928d3dc");
    void insertArea(void *texts, CGMapShapeListener &listener, const CGMapDrawContext &context, int request, const CGMapRectPoint &position, const CGMapPoint &size, CGMapViewSurface *surface, int color, int style) __asm__("FUN_0928f8dc");
    void insertCircle(void *texts, CGMapShapeListener &listener, const CGMapDrawContext &context, int request, const CGMapRectPoint &position, const CGMapRectPoint &center, int diameter, CGMapViewSurface *surface, int color, int style) __asm__("FUN_0928ec50");
    int showArea(void *texts, CGMapViewSurface *surface, const CGMapPoint &position, int size, int flags) __asm__("FUN_0928ce90");

    struct CGMapMarkerDensity {
        void set(int density)
        {
            bool isChanged = density != m_density;
            if (isChanged) {
                m_density = density;
                m_isChanged = 1;
            }
        }

        int m_reserved[2];
        int m_isChanged;
        int m_density;
    };

    char m_reserved[1276];
    CGMapMarkerDensity m_density;
    char m_reservedVisible[1460 - 1292];
    int m_isKindVisible[8];
    int m_isAnyKindVisible;
    char m_reservedTexts[1588 - 1496];
    int m_areFlagsVisible;
    char m_reservedFlags[1616 - 1592];
    void *m_texts;
    char m_tail[24];
};

class CGMapScene {
public:
    enum { TownKind, CityKind, StreetKind, AreaKind, BorderKind, RiverKind, SymbolKind = 7 };

    int setFlagsVisible(int isVisible)
    {
        int isChanged = m_markers.setFlagsVisible(isVisible);
        isChanged |= m_pois.setFlagsVisible(isVisible);
        return isChanged != 0;
    }
    CGMapPoiLayer &pois() { return m_pois; }
    void lockScene() { pthread_mutex_lock(m_mutex); }
    void unlockScene() { pthread_mutex_unlock(m_mutex); }
    int hidePois(const int &id, int count) { return m_pois.hide(id, count); }
    void setDensity(int density) { m_markers.setDensity(density); }
    int insertText(int surface, int higherId, int lowerId, CGMapPoint position, int category, int width, int height, int style, unsigned short rotation)
    {
        int isChanged = 0;
        lockScene();
        if (m_markers.m_texts)
            isChanged = m_markers.insertText(surface, higherId, lowerId, position, category, width, height, style, rotation, 1);
        unlockScene();
        return isChanged;
    }
    int showArea(CGMapViewSurface *surface, const CGMapPoint &position, int size, int flags)
    {
        int isChanged = 0;
        lockScene();
        if (m_markers.m_texts)
            isChanged = m_markers.showArea(m_markers.m_texts, surface, position, size, flags);
        unlockScene();
        return isChanged;
    }
    void setMarkerMode(int mode)
    {
        lockScene();
        m_markers.setMode(mode);
        unlockScene();
    }
    void insertCircle(CGMapShapeListener &listener, const CGMapDrawContext &context, int request, const CGMapRectPoint &position, const CGMapRectPoint &center, int diameter, CGMapViewSurface *surface, int color, int style);
    void insertArea(CGMapShapeListener &listener, const CGMapDrawContext &context, int request, const CGMapRectPoint &position, const CGMapPoint &size, CGMapViewSurface *surface, int color, int style);
    int setMarkerVisible(int id, int isVisible)
    {
        lockScene();
        int isChanged = m_markers.setVisible(id, isVisible);
        unlockScene();
        return isChanged;
    }
    void setObjectStates(const CHBList<CGMapObjectState> &states)
    {
        lockScene();
        m_pois.setObjectStates(states);
        unlockScene();
    }
    void setKindVisible(int kind, int isVisible)
    {
        lockScene();
        m_markers.setKindVisible(kind, isVisible);
        m_pois.setVisible(kind, isVisible);
        unlockScene();
    }
    void setPosition(const int &id, int position, int scale)
    {
        lockScene();
        m_markers.setPosition(id, position, scale);
        unlockScene();
    }

    char m_reserved[18608];
    CGMapPoiLayer m_pois;
    CGMapMarkerLayer m_markers;
    int m_mutex[2];
};

struct CGMapViewCamera {
    CGMapPosition m_center;
    CGMapPoint m_offset;
    unsigned short m_rotation;
    float m_scale;

    CGMapViewCamera();
    CGMapViewCamera(const CGMapViewCamera &other);
    CGMapViewCamera &operator=(const CGMapViewCamera &other) __asm__("FUN_08d30b2a");
    void setCenter(const CGMapPosition &center) __asm__("FUN_08d30bc0");
    void setCenter(const CGMapRectPoint &center) __asm__("FUN_08d30c50");
    const CGMapPosition &center() const __asm__("FUN_08d30c80");
    const CGMapRectPoint &offset() const __asm__("FUN_08d30c90");
};

class CGMapTimer {
public:
    int isRunning() const { return m_isRunning != 0; }
    void stop() __asm__("FUN_08094a38");

private:
    int m_reserved[3];
    int m_isRunning;
};

class CGMapCameraControl {
public:
    void moveTo(const CGMapViewCamera &camera, int isAnimated, int isFinal) __asm__("FUN_0935c8a0");
    void setProfile(int profile)
    {
        m_isAnimating = 0;
        if (m_timer.isRunning())
            m_timer.stop();
        m_profile = profile;
        update(0, 1);
    }
    const CGMapViewCamera &camera() const { return m_camera; }
    const CGMapViewCamera &current() const { return m_current; }
    int isAnimating() const { return m_isAnimating; }

private:
    void update(int isAnimated, int isFinal) __asm__("FUN_0935c650");

    char m_reserved[44];
    int m_profile;
    int m_reservedCurrent;
    CGMapViewCamera m_current;
    CGMapViewCamera m_camera;
    char m_reservedAnimation[8];
    int m_isAnimating;
    CGMapTimer m_timer;
};

class CMapPerspective;

class CHBMemoryStream;

class CMapPerspectiveTable {
public:
    void add(int scale, const CMapPerspective &perspective) __asm__("FUN_08d12790");
    const CMapPerspective &find(unsigned scale) const __asm__("FUN_08d122c0");
    void write(CHBMemoryStream &stream) const __asm__("FUN_08d12338");
    void read(CHBMemoryStream &stream) __asm__("FUN_08d12800");
};

class CGMapProjection {
public:
    void setCamera(const int &mode, const CGMapViewCamera &camera, int flags) __asm__("FUN_09335cf4");
    const CGMapPoint &size() const __asm__("FUN_09335896");
    const CGMapPoint &offset() const __asm__("FUN_093358aa");
    void setArea(const CGMapPoint &size, const CGMapPoint &offset) __asm__("FUN_0933586c");
    void setViewport(const CGMapArea &viewport) __asm__("FUN_093357d0");
    void setPerspective(const CMapPerspective &perspective) __asm__("FUN_09334e20");
    float distance() const __asm__("FUN_09334eda");
    float range() const __asm__("FUN_09335c38");
    float farPlane() const __asm__("FUN_09335018");
    float nearPlane() const __asm__("FUN_09334ec8");
    float angle() const __asm__("FUN_09334eea");
    float toPixels(float scale) const __asm__("FUN_0933502c");
    void toVisible(CGMapPosition &position) const __asm__("FUN_093359cc");
    void toMap(CGMapPosition &position, int isExact) const __asm__("FUN_093359e4");
    void updateLongitudeScale(int latitude) __asm__("FUN_09335ca0");
    double pixelSize() const __asm__("FUN_0933575c");
    const double *matrix() const __asm__("FUN_09334d38");
    const double *translationMatrix() const __asm__("FUN_09334d26");
    void setCenter(const CGMapPosition &center) __asm__("FUN_09335680");
    void setScale(float scale) __asm__("FUN_09335698");
    void setRotation(short rotation) __asm__("FUN_093356e0");
    void update() __asm__("FUN_0933508c");
    CGMapPosition translation() const
    {
        const double *matrix = translationMatrix();
        return CGMapPosition(matrix[2], matrix[5]);
    }
    const CGMapPosition &carOffset() const { return m_carOffset; }
    void setCarOffset(const CGMapPosition &offset) { m_carOffset = offset; }
    const CGMapArea &viewport() const { return m_viewport; }
    int hasViewport() const { return m_viewport.extent().x() && m_viewport.extent().y(); }
    const CGMapViewCamera &camera() const { return m_camera; }

private:
    char m_reserved[112];
    CGMapViewCamera m_camera;
    char m_reservedViewport[16];
    CGMapArea m_viewport;
    char m_reservedMatrix[244 - 176];
    CGMapPosition m_carOffset;
    char m_data[272 - 260];
};

struct CGMapSurfaceSettings {
    int m_reserved[8];
    int m_scale;
};

class CGMapRenderDevice;
class CGMapShapeListener;
class CGMapDrawContext;

class CGMapObjectHandle {
public:
    CGMapObjectHandle();
    ~CGMapObjectHandle();
    CGMapObjectHandle &operator=(const CGMapObjectHandle &other) __asm__("FUN_0925a66c");

private:
    void *m_object;
};

struct CGMapNearbyObject {
    CGMapNearbyObject() : m_index(-1) {}

    CGMapObjectHandle m_object;
    short m_index;
    CGMapRectPoint m_position;
};

class CGMapStyleLoader {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3();
    virtual int isLoaded();
};

class CGMapSurfaceStyles {
public:
    CGMapStyleLoader *loader() { return findLoader(m_loaders, 0); }

private:
    static CGMapStyleLoader *findLoader(char *loaders, int index) __asm__("FUN_09268ed0");

    char m_reserved[1348];
    char m_loaders[4];
};

struct CGMapTrailMarker {
    enum { First, Middle, Last };

    CGMapTrailMarker();
    CGMapTrailMarker(int x, int y, int type);

    int m_x;
    int m_y;
    int m_type;
};

class CGMapViewSurface {
public:
    CGMapSurfaceStyles *styles() const { return m_styles; }
    CHBList<CGMapTrailMarker> &trailMarkers() { return *reinterpret_cast<CHBList<CGMapTrailMarker> *>(m_trailMarkers); }
    int scale() const { return m_settings->m_scale; }

    int id() const { return m_id; }
    const CGMapRenderDevice &device() const { return *reinterpret_cast<const CGMapRenderDevice *>(m_id); }
    CGMapScene *scene() const { return m_scene; }
    void setCarObject(const CGMapObjectHandle &object) { m_carObject.m_object = object; }
    void setCarObjectIndex(short index) { m_carObject.m_index = index; }
    void setCarObjectPosition(const CGMapRectPoint &position)  { m_carObject.m_position = position; }

private:
    char m_reserved[412];
    int m_id;
    int m_reservedSettings;
    CGMapSurfaceStyles *m_styles;
    const CGMapSurfaceSettings *m_settings;
    CGMapScene *m_scene;
    int m_reservedMarkers;
    int m_trailMarkers[6];
    char m_reservedObject[692 - 460];
    CGMapNearbyObject m_carObject;
};

class CGMapViewWindow {
public:
    int isValid() const __asm__("FUN_080d2bde");
    int isReady() const { return m_isReady; }

    int m_isValid;
    CGMapViewSurface *m_surface;
    int m_isReady;
    unsigned short m_width;
    unsigned short m_height;
    CGCarPosition m_carPosition;
};

struct CGMapCarShift {
    float m_x;
    float m_y;
};

struct CGMapViewOptions {
    int zoomState() const { return m_zoomState; }
    const int &stateReference() const { return m_zoomState; }
    void setZoomState(int state) { m_zoomState = state; }

    int m_zoomState;
    int m_zoomMode;
    int m_style;
    int m_quality;
    int m_theme;
    int m_reservedState;
    int m_isTrafficVisible;
    CGMapCarShift m_carShift;
    unsigned m_enabled;
};

class CGMapProjection;
class CGMapVisibleTileList;
class CGMapRouteList;

class CGMapViewClient {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3();
    virtual void reserved4(); virtual void reserved5(); virtual void reserved6(); virtual void reserved7();
    virtual void reserved8(); virtual void reserved9(); virtual void reserved10(); virtual void reserved11();
    virtual void reserved12(); virtual void reserved13(); virtual void reserved14(); virtual void reserved15();
    virtual void reserved16(); virtual void reserved17(); virtual void reserved18(); virtual void reserved19();
    virtual void reserved20(); virtual void reserved21(); virtual void reserved22(); virtual void reserved23();
    virtual void reserved24(); virtual void reserved25(); virtual void reserved26(); virtual void reserved27();
    virtual void reserved28(); virtual void reserved29(); virtual void reserved30(); virtual void reserved31();
    virtual void reserved32(); virtual void reserved33(); virtual void reserved34(); virtual void reserved35();
    virtual void reserved36(); virtual void reserved37(); virtual void reserved38(); virtual void reserved39();
    virtual void reserved40(); virtual void reserved41(); virtual void reserved42(); virtual void reserved43();
    virtual void reserved44(); virtual void reserved45(); virtual void reserved46();
    virtual void visibleTilesChanged(const CGMapVisibleTileList &tiles, const void *area, const CGMapProjection &projection, float density, unsigned changes);
    virtual void reserved48(); virtual void zoomStateChanged(const int &state); virtual void reserved50(); virtual void reserved51();
    virtual void reserved52(); virtual void reserved53(); virtual void reserved54(); virtual void reserved55();
    virtual void reserved56(); virtual void reserved57(); virtual void reserved58(); virtual void reserved59();
    virtual void reserved60(); virtual void reserved61();
    virtual void setMarkerMode(int mode);
    virtual void reserved63(); virtual void reserved64(); virtual void zoomModeChanged(const int &mode); virtual void mapHidden();
    virtual int cancel(int changes);
    virtual void reserved68(); virtual void reserved69(); virtual void reserved70(); virtual void reserved71(); virtual void reserved72();
    virtual float perspectiveDistance(float scale);

    int m_reserved[5];
    int m_isEnabled;
    int m_isLongitudeScaleFixed;
};

struct CMapPerspective;
class CGMapSegmentList;

class CGMapView;
class CGMapScrollControl;

struct CGMapResponse {
    CGMapResponse();
    CGMapResponse(int client, int type);

    int m_client;
    int m_type;
};

class CGMapResponseReceiver {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual int client();
    virtual void select(int client);
    virtual void drawn();
    virtual void cancelled();
    virtual void dragged();
    virtual void failed();
};

class CGMapResponseContainer {
public:
    void stop(int type) __asm__("FUN_08d21be8");
    void flush() __asm__("FUN_08d21a4c");

private:
    static void deliver(const CGMapResponse &response, CGMapResponseReceiver *receiver) __asm__("FUN_08d2178c");

    CGMapResponseReceiver *m_receiver;
    CHBList<CGMapResponse> m_responses;
};

class CGMapSelectionListener {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3();
    virtual void reserved4(); virtual void reserved5(); virtual void reserved6(); virtual void reserved7();
    virtual void visibleRouteChanged(const CGMapRouteList &route);
    virtual void selectionChanged(const CGMapSegmentList &selection);
};

struct CGMapShape;

class CGMapWindowProxy {
public:
    void showWindow(const CGMapViewWindow &window) __asm__("FUN_080d1b8c");
    void setViewport(const CGMapViewWindow &window, const CGMapArea &viewport) __asm__("FUN_080d1ae4");
    int releaseWindow(CGMapScrollControl *client, const CGMapViewWindow &window) __asm__("FUN_080d1b34");
    int requestDraw(CGMapScrollControl *client, const CGMapViewWindow &window, int isVisible) __asm__("FUN_080d1bc4");
    int requestDraw(CGMapScrollControl *client, const int &window, int isVisible) __asm__("FUN_080d1bc4");
};

struct CGMapFrameResult {
    int isFor(const CGMapView *view) const { return m_view == view; }
    CGMapView *m_view;
    int m_isIncomplete;
    int m_job;
    int m_isCancelled;
};

struct CGMapFrameEvent {
    char m_header[20];
    CGMapFrameResult m_result;
};

class CGMapScrollControl {
public:
    CGMapResponseContainer *active() const { return m_active; }
    CGMapResponseContainer *idle() const { return m_idle; }
    void drawingFinished() __asm__("FUN_08d2167c");
    CGMapSelectionListener *listener() const { return m_listener; }
    void showWindow(const CGMapViewWindow &window)
    {
        if (!m_proxy)
            hbAssertFailed(338, mapViewFile);
        else
            m_proxy->showWindow(window);
    }
    void setViewport(const CGMapViewWindow &window, const CGMapArea &viewport)
    {
        if (!m_proxy)
            hbAssertFailed(311, mapViewFile);
        else
            m_proxy->setViewport(window, viewport);
    }
    void releaseWindow(const CGMapViewWindow &window)
    {
        if (!m_proxy)
            hbAssertFailed(322, mapViewFile);
        else
            m_proxy->releaseWindow(this, window);
    }
    void updateWindow(int window, int isVisible, void *context, int stackSize) __asm__("FUN_08d216a8");
    void requestDraw(const CGMapViewWindow &window, int isVisible)
    {
        if (!m_proxy)
            hbAssertFailed(349, mapViewFile);
        else
            m_proxy->requestDraw(this, window, isVisible);
    }
    void requestDraw(const CGMapViewWindow &window)
    {
        if (!m_proxy)
            hbAssertFailed(349, mapViewFile);
        else
            m_proxy->requestDraw(this, window, 1);
    }

private:
    char m_reserved[20];
    CGMapWindowProxy *m_proxy;
    int m_reservedState;
    CGMapSelectionListener *m_listener;
    CGMapResponseContainer *m_idle;
    CGMapResponseContainer *m_active;
};

class CNavRoadSegmentId {
public:
    CNavRoadSegmentId();
    virtual ~CNavRoadSegmentId();
    CNavRoadSegmentId &operator=(const CNavRoadSegmentId &other) __asm__("FUN_081b03bc");
    void set(int tile, int segment, int level, int offset) __asm__("FUN_081b047c");
    const CHBString &toString(CHBString &text) const __asm__("FUN_081b060c");

private:
    int m_data[4];
};

class CGMapRouteList {
public:
    CGMapRouteList &operator=(const CGMapRouteList &other) __asm__("FUN_08d29e24");
    int count() const { return m_count; }
    int indexOf(const CNavRoadSegmentId &segment) const __asm__("FUN_08d352a8");
    void remove(const CNavRoadSegmentId &segment) __asm__("FUN_08d38d48");
    void append(const CNavRoadSegmentId &segment) { insert(m_count, 1, &segment); }
    CNavRoadSegmentId &operator[](int index) __asm__("FUN_08d36dc0");

private:
    void insert(int index, int count, const CNavRoadSegmentId *segments) __asm__("FUN_08d38a6c");

    int m_count;
    int m_capacity;
    CNavRoadSegmentId *m_segments;
    CNavRoadSegmentId m_default;
};

struct CGMapSelectedSegment {
    CGMapSelectedSegment();
    int operator==(const CGMapSelectedSegment &other) const __asm__("FUN_08d316fc");

    int m_tile;
    signed char m_level;
    CNavRoadSegmentId m_segment;
    int m_first;
    int m_last;
    int m_state;
};

class CGMapSelectedList {
public:
    void remove(int first, int last) __asm__("FUN_08d38944");
    void insert(int index, int count, const CGMapSelectedSegment *segments) __asm__("FUN_08d39000");
    const CGMapSelectedSegment &operator[](int index) const __asm__("FUN_0855e87c");
    int count() const { return m_count; }

private:
    int m_count;
    int m_data[12];
};

struct CGMapVisibleTile {
    int m_x;
    int m_y;
    float m_scale;
};

class CGMapVisibleTileList {
public:
    int count() const { return m_count; }
    CGMapVisibleTile &operator[](int index) __asm__("FUN_08d356b0");

private:
    int m_count;
    int m_capacity;
    CGMapVisibleTile *m_tiles;
    CGMapVisibleTile m_default;
};

struct CGMapSegmentAddress {
    int m_tile;
    int m_segment;
    int m_level;
    int m_offset;
    signed char m_layer;
};

class CGMapScrollSpeeds {
public:
    unsigned length(unsigned speed) const __asm__("FUN_09268a5c");
    int interval(unsigned speed) const __asm__("FUN_092689dc");

private:
    int m_table[4];
};

class CGMapStyleFile {
public:
    int isLoaded() __asm__("FUN_08d1fdac");
};

struct CGMapStyleResources {
    int isLoaded() const { return m_archive && m_archive->isLoaded() == 1; }

    int m_reserved[2];
    CGMapStyleFile *m_archive;
};

class CGMapStyleSet {
public:
    int setKindState(int kind, unsigned id, int state) __asm__("FUN_0926dffc");
    float density() const { return m_density; }
    const CGMapScrollSpeeds &scrollSpeeds() const { return m_scrollSpeeds; }
    int hasTrafficStyles() const { return m_hasTrafficStyles; }

    int findPerspective(unsigned scale, CMapPerspective &perspective) const __asm__("FUN_0926e828");
    unsigned maximumScale() const { return m_maximumScale; }
    void dump(int level) const __asm__("FUN_0926e918");
    int isLoaded() const { return m_resources->isLoaded(); }

private:
    char m_reserved[20];
    CGMapStyleResources *m_resources;
    char m_reservedResources[2332 - 24];
    unsigned m_maximumScale;
    char m_reservedStyles[2384 - 2336];
    int m_hasTrafficStyles;
    float m_density;
    char m_reservedScrolling[2408 - 2392];
    CGMapScrollSpeeds m_scrollSpeeds;
};

class CGMapAttributeFilter {
public:
    void setAttributes(const void *attributes, int resetOthers, int isFromCar, int isAutomatic) __asm__("FUN_09340cd8");
    void setDescriptors(const void *descriptors, int resetOthers, int isFromCar, int isAutomatic) __asm__("FUN_09340c14");
    void update() __asm__("FUN_09340490");

private:
    char m_data[12];
};

class CGMapLayer {
public:
    virtual void reserved0(); virtual void reserved1();
    virtual void drawn(const unsigned &changes);
};

struct CGMapLayerList {
    CGMapLayer *&operator[](int index) __asm__("FUN_0805f3e4");

    int m_count;
    int m_capacity;
    CGMapLayer **m_data;
    CGMapLayer *m_default;
};

struct CGMapDrawing {
    enum { Enabled = 1, Visible = 2 };

    CGMapLayerList &layers() { return m_layers; }
    int isSet(unsigned flag) const { return (m_flags & flag) != 0; }
    int isChanged(unsigned flag) const { return (m_changes & flag) != 0; }

    int m_reserved[7];
    int m_isDrawing;
    int m_reservedDrawing;
    CGMapLayerList m_layers;
    unsigned m_flags;
    unsigned m_changes;
    unsigned m_drawnChanges;
    int m_reservedState[11];
};

class CGMapDrawTimer {
public:
    void start(const int &state) __asm__("FUN_0935f10c");
    void stop() __asm__("FUN_0935f174");

private:
    int m_data[4];
};

class CGMapRequestToken {
public:
    CGMapRequestToken &operator=(const CGMapRequestToken &other)
    {
        m_value = other.m_value;
        m_client = other.m_client;
        m_left = other.m_left;
        m_top = other.m_top;
        m_right = other.m_right;
        m_bottom = other.m_bottom;
        m_state = other.m_state;
        m_flags = other.m_flags;
        return *this;
    }
    enum { None = 0x7fffffff };

    int value() const __asm__("FUN_080d2c94");
    void setValue(int value) __asm__("FUN_080d2c84");

private:
    int m_value;
    int m_client;
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
    int m_state;
    int m_flags;
};

struct CGMapDrawSettings {
    char m_reserved[660];
    CGMapRequestToken m_token;
};

class CGMapDrawJob {
public:
    void setToken(const CGMapRequestToken &token) { m_settings->m_token = token; }

private:
    char m_reserved[36];
    CGMapDrawSettings *m_settings;
};

class CGMapJobQueue {
public:
    CHBJobId add(CGMapDrawJob *job, int priority) __asm__("FUN_08c77c64");

private:
    int m_data[3];
};

class CGMapTransition {
public:
    int isRunning() const { return m_isRunning != 0; }
    void retarget(const CGMapViewCamera &camera) __asm__("FUN_0935d420");
    void start(const CGMapViewCamera &from, const CGMapViewCamera &to, int duration) __asm__("FUN_0935d27c");

private:
    char m_reserved[48];
    int m_isRunning;
};

struct CGMapTileId {
    CGMapTileId &operator=(const CGMapTileId &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_level = other.m_level;
        m_offset = other.m_offset;
        m_layer = other.m_layer;
        return *this;
    }

    int m_x;
    int m_y;
    int m_level;
    int m_offset;
    signed char m_layer;
};

struct CGMapViewTargetState {
    void clear() { m_isSet = 0; }
    void setTile(const CGMapTileId &tile) { m_tile = tile; }
    void set(const CGMapPosition &position, int route, const CGMapTileId &tile)
    {
        m_isSet = 1;
        m_position = position;
        m_route = route;
        m_tile = tile;
    }

    int m_isSet;
    CGMapPosition m_position;
    int m_route;
    CGMapTileId m_tile;
};

class CGMapViewDiagonal {
public:
    void set(int length) { m_length = length; }
    int length() const { return m_length; }

private:
    int m_length;
};

struct CGMapViewMode {
    int m_isTransition;
    int m_isIncomplete;
    int m_mode;
    int m_orientation;
    CGMapRequestToken m_token;
};

class CGCarPositionData {
public:
    void setInterval(int interval) __asm__("FUN_08d20460");
    const CGCarPosition &position() const { return m_position; }

private:
    char m_reserved[52];
    CGCarPosition m_position;
};

class CGMapSelectionNames {
public:
    const CHBList<CHBString> &areas() const __asm__("FUN_0925c710");
    const CHBList<CHBString> &lines() const __asm__("FUN_0925c6d8");
    const CHBList<CHBString> &pois() const __asm__("FUN_0925c6a0");
    const CHBList<CHBString> &signs() const __asm__("FUN_0925c668");
};

class CGMapCarTracker {
public:
    const CGMapSelectionNames &names() const { return m_names; }
    const CGMapViewCamera &camera() const __asm__("FUN_0933f820");
    void setTrail(const CHBList<CGMapTrailMarker> &markers, int isDetailed) __asm__("FUN_0933edbc");
    void dump() __asm__("FUN_0933ee54");

private:
    char m_reserved[988];
    CGMapSelectionNames m_names;
};

class CGMapTileListener;
class CGMapAreaListener;

class CGMapViewTestWrapper;

class CGMapView {
public:
    enum {
        ChangedArea = 0x400,
        ChangedContent = 0x800,
        ChangedOrder = 0x100,
        ChangedStyle = 0x8000,
        ChangedSize = 0x10,
        ChangedWindow = 0x2000
    };

    const CGMapStyleSet &styles() const { return m_styles; }
    void requestJob()
    {
        if (m_isJobPending == 1)
            return;
        m_isJobPending = 1;
        m_drawing.m_changes |= 512;
    }
    void update() __asm__("FUN_08d3a118");
    void contentChanged(int isCurrent) __asm__("FUN_08d3a3e4");
    void setOption(int option, int isEnabled) __asm__("FUN_08d3a47c");
    void setKindVisible(int kind, unsigned id, int state) __asm__("FUN_08d3a808");
    void selectPoi(int id) __asm__("FUN_08d3a4c8");
    void clearFlags() __asm__("FUN_08d3a540");
    void clearRoutes() __asm__("FUN_08d3a5b0");
    void setMarkerPriority(int id, int priority) __asm__("FUN_08d3a620");
    void clearTraffic() __asm__("FUN_08d3a6a4");
    void clearMarkers() __asm__("FUN_08d3a714");
    void setMarkerStyle(int id, int style) __asm__("FUN_08d3a784");
    void setQuality(const int &quality) __asm__("FUN_08d3ab38");
    void stopRotation() __asm__("FUN_08d3ab70");
    void setMapMode(const int &mode) __asm__("FUN_08d3abf0");
    void removeMarker(const int &id) __asm__("FUN_08d3ac74");
    void insertMarker(const int &id, int request, int type) __asm__("FUN_08d3acd8");
    void highlightMarker(int id, int state) __asm__("FUN_08d3add0");
    void areaChanged() __asm__("FUN_08d3b11c");
    void setArea(const CGMapPoint &size, const CGMapPoint &offset) __asm__("FUN_08d3b1cc");
    void hidePois(const int &id) __asm__("FUN_08d3b2d0");
    void styleChanged() __asm__("FUN_08d3b4b4");
    void orderChanged() __asm__("FUN_08d3b578");
    void setMarkerDensity(int density) __asm__("FUN_08d34318");
    void setMarkerDistance(int distance) __asm__("FUN_08d342d0");
    void setMarkerSize(int size) __asm__("FUN_08d342ac");
    void setMarkerLimit(int limit) __asm__("FUN_08d342f4");
    void notifySelection() __asm__("FUN_08d35280");
    void setRotation(const short &rotation) __asm__("FUN_08d34420");
    void setScale(float scale) __asm__("FUN_08d34380");
    void setCenterOffset(const CGMapPosition &offset)
    {
        if (m_centerOffset != offset)
            m_centerOffset = offset;
    }
    void setCarFollowing(int isFollowing) __asm__("FUN_08d34368");
    void mapModeChanged(int mode) __asm__("FUN_08d37f00");
    void showNames(const CGMapNameItem *items, unsigned short count) __asm__("FUN_08d3b274");
    void setFlagsVisible(int isVisible)
    {
        if (m_scene.setFlagsVisible(isVisible))
            contentChanged(1);
    }
    const CGMapProjection &projection() const { return m_projection; }
    void setCenter(const CGMapPosition &center, int isUserMotion) __asm__("FUN_08d3446c");
    void setCamera(const CGMapViewCamera &camera, int isDragged) __asm__("FUN_08d34bbc");
    void setStyle(const int &style) __asm__("FUN_08d3b32c");
    void setPerspective(const CMapPerspective &perspective) __asm__("FUN_08d3ba40");
    void setViewport(const CGMapArea &area, int isFinal) __asm__("FUN_08d3b8b0");
    void show(int isVisible, int isAnimated) __asm__("FUN_08d3b048");
    void showArea(int left, int top, int size, int margin) __asm__("FUN_08d3ae6c");
    int isUpdateEnabled() const { return m_drawing.isSet(CGMapDrawing::Visible); }
    const CGMapCameraControl &cameraControl() const { return m_camera; }
    const CGMapViewCamera &currentCamera() const { return m_camera.current(); }
    void setTheme(const int &theme)
    {
        m_options.m_theme = theme;
        contentChanged(0);
    }
    void setDrawState(int state) { m_drawState = state; }
    int isAttached() const { return m_window.m_surface != 0; }
    void setMarkerMode(int mode)
    {
        m_scene.setMarkerMode(mode);
        m_client->setMarkerMode(mode);
    }
    void setMarkerVisible(int id, int isVisible)
    {
        if (m_window.m_surface) {
            if (m_scene.setMarkerVisible(id, isVisible))
                contentChanged(0);
        }
    }
    void setScrollInterval(int interval) { m_carPosition->setInterval(interval); }
    void setOrientationIfChanged(int orientation)
    {
        if (orientation != m_viewMode.m_orientation)
            setOrientation(orientation);
    }
    int isNorthUp() const { return m_viewMode.m_orientation == 0; }
    int isEnabled() const { return m_drawing.m_flags & CGMapDrawing::Enabled; }
    CGMapAttributeFilter &filter() { return m_filter; }
    int isMapDataMissing() const { return m_isMapDataMissing; }
    CGMapCarTracker *carTracker() const { return m_carTracker; }
    const CGCarPosition &carPosition() const { return m_window.m_carPosition; }
    int isWindowManagerMissing() const { return m_isWindowManagerMissing; }
    void insertCircle(CGMapShapeListener &listener, int request, const int &x, const int &y, int diameter, int color, int style) __asm__("FUN_08d35a74");
    void insertArea(CGMapShapeListener &listener, int request, const CGMapArea &area, int color, int style) __asm__("FUN_08d35878");
    void insertText(int higherId, int lowerId, int category, CGMapPoint position, int width, int height, int style, unsigned short rotation) __asm__("FUN_08d3b3c0");
    int theme() const { return m_options.m_enabled; }
    CGMapLayerList &layers() { return m_drawing.m_layers; }
    void applyMode() __asm__("FUN_08d35344");
    void updateProjection() __asm__("FUN_08d34778");
    void carPositionChanged() __asm__("FUN_08d3b618");
    void setOrientation(int orientation) __asm__("FUN_08d3b778");
    int setWindowSize(const unsigned short &width, const unsigned short &height) __asm__("FUN_08d3b83c");
    void setEnabled(int isEnabled, int isUserMotion) __asm__("FUN_08d3b97c");
    void drawingFinished() __asm__("FUN_08d3ba7c");
    void setAppearance(const int &flags) __asm__("FUN_08d3af80");
    void stopScrolling(int reason) __asm__("FUN_08d34b78");
    void setMarkerPosition(const int &id, int position) __asm__("FUN_08d340d0");

    void setTarget(const CGMapPosition &target, int route, const CGMapTileId &tile, int isUserMotion) __asm__("FUN_08d344e4");
    void dragCenter(const CGMapPosition &center) __asm__("FUN_08d345b4");
    int takeChanges() __asm__("FUN_08d34164");
    void updateMarkers(int id) __asm__("FUN_08d340b0");
    int isWaitingForMapData() const __asm__("FUN_08d33d54");
    void startPendingJob() __asm__("FUN_08d33d6c");
    CHBString changesText() const __asm__("FUN_08d33e48");
    int updateZoomState(int mode, int isFixed) __asm__("FUN_08d33ed4");
    void transitionTo(const CGMapViewCamera &camera) __asm__("FUN_08d34c2c");
    void updateViewport() __asm__("FUN_08d34a60");
    void updatePerspective() __asm__("FUN_08d34c74");
    void jobFinished(int isIncomplete) __asm__("FUN_08d3bbf4");
    void updateVisibleRoute() __asm__("FUN_08d36df8");
    CNavRoadSegmentId toRoadSegment(const CGMapSegmentAddress &address) const __asm__("FUN_08d352f8");
    void showRoute(int isPrimary, const CGMapSegmentAddress &address) __asm__("FUN_08d38be8");
    void hideRoute(int isPrimary, const CGMapSegmentAddress &address) __asm__("FUN_08d38d90");
    void deselect(const CGMapSegmentAddress &segment, int id) __asm__("FUN_08d389f4");
    void select(int tile, const CGMapSegmentAddress &segment, int id) __asm__("FUN_08d391a8");
    void updateLongitudeScale(const CGMapArea &area) __asm__("FUN_08d35590");
    int findSelected(CGMapSelectedSegment &selected, int tile, const CGMapSegmentAddress &segment, int first, int last) __asm__("FUN_08d3702c");
    void updateVisibleTiles() __asm__("FUN_08d356e8");
    void followCar() __asm__("FUN_08d37d64");
    int findObject(const CGMapTileKey &tile, unsigned short segment, const CGMapRectPoint &position, CGMapObjectHandle &object, short &index, CGMapRectPoint &offset) const __asm__("FUN_08d37b18");
    void draw() __asm__("FUN_08d39228");
    void clearSelectedPois() __asm__("FUN_08d33fcc");
    void updateTrailMarkers() __asm__("FUN_08d385a0");
    void updateMatrix() __asm__("FUN_08d34d48");
    void updateVisibleRect() __asm__("FUN_08d38224");
    CGMapAxisParallelRect square(int size, const CGMapRectPoint &center) const __asm__("FUN_08d37318");
    void traceSelection() __asm__("FUN_08d370c4");
    void frameComplete(const CGMapFrameEvent &event) __asm__("FUN_08d3bce4");
    void notifyZoomState() { m_client->zoomStateChanged(m_options.m_zoomState); }
    CGMapViewTestWrapper &tests() { return reinterpret_cast<CGMapViewTestWrapper &>(m_tests); }
    void showWindow()
    {
        m_scrolling.showWindow(m_window);
        m_viewMode.m_token.setValue(CGMapRequestToken::None);
    }

private:
    CHBList<double> &zoomLevels() { return *reinterpret_cast<CHBList<double> *>(m_trailScales); }
    float perspectiveDistance(double scale) { return m_client->perspectiveDistance(scale); }
    const CHBList<double> &trailScales() const { return *reinterpret_cast<const CHBList<double> *>(m_trailScales); }

    char m_reserved[36];
    CGMapScrollControl m_scrolling;
    char m_reservedTests[168 - 76];
    char m_tests[236 - 168];
    int m_frameCount;
    char m_reservedClient[308 - 240];
    CGMapViewClient *m_client;
    char m_reservedTracker[732 - 312];
    CGMapCarTracker *m_carTracker;
    int m_reservedPosition;
    CGCarPositionData *m_carPosition;
    CGMapTileListener *m_tileListener;
    CGMapAreaListener *m_areaListener;
    CGMapStyleSet m_styles;
    char m_reservedScene[3208 - 752 - 2424];
    CGMapScene m_scene;
    CGMapDrawJob *m_job;
    int m_isJobPending;
    CGMapViewCamera m_drawnCamera;
    float m_drawnDistance;
    int m_isCurrent;
    int m_isResized;
    int m_drawnTiles;
    CGMapCameraControl m_camera;
    char m_reservedTargets[0x9a38 - 0x9a14];
    CGMapVisibleTileList m_visibleTiles;
    int m_visibleArea;
    CGMapRotatedRect m_visibleRect;
    CGMapPosition m_draggedCenter;
    CGMapJobQueue m_jobs;
    CGMapDrawing m_drawing;
    CGMapViewDiagonal m_diagonal;
    CGMapDrawTimer m_drawTimer;
    char m_reservedWindow[0x9b50 - 0x9b3c];
    CGMapViewWindow m_window;
    CGMapProjection m_projection;
    int m_reservedOffset;
    CGMapPosition m_startOffset;
    CMapPerspectiveTable *m_perspectives;
    CGMapPosition m_centerOffset;
    int m_trailScales[5];
    CGMapViewMode m_viewMode;
    CGMapAttributeFilter m_filter;
    CGMapViewOptions m_options;
    int m_kindStates[4];
    CGMapTransition m_transition;
    char m_reservedAnimation[0x9dc4 - 0x9da4];
    CGMapViewCamera m_startCamera;
    int m_isInterrupted;
    int m_reservedDrawing;
    int m_drawState;
    CGMapRouteList m_visibleRoute;
    CGMapRouteList m_changedRoute;
    CGMapSelectedList m_selected;
    char m_selection[36];
    int m_isSelectionChanged;
    char m_drawnSelection[0x9eb0 - 0x9e8c];
    int m_isPrimaryRouteVisible;
    int m_isUserMotion;
    int m_drawnMotion;
    int m_hasSelectedPois;
    int m_selectedPois;
    int m_isPoiChanged;
    CGMapPosition m_carOffset;
    char m_reservedMode[0x9ef0 - 0x9ed8];
    int m_isWindowManagerMissing;
    char m_reservedManager[0x9f0c - 0x9ef4];
    int m_isMapDataMissing;
    int m_mode;
    int m_hasDefaultDistances;
    int m_hasDistances;
    CGMapViewTargetState m_targetState;
    int m_isSuspended;
};

#endif
