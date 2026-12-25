/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGMapViewImplC1EP16IGMapViewFactory=0x08d44824 _ZTV13CGMapViewImpl=0x098344ec _ZTV20IMapViewTimeListener=0x09830b98 _ZN17CGMapViewImplBaseC2Ev=0x08d28fe8 _ZN9CHBObjectC2Ev=0x08075388 _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN20IMapViewZoomListenerC2Ev=0x093522c4 _ZN22IMapViewRegionListenerC2Ev=0x0935f0a8 _ZN21IMapViewInputListenerC2Ev=0x0927e0a4 _ZN17CGMapWindowClientC2Ev=0x08d214e0 _ZN7CHBListIdEC1Ei=0x08d36164 _ZN16CGMapHydraClientC1Ev=0x093492a4 _ZN16CGMapViewDevicesC1EP13CGMapRendererPvP15CGMapStyleStoreP17CGMapTileListenerP17CGMapAreaListener=0x08d33c7e _ZN17CGDrawTilePointerD1Ev=0x0925a654 _ZN14CGDrawPoiStateD1Ev=0x08123058 _ZN16CGDrawTargetListD1Ev=0x08d33c3c _ZN15CGDrawPlaceListD1Ev=0x08d33c14 _ZN20CGDrawTileObjectListD1Ev=0x08d33bec _ZN17CGDrawSegmentListD1Ev=0x08d33bc4 _ZN20CGMapVisibleTileListD1Ev=0x08d35ca0 _ZN15CGMapProjectionD1Ev=0x09334d18 _ZN16CGMapDrawSurfaceC1ERK15CGMapProjectionRK20CGMapVisibleTileListiP13CGMapRendererPvRK13CGCarPositionP17CGMapTileListenerP17CGMapAreaListeneriiS8_S8_S8_S8_S8_S8_iRK13CGMapPositionS8_=0x093396b8 */

#include "CHBList.h"
#include "CHBTrace.h"

#pragma interface

extern "C" void *memcpy(void *to, const void *from, unsigned size);

extern const CHBTraceInfo traceCreate __asm__("d_09d0eda0");
extern const char s_timerName[] __asm__("s_098352b4");

class CGMapViewImplBase {
public:
    CGMapViewImplBase();
    virtual ~CGMapViewImplBase();
    virtual void request0();
    virtual void request1();
    virtual void request2();
    virtual void request3();
    virtual void request4();
    virtual void request5();
    virtual void request6();
    virtual void request7();
    virtual void request8();
    virtual void request9();
    virtual void request10();
    virtual void request11();
    virtual void request12();
    virtual void request13();
    virtual void request14();
    virtual void request15();
    virtual void request16();
    virtual void request17();
    virtual void request18();
    virtual void request19();
    virtual void request20();
    virtual void request21();
    virtual void request22();
    virtual void request23();
    virtual void request24();
    virtual void request25();
    virtual void request26();
    virtual void request27();
    virtual void request28();
    virtual void request29();
    virtual void request30();
    virtual void request31();
    virtual void request32();
    virtual void request33();
    virtual void request34();
    virtual void request35();
    virtual void request36();
    virtual void request37();
    virtual void request38();
    virtual void request39();
    virtual void request40();
    virtual void request41();
    virtual void request42();
    virtual void request43();
    virtual void request44();
    virtual void request45();
    virtual void request46();
    virtual void request47();
    virtual void request48();
    virtual void request49();
    virtual void request50();
    virtual void request51();
    virtual void request52();
    virtual void request53();
    virtual void request54();
    virtual void request55();
    virtual void request56();
    virtual void request57();
    virtual void request58();
    virtual void request59();
    virtual void request60();
    virtual void request61();
    virtual void request62();
    virtual void request63();
    virtual void request64();
    virtual void request65();
    virtual void request66();
    virtual void request67();
    virtual void request68();
    virtual void request69();
    virtual void request70();
    virtual void request71();
    virtual void request72();
    virtual void request73();
    virtual void request74();
    virtual void request75();
    virtual void request76();
    virtual void request77();
    virtual void request78();
    virtual void request79();
    virtual void request80();
    virtual void request81();
    virtual void request82();
    virtual void request83();
    virtual void request84();
    virtual void request85();
    virtual void request86();
    virtual void request87();
    virtual void request88();
    virtual void request89();
    virtual void request90();
    virtual void request91();
    virtual void request92();
    virtual void request93();
    virtual void request94();
    virtual void request95();
    virtual void request96();
    virtual void request97();
    virtual void request98();
    virtual void request99();
    virtual void request100();
    virtual void request101();
    virtual void request102();
    virtual void request103();
    virtual void request104();
    virtual void request105();
    virtual void request106();
    virtual void request107();
    virtual void request108();
    virtual void request109();
    virtual void request110();
    virtual void request111();
    virtual void request112();
    virtual void request113();
    virtual void request114();
    virtual void request115();
    virtual void request116();
    virtual void request117();
    virtual void request118();
    virtual void request119();
    virtual void request120();
    virtual void request121();
    void setPosition(int position) __asm__("FUN_08d2a430");
    void setMapAvailable(int isAvailable) __asm__("FUN_08d2a618");

private:
    char m_4[612];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    char m_4[16];
};

class CSGNavAppEventListener {
public:
    CSGNavAppEventListener();
    virtual ~CSGNavAppEventListener();
    virtual void onEvent();

private:
    char m_4[12];
};

class IMapViewZoomListener {
public:
    IMapViewZoomListener();
    virtual ~IMapViewZoomListener();
    virtual void onZoom();
};

class IMapViewRegionListener {
public:
    IMapViewRegionListener();
    virtual ~IMapViewRegionListener();
    virtual void onRegion();
};

class IMapViewInputListener {
public:
    IMapViewInputListener();
    virtual ~IMapViewInputListener();
    virtual void onInput0();
    virtual void onInput1();
    virtual void onInput2();
    virtual void onInput3();
    virtual void onInput4();
    virtual void onInput5();
    virtual void onInput6();
};

class IMapViewTimeListener {
public:
    virtual void onTime();
};

class CGMapWindowClient {
public:
    CGMapWindowClient();
    virtual ~CGMapWindowClient();
};

class CGMapController {
public:
    virtual ~CGMapController();
};

class CGMapLayer {
public:
    virtual void draw();
    virtual ~CGMapLayer();
};

struct CGCarPosition {
    int m_values[4];
};

struct CGMapPosition {
    int m_values[4];
};

class CGMapTileListener;
class CGMapAreaListener;
class CGMapViewState;
class CGMapDrawSurface;

class CGMapStyleListeners {
public:
    void append(void *listener) __asm__("FUN_092614d0");
};

class CGMapRenderer {
public:
    CGMapStyleListeners &listeners() { return m_listeners; }

private:
    char m_reserved[988];
    CGMapStyleListeners m_listeners;
};

class CGMapStyleStore {
public:
    int direction() const { return m_direction; }

private:
    int m_reserved;
    int m_direction;
};

struct CGMapViewDevices {
    CGMapViewDevices(CGMapRenderer *renderer, void *pool, CGMapStyleStore *styles, CGMapTileListener *tileListener,
                     CGMapAreaListener *areaListener);

    CGMapRenderer *m_renderer;
    void *m_pool;
    CGMapStyleStore *m_styles;
    CGMapTileListener *m_tileListener;
    CGMapAreaListener *m_areaListener;
};

struct CGMapProjection {
    ~CGMapProjection();

    char m_data[276];
};

struct CGMapVisibleTileList {
    ~CGMapVisibleTileList();

    int m_values[6];
};

struct CGDrawSegmentList {
    ~CGDrawSegmentList();

    int m_values[6];
};

struct CGDrawTileObjectList {
    ~CGDrawTileObjectList();

    int m_values[6];
};

struct CGDrawPlaceList {
    ~CGDrawPlaceList();

    int m_values[8];
};

struct CGDrawTargetList {
    ~CGDrawTargetList();

    int m_values[8];
};

struct CGDrawPoiState {
    ~CGDrawPoiState();

    int m_values[8];
};

struct CGDrawTilePointer {
    ~CGDrawTilePointer();

    void *m_content;
};

class CGMapDrawSurface {
public:
    CGMapDrawSurface(const CGMapProjection &projection, const CGMapVisibleTileList &tiles, int area,
                     CGMapRenderer *renderer, void *pool, const CGCarPosition &car, CGMapTileListener *tileListener,
                     CGMapAreaListener *areaListener, int direction, int drawnTiles, void *names, void *labels, void *routes,
                     void *styles, void *frames, void *content, int isFollowing, const CGMapPosition &centerOffset, void *display);
    ~CGMapDrawSurface() {}

private:
    CGMapProjection m_projection;
    CGMapVisibleTileList m_tiles;
    char m_reservedState[436 - 300];
    CGDrawSegmentList m_segments;
    CGDrawTileObjectList m_tileObjects;
    CGDrawPlaceList m_places;
    char m_reservedJobs[588 - 516];
    CGDrawTargetList m_targets;
    char m_reservedTargets[8];
    CGDrawPoiState m_pois;
    char m_reservedPois[692 - 660];
    CGDrawTilePointer m_carTile;
    int m_motion[6];
};

class IGMapNames {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void reserved35();
    virtual void reserved36();
    virtual void reserved37();
    virtual void reserved38();
    virtual void reserved39();
    virtual void reserved40();
    virtual void reserved41();
    virtual void reserved42();
    virtual void reserved43();
    virtual void reserved44();
    virtual void reserved45();
    virtual void reserved46();
    virtual void reserved47();
    virtual void reserved48();
    virtual void reserved49();
    virtual void reserved50();
    virtual void reserved51();
    virtual void framesCreated(void *frames);
    virtual void surfaceCreated(CGMapDrawSurface *surface);
    virtual void reserved54();
    virtual void reserved55();
    virtual void reserved56();
    virtual void reserved57();
    virtual void reserved58();
    virtual void reserved59();
    virtual void reserved60();
    virtual void reserved61();
    virtual void reserved62();
    virtual void reserved63();
    virtual CGMapAreaListener *areaListener();
};

class CGMapWindowControl {
public:
    void setClient(CGMapWindowClient *client) __asm__("FUN_08d21624");

private:
    char m_reserved[128];
};

class CGMapZoomSubject {
public:
    void addListener(IMapViewZoomListener *listener) __asm__("FUN_08d20cf8");

private:
    char m_reserved[28];
};

class CGMapView : public CGMapController {
public:
    void setInputListener(IMapViewInputListener *listener) __asm__("FUN_08d34714");
    void setRegionListener(IMapViewRegionListener *listener) __asm__("FUN_08d38e88");
    void setState(CGMapViewState *state) { m_state = state; }
    CGMapWindowControl &window() { return m_window; }
    CGMapZoomSubject &zoom() { return m_zoom; }
    CGMapZoomSubject &scale() { return m_scale; }
    IGMapNames *names() const { return m_names; }
    void setDevices(const CGMapViewDevices &devices)
    {
        memcpy(&m_devices, &devices, sizeof(m_devices));
        if (m_surface) {
            delete m_surface;
            m_surface = 0;
        }
        if (m_devices.m_renderer && m_devices.m_pool && m_devices.m_styles) {
            int direction = m_devices.m_styles->direction();
            m_surface = new CGMapDrawSurface(m_projection, m_tiles, m_area, m_devices.m_renderer, m_devices.m_pool, m_car,
                                             m_devices.m_tileListener, m_devices.m_areaListener, direction, m_drawnTiles, m_names,
                                             &m_labels, &m_routes, &m_styles, &m_frames, this, m_zoomKind == 3, m_centerOffset, &m_display);
            m_devices.m_renderer->listeners().append(&m_styleListener);
            m_devices.m_renderer->listeners().append(&m_layerListener);
            m_names->surfaceCreated(m_surface);
            m_names->framesCreated(&m_frames);
        }
    }

private:
    char m_reserved0[32];
    CGMapWindowControl m_window;
    int m_layerListener;
    char m_reserved1[140];
    IGMapNames *m_names;
    int m_labels;
    char m_reserved2[416];
    CGMapViewDevices m_devices;
    int m_routes;
    char m_reserved3[2452];
    int m_frames;
    char m_reserved4[36084];
    int m_drawnTiles;
    char m_reserved5[16];
    int m_styleListener;
    char m_reserved6[160];
    CGMapVisibleTileList m_tiles;
    int m_area;
    char m_reserved7[168];
    int m_styles;
    char m_reserved8[84];
    CGMapDrawSurface *m_surface;
    char m_reserved9[8];
    CGCarPosition m_car;
    char m_reserved10[64];
    CGMapProjection m_projection;
    char m_reserved11[16];
    CGMapViewState *m_state;
    CGMapPosition m_centerOffset;
    char m_reserved12[28];
    int m_zoomKind;
    char m_reserved13[388];
    int m_display;
    char m_reserved14[72];
    CGMapZoomSubject m_scale;
    CGMapZoomSubject m_zoom;
};

class IGMapViewFactory {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual CGMapView *createView(int names);
    virtual CGMapController *createPool();
    virtual CGMapController *createStyles(CGMapView *view);
    virtual CGMapLayer *createRenderer(CGMapView *view);
    virtual CGMapLayer *createTileListener();
    virtual CGMapController *createMessages(CGMapView *view);
    virtual CGMapController *createTraces(CGMapView *view);
    virtual CGMapController *createInput(CGMapView *view);
    virtual int createNames();
    virtual CGMapViewState *createState();
    virtual CGMapController *createCommands(CGMapView *view, CGMapLayer *renderer, int interval, int steps);
};

class CGMapTimer {
public:
    static CGMapTimer *create(const char *name) __asm__("FUN_08105b50");
    void request(unsigned id, CSGNavAppEventListener *listener) __asm__("FUN_08105c50");
};

class CGMapHydraClient {
public:
    CGMapHydraClient();

private:
    int m_data[8];
};

struct CGMapNameItem {
    CGMapNameItem() : m_x(0), m_y(0), m_id(0), m_iconId(0), m_state(0), m_isHighlighted(0) {}

    int m_x;
    int m_y;
    unsigned short m_id;
    unsigned short m_iconId;
    int m_state;
    int m_isHighlighted;
};

class CGMapViewImpl : public CGMapViewImplBase,
                      public CHBObject,
                      public CSGNavAppEventListener,
                      public IMapViewZoomListener,
                      public IMapViewRegionListener,
                      public IMapViewInputListener,
                      public IMapViewTimeListener,
                      public CGMapWindowClient {
public:
    CGMapViewImpl(IGMapViewFactory *factory);
    virtual ~CGMapViewImpl();

private:
    CGMapView *m_view;
    CGMapController *m_pool;
    CGMapController *m_styles;
    CGMapLayer *m_renderer;
    CGMapLayer *m_tileListener;
    CGMapController *m_messages;
    CGMapController *m_traces;
    CGMapController *m_input;
    CGMapViewState *m_state;
    CGMapController *m_commands;
    int m_viewMode;
    CHBList<double> m_zoomLevels;
    CGMapTimer *m_timer;
    CGMapHydraClient m_hydra;
    int m_isMoving;
    int m_isScaling;
    int m_isMapAvailable;
    CGMapNameItem m_names[10];
    unsigned m_nameCount;
    unsigned short m_visibleNameCount;
    int m_nameMode;
};

CGMapViewImpl::CGMapViewImpl(IGMapViewFactory *factory)
    : m_view(factory->createView(factory->createNames())), m_pool(factory->createPool()), m_styles(factory->createStyles(m_view)),
      m_renderer(factory->createRenderer(m_view)), m_tileListener(factory->createTileListener()),
      m_messages(factory->createMessages(m_view)), m_traces(factory->createTraces(m_view)), m_input(factory->createInput(m_view)),
      m_state(factory->createState()), m_commands(factory->createCommands(m_view, m_renderer, 100, 20)), m_viewMode(2),
      m_zoomLevels(0), m_timer(CGMapTimer::create(s_timerName)), m_isMoving(0), m_isScaling(0), m_isMapAvailable(0), m_nameCount(0),
      m_visibleNameCount(-1), m_nameMode(0)
{
    CHBTrace trace(&traceCreate);
    m_view->setState(m_state);
    m_view->setInputListener(this);
    m_view->window().setClient(this);
    m_view->setRegionListener(this);
    m_view->zoom().addListener(this);
    m_view->scale().addListener(this);
    CGMapViewDevices devices((CGMapRenderer *)m_renderer, m_pool, (CGMapStyleStore *)m_styles, (CGMapTileListener *)m_tileListener,
                             m_view->names()->areaListener());
    m_view->setDevices(devices);
    if (m_timer)
        m_timer->request(0xc0000024, this);
    m_names[0].m_id = 0;
    setPosition(0);
    setMapAvailable(0);
}
