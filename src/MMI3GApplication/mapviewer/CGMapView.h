#ifndef CGMAPVIEW_H
#define CGMAPVIEW_H
#pragma interface

#include "CGMap2DCtrl.h"

int pthread_mutex_lock(int *mutex);
int pthread_mutex_unlock(int *mutex);

class CGMapPoiLayer {
public:
    int select(int id) __asm__("FUN_09285c8c");
    int hide(const int &id, int count) __asm__("FUN_09285854");

private:
    char m_data[34384 - 18608];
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

private:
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
    char m_tail[352];
};

class CGMapScene {
public:
    CGMapPoiLayer &pois() { return m_pois; }
    void lockScene() { pthread_mutex_lock(m_mutex); }
    void unlockScene() { pthread_mutex_unlock(m_mutex); }
    int hidePois(const int &id, int count) { return m_pois.hide(id, count); }
    void setDensity(int density) { m_markers.setDensity(density); }
    void setMarkerMode(int mode)
    {
        lockScene();
        m_markers.setMode(mode);
        unlockScene();
    }
    int setMarkerVisible(int id, int isVisible)
    {
        lockScene();
        int isChanged = m_markers.setVisible(id, isVisible);
        unlockScene();
        return isChanged;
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

    CGMapViewCamera(const CGMapViewCamera &other);
    CGMapViewCamera &operator=(const CGMapViewCamera &other) __asm__("FUN_08d30b2a");
    void setCenter(const CGMapPosition &center) __asm__("FUN_08d30bc0");
    const CGMapPosition &center() const __asm__("FUN_08d30c80");
};

class CGMapCameraControl {
public:
    void moveTo(const CGMapViewCamera &camera, int isAnimated, int isFinal) __asm__("FUN_0935c8a0");
    const CGMapViewCamera &camera() const { return m_camera; }
    const CGMapViewCamera &current() const { return m_current; }

private:
    char m_reserved[52];
    CGMapViewCamera m_current;
    CGMapViewCamera m_camera;
};

class CGMapProjection {
public:
    void setCamera(const int &mode, const CGMapViewCamera &camera, int flags) __asm__("FUN_09335cf4");
    const CGMapPoint &size() const __asm__("FUN_09335896");
    const CGMapPoint &offset() const __asm__("FUN_093358aa");
    void setArea(const CGMapPoint &size, const CGMapPoint &offset) __asm__("FUN_0933586c");
    void setViewport(const CGMapArea &viewport) __asm__("FUN_093357d0");
    const CGMapArea &viewport() const { return m_viewport; }

private:
    char m_reserved[160];
    CGMapArea m_viewport;
    char m_data[332 - 176];
};

struct CGMapSurfaceSettings {
    int m_reserved[8];
    int m_scale;
};

class CGMapViewSurface {
public:
    int scale() const { return m_settings->m_scale; }

private:
    char m_reserved[424];
    const CGMapSurfaceSettings *m_settings;
};

class CGMapViewWindow {
public:
    int isValid() const __asm__("FUN_080d2bde");

    int m_isValid;
    CGMapViewSurface *m_surface;
    int m_reservedSurface;
    unsigned short m_width;
    unsigned short m_height;
    int m_reservedPosition[8];
    unsigned short m_rotation;

private:
    char m_reserved[44];
};

struct CGMapViewOptions {
    int m_reserved;
    int m_style;
    int m_quality;
    int m_theme;
    int m_reservedState;
    int m_isTrafficVisible;
    int m_reservedVisible[2];
    unsigned m_enabled;
};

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
    virtual void reserved44(); virtual void reserved45(); virtual void reserved46(); virtual void reserved47();
    virtual void reserved48(); virtual void reserved49(); virtual void reserved50(); virtual void reserved51();
    virtual void reserved52(); virtual void reserved53(); virtual void reserved54(); virtual void reserved55();
    virtual void reserved56(); virtual void reserved57(); virtual void reserved58(); virtual void reserved59();
    virtual void reserved60(); virtual void reserved61();
    virtual void setMarkerMode(int mode);
    virtual void reserved63(); virtual void reserved64(); virtual void reserved65(); virtual void reserved66();
    virtual int cancel(int changes);

    int m_reserved[5];
    int m_isEnabled;
};

struct CMapPerspective;
class CGMapSegmentList;

class CGMapScroll {
public:
    void stop(int reason) __asm__("FUN_08d21be8");
};

class CGMapSelectionListener {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3();
    virtual void reserved4(); virtual void reserved5(); virtual void reserved6(); virtual void reserved7();
    virtual void reserved8();
    virtual void selectionChanged(const CGMapSegmentList &selection);
};

struct CGMapShape;

class CGMapScrollControl {
public:
    CGMapScroll *active() const { return m_active; }
    CGMapScroll *idle() const { return m_idle; }
    void drawingFinished() __asm__("FUN_08d2167c");
    CGMapSelectionListener *listener() const { return m_listener; }

private:
    char m_reserved[20];
    void *m_proxy;
    int m_reservedState;
    CGMapSelectionListener *m_listener;
    CGMapScroll *m_idle;
    CGMapScroll *m_active;
};

class CGMapStyleSet {
public:
    int hasTrafficStyles() const { return m_hasTrafficStyles; }

private:
    char m_reserved[2384];
    int m_hasTrafficStyles;
};

class CGMapAttributeFilter {
public:
    void setAttributes(const void *attributes, int resetOthers, int isFromCar, int isAutomatic) __asm__("FUN_09340cd8");
    void setDescriptors(const void *descriptors, int resetOthers, int isFromCar, int isAutomatic) __asm__("FUN_09340c14");
    void update() __asm__("FUN_09340490");

private:
    char m_data[16];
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

    int m_reserved[7];
    int m_isDrawing;
    int m_reservedDrawing;
    CGMapLayerList m_layers;
    unsigned m_flags;
    unsigned m_changes;
    unsigned m_drawnChanges;
    int m_reservedState[12];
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
    enum { None = 0x7fffffff };

    int value() const __asm__("FUN_080d2c94");
    void setValue(int value) __asm__("FUN_080d2c84");

private:
    int m_data[8];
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
};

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

    void update() __asm__("FUN_08d3a118");
    void contentChanged(int isCurrent) __asm__("FUN_08d3a3e4");
    void setOption(int option, int isEnabled) __asm__("FUN_08d3a47c");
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
    void notifySelection() __asm__("FUN_08d35280");
    void setRotation(const unsigned short &rotation) __asm__("FUN_08d34420");
    void setScale(float scale) __asm__("FUN_08d34380");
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
    int isWindowManagerMissing() const { return m_isWindowManagerMissing; }
    void insertCircle(const int &id, int request, const CGMapPoint &center, const int &x, int diameter, int color, int style) __asm__("FUN_08d35a74");
    void insertArea(const int &id, int request, const CGMapArea &area, int color, int style) __asm__("FUN_08d35878");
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

private:
    char m_reserved[36];
    CGMapScrollControl m_scrolling;
    char m_reservedCache[168 - 76];
    char m_cache[312 - 172];
    CGMapViewClient *m_client;
    char m_reservedPosition[740 - 312];
    CGCarPositionData *m_carPosition;
    char m_reservedStyles[8];
    CGMapStyleSet m_styles;
    char m_reservedScene[3208 - 752 - 2388];
    CGMapScene m_scene;
    char m_reservedState[0x9978 - 0x994c];
    int m_isCurrent;
    int m_isResized;
    int m_reservedCamera;
    CGMapCameraControl m_camera;
    char m_reservedJobs[0x9a00 - 0x99f8];
    int m_isAnimating;
    char m_reservedLayers[0x9abc - 0x9a04];
    CGMapDrawing m_drawing;
    CGMapDrawTimer m_drawTimer;
    char m_reservedWindow[0x9b50 - 0x9b3c];
    CGMapViewWindow m_window;
    CGMapProjection m_projection;
    CGMapViewMode m_viewMode;
    CGMapAttributeFilter m_filter;
    CGMapViewOptions m_options;
    char m_reservedAnimation[0x9dc4 - 0x9d60];
    CGMapViewCamera m_startCamera;
    int m_isInterrupted;
    int m_reservedDrawing;
    int m_drawState;
    char m_visibleRoute[0x9e30 - 0x9df0];
    char m_selected[0x9e64 - 0x9e30];
    char m_selection[36];
    int m_isSelectionChanged;
    char m_reservedMotion[0x9eb4 - 0x9e8c];
    int m_isUserMotion;
    int m_reservedPois[3];
    int m_isPoiChanged;
    char m_reservedMode[0x9ef0 - 0x9ec8];
    int m_isWindowManagerMissing;
    char m_reservedManager[0x9f0c - 0x9ef4];
    int m_isMapDataMissing;
    int m_mode;
    int m_reservedTarget[2];
    int m_isTargetSet;
};

#endif
