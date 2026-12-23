/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CGMapViewD0Ev=0x08d363b0 _ZN9CGMapViewD1Ev=0x08d368ec _ZTV9CGMapView=0x09833788 _ZdlPv=0x0807e414 _ZN16CGMapViewControlD2Ev=0x08d35cf8 _ZN9CHBObjectD2Ev=0x080753b4 _ZN24CGMapWindowManagerClientD2Ev=0x08d2157c _ZN19CGMapCameraListenerD2Ev=0x08d35d18 _ZN23CGMapTransitionListenerD2Ev=0x08d35d38 _ZN17CGMapDrawListenerD2Ev=0x0933e3b4 _ZN23CGMapProjectionListenerD2Ev=0x08d35d58 _ZN18CGMapLayerListenerD2Ev=0x08d35d78 _ZN18CGMapStyleListenerD2Ev=0x0925a4a8 _ZN19CGMapFilterListenerD2Ev=0x0925a418 _ZN17CGMapNameListenerD2Ev=0x0925a388 _ZN18CGMapRouteListenerD2Ev=0x0925a2f8 _ZN19CGMapMarkerListenerD2Ev=0x0925a268 _ZN22CGMapSelectionObserverD2Ev=0x0925a1f8 _ZN14CGMapDrawCacheD1Ev=0x08d4f690 _ZN15CGMapViewLoaderD1Ev=0x09332df4 _ZN13CGMapStyleSetD1Ev=0x0926bc78 _ZN10CGMapSceneD1Ev=0x092a04d0 _ZN18CGMapCameraControlD1Ev=0x0935cfe0 _ZN20CGMapVisibleTileListD1Ev=0x08d35ca0 _ZN16CGMapRotatedRectD1Ev=0x08d36058 _ZN13CGMapJobQueueD1Ev=0x08c779a4 _ZN14CGMapLayerListD1Ev=0x0805f374 _ZN12CGMapOverlayD1Ev=0x09336b08 _ZN14CGMapDrawTimerD1Ev=0x0935f25c _ZN15CGMapProjectionD1Ev=0x09334d18 _ZN14CGMapScaleListD1Ev=0x08124b30 _ZN20CGMapAttributeFilterD1Ev=0x09340478 _ZN20CGMapPerspectiveListD1Ev=0x08111b6c _ZN15CGMapTransitionD1Ev=0x0935d604 _ZN14CGMapRouteListD1Ev=0x08d28dcc _ZN17CGMapSelectedListD1Ev=0x08111dd8 _ZN11CGMapMotionD1Ev=0x08d362d8 _ZN17CGMapRequestQueueD1Ev=0x08d20bc4 _ZN19CGMapSurfaceMarkersD1Ev=0x08d33bc4 _ZN17CGMapSurfaceTextsD1Ev=0x08d33bec _ZN17CGMapSurfaceIconsD1Ev=0x08d33c14 _ZN18CGMapSurfaceShapesD1Ev=0x08d33c3c _ZN24CGMapSurfaceRestrictionsD1Ev=0x08123058 _ZN17CGMapObjectHandleD1Ev=0x0925a654 _ZN17CGMapResponseListD1Ev=0x08d21854 */
#pragma interface "CGMapView_lifetime.cc"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mapViewFile[] __asm__("s_09833bcc");

class CGMapViewControl {
public:
    virtual ~CGMapViewControl();
    virtual void event0();
    virtual void event1();
    virtual void event2();
    virtual void event3();
    virtual void event4();
    virtual void event5();
    virtual void event6();
    virtual void event7();
    virtual void event8();
    virtual void event9();
    virtual void event10();
    virtual void event11();
    virtual void event12();
    virtual void event13();
    virtual void event14();
    virtual void event15();
    virtual void event16();
    virtual void event17();
    virtual void event18();
    virtual void event19();
    virtual void event20();
    virtual void event21();
    virtual void event22();
    virtual void event23();

private:
    char m_reserved[12];
};

class CHBObject {
public:
    virtual ~CHBObject();

private:
    char m_reserved[16];
};

class CGMapWindowSubject {
public:
    virtual void changed();
    virtual void removed();
    virtual ~CGMapWindowSubject();
};

class CGMapWindowProxy;
class CGMapResponseContainer;

class CGMapWindowOwner {
public:
    virtual ~CGMapWindowOwner();

protected:
    char m_reserved[12];
};

class CGMapCameraListener {
public:
    virtual ~CGMapCameraListener();
    virtual void event0();

private:
    char m_reserved[12];
};

class CGMapTransitionListener {
public:
    virtual ~CGMapTransitionListener();
    virtual void event0();

private:
    char m_reserved[12];
};

class CGMapDrawListener {
public:
    virtual ~CGMapDrawListener();
    virtual void event0();
    virtual void event1();
    virtual void event2();
};

class CGMapProjectionListener {
public:
    virtual ~CGMapProjectionListener();
    virtual void event0();

private:
    char m_reserved[12];
};

class CGMapLayerListener {
public:
    virtual ~CGMapLayerListener();
    virtual void event0();

private:
    char m_reserved[12];
};

class CGMapStyleListener {
public:
    virtual ~CGMapStyleListener();
    virtual void event0();
    virtual void event1();
};

class CGMapFilterListener {
public:
    virtual ~CGMapFilterListener();
    virtual void event0();
    virtual void event1();
    virtual void event2();
    virtual void event3();
};

class CGMapNameListener {
public:
    virtual ~CGMapNameListener();
    virtual void event0();
    virtual void event1();
};

class CGMapRouteListener {
public:
    virtual ~CGMapRouteListener();
    virtual void event0();
    virtual void event1();
};

class CGMapMarkerListener {
public:
    virtual ~CGMapMarkerListener();
    virtual void event0();
    virtual void event1();
};

class CGMapSelectionObserver {
public:
    virtual ~CGMapSelectionObserver();
    virtual void event0();
    virtual void event1();
};

class CGMapDrawCache {
public:
    ~CGMapDrawCache();

private:
    char m_data[144];
};

class CGMapViewLoader {
public:
    ~CGMapViewLoader();

private:
    char m_data[420];
};

class CGMapStyleSet {
public:
    ~CGMapStyleSet();

private:
    char m_data[2424];
};

class CGMapScene {
public:
    ~CGMapScene();

private:
    char m_data[36036];
};

class CGMapCameraControl {
public:
    ~CGMapCameraControl();

private:
    char m_data[144];
};

class CGMapVisibleTileList {
public:
    ~CGMapVisibleTileList();

private:
    char m_data[28];
};

class CGMapRotatedRect {
public:
    ~CGMapRotatedRect();

private:
    char m_data[76];
};

class CGMapJobQueue {
public:
    ~CGMapJobQueue();
    void cancel() __asm__("FUN_08c779f8");
    int wait() __asm__("FUN_08c7795c");

private:
    char m_data[12];
};

class CGMapLayerList {
public:
    ~CGMapLayerList();

private:
    char m_data[16];
};

class CGMapOverlay {
public:
    ~CGMapOverlay();
    void clear() __asm__("FUN_093389ec");

private:
    char m_data[44];
};

class CGMapDrawTimer {
public:
    ~CGMapDrawTimer();

private:
    char m_data[16];
};

class CGMapProjection {
public:
    ~CGMapProjection();

private:
    char m_data[276];
};

class CGMapScaleList {
public:
    ~CGMapScaleList();

private:
    char m_data[16];
};

class CGMapAttributeFilter {
public:
    ~CGMapAttributeFilter();

private:
    char m_data[12];
};

class CGMapPerspectiveList {
public:
    ~CGMapPerspectiveList();

private:
    char m_data[16];
};

class CGMapTransition {
public:
    ~CGMapTransition();

private:
    char m_data[52];
};

class CGMapRouteList {
public:
    ~CGMapRouteList();

private:
    char m_data[32];
};

class CGMapSelectedList {
public:
    ~CGMapSelectedList();

private:
    char m_data[52];
};

class CGMapMotion {
public:
    ~CGMapMotion();

private:
    char m_data[36];
};

class CGMapRequestQueue {
public:
    ~CGMapRequestQueue();

private:
    char m_data[24];
};

class CGMapSurfaceMarkers {
public:
    ~CGMapSurfaceMarkers();

private:
    char m_data[24];
};

class CGMapSurfaceTexts {
public:
    ~CGMapSurfaceTexts();

private:
    char m_data[24];
};

class CGMapSurfaceIcons {
public:
    ~CGMapSurfaceIcons();

private:
    char m_data[104];
};

class CGMapSurfaceShapes {
public:
    ~CGMapSurfaceShapes();

private:
    char m_data[40];
};

class CGMapSurfaceRestrictions {
public:
    ~CGMapSurfaceRestrictions();

private:
    char m_data[32];
};

class CGMapObjectHandle {
public:
    ~CGMapObjectHandle();

private:
    char m_data[4];
};

class CGMapViewSurface {
public:
    ~CGMapViewSurface() {}

private:
    CGMapProjection m_projection;
    CGMapVisibleTileList m_tiles;
    char m_reservedScene[436 - 304];
    CGMapSurfaceMarkers m_markers;
    CGMapSurfaceTexts m_texts;
    CGMapSurfaceIcons m_icons;
    CGMapSurfaceShapes m_shapes;
    CGMapSurfaceRestrictions m_restrictions;
    char m_reservedObject[692 - 660];
    CGMapObjectHandle m_carObject;
};

class CGMapResponseList {
public:
    ~CGMapResponseList();

private:
    char m_data[16];
};

class CGMapResponseContainer {
public:
    ~CGMapResponseContainer() {}

private:
    void *m_receiver;
    CGMapResponseList m_responses;
};

struct CGMapViewWindow {
    int m_isValid;
    CGMapViewSurface *m_surface;
    char m_reserved[88];
};

class CGMapWindowProxy {
public:
    void releaseWindow(CGMapViewWindow &window) __asm__("FUN_080d1aac");
};

class CGMapWindowManagerClient : public CGMapWindowOwner, public CGMapWindowSubject {
public:
    ~CGMapWindowManagerClient();
    void release(CGMapViewWindow &window)
    {
        if (!m_proxy)
            hbAssertFailed(300, mapViewFile);
        else
            m_proxy->releaseWindow(window);
    }
    void clear()
    {
        delete m_idle;
        delete m_active;
    }
    virtual void windowEvent0();
    virtual void windowEvent1();
    virtual void windowEvent2();
    virtual void windowEvent3();
    virtual void windowEvent4();
    virtual void windowEvent5();
    virtual void windowEvent6();
    virtual void windowEvent7();
    virtual void windowEvent8();
    virtual void windowEvent9();
    virtual void windowEvent10();
    virtual void windowEvent11();
    virtual void windowEvent12();
    virtual void windowEvent13();
    virtual void windowEvent14();
    virtual void windowEvent15();
    virtual void windowEvent16();

protected:
    CGMapWindowProxy *m_proxy;
    int m_reservedState;
    void *m_listener;
    CGMapResponseContainer *m_idle;
    CGMapResponseContainer *m_active;
};

class CGMapView : public CGMapViewControl, public CHBObject, public CGMapWindowManagerClient, public CGMapCameraListener, public CGMapTransitionListener, public CGMapDrawListener, public CGMapProjectionListener, public CGMapLayerListener, public CGMapStyleListener, public CGMapFilterListener, public CGMapNameListener, public CGMapRouteListener, public CGMapMarkerListener, public CGMapSelectionObserver {
public:
    ~CGMapView();

private:
    void stop() __asm__("FUN_08d33d38");

    CGMapDrawCache m_drawCache;
    CGMapViewLoader m_viewLoader;
    char m_reserved2dc[0x2f0 - 0x2dc];
    CGMapStyleSet m_styleSet;
    char m_reservedc68[0xc88 - 0xc68];
    CGMapScene m_scene;
    char m_reserved994c[0x9984 - 0x994c];
    CGMapCameraControl m_cameraControl;
    char m_reserved9a14[0x9a38 - 0x9a14];
    CGMapVisibleTileList m_visibleTileList;
    CGMapRotatedRect m_rotatedRect;
    char m_reserved9aa0[0x9ab0 - 0x9aa0];
    CGMapJobQueue m_jobQueue;
    char m_reserved9abc[0x9ae0 - 0x9abc];
    CGMapLayerList m_layerList;
    char m_reserved9af0[0x9afc - 0x9af0];
    CGMapOverlay m_overlay;
    char m_reserved9b28[0x9b2c - 0x9b28];
    CGMapDrawTimer m_drawTimer;
    char m_reservedWindow[0x9b50 - 0x9b3c];
    CGMapViewWindow m_window;
    CGMapProjection m_projection;
    char m_reservedOffset[0x9cd4 - 0x9cc4];
    void *m_perspectives;
    char m_centerOffset[0x9ce8 - 0x9cd8];
    CGMapScaleList m_scaleList;
    char m_reserved9cf8[0x9d2c - 0x9cf8];
    CGMapAttributeFilter m_attributeFilter;
    char m_reserved9d38[0x9d60 - 0x9d38];
    CGMapPerspectiveList m_perspectiveList;
    CGMapTransition m_transition;
    char m_reserved9da4[0x9df0 - 0x9da4];
    CGMapRouteList m_routeList;
    CGMapRouteList m_routeList2;
    CGMapSelectedList m_selectedList;
    CGMapMotion m_motion;
    char m_reserved9e88[0x9e8c - 0x9e88];
    CGMapMotion m_motion2;
    char m_reserved9eb0[0x9ed8 - 0x9eb0];
    CGMapRequestQueue m_requestQueue;
    char m_reserved9ef0[0x9ef4 - 0x9ef0];
    CGMapRequestQueue m_requestQueue2;
};

CGMapView::~CGMapView()
{
    stop();
    m_jobQueue.cancel();
    m_jobQueue.wait();
    m_overlay.clear();
    m_perspectives = 0;
    delete m_window.m_surface;
    release(m_window);
    clear();
}
