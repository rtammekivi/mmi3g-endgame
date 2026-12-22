/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CGMapRectC1ERK14CGMapRectPointS2_=0x080bc2a0 __fpscr_values=0x09a61230 */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_098349e0");

struct CGMapRectPoint {
    CGMapRectPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGMapRectPoint() {}
    int isEmpty() const { return !m_x || !m_y; }

    int m_x;
    int m_y;
};

struct CGMapRect {
    CGMapRect(const CGMapRectPoint &position, const CGMapRectPoint &size);
    int isEmpty() const { return m_size.isEmpty(); }

    CGMapRectPoint m_position;
    CGMapRectPoint m_size;
};

struct CGGeoPoint {
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct CGMapRegion {
    int m_0[7];
    float m_scale;
};

class CGMapMessageIds {
public:
    int count() const { return m_count; }
    const int &operator[](int index) const __asm__("FUN_080d3950");

private:
    int m_count;
};

class CGMapMessageLayer {
public:
    void setMessages(const CGMapMessageIds &ids) __asm__("FUN_0934da60");
};

struct CGMapViewport {
    CGGeoPoint m_center;
    char m_10[0x1e8];
};

class CGMapViewSettings {
public:
    const CGMapRect &area() const { return m_area; }

private:
    char m_0[0xa0];
    CGMapRect m_area;
};

class CGMapLayers {
public:
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[4];
};

class CGMapZoomLevels {
public:
    CGMapZoomLevels &operator=(const CGMapZoomLevels &other) __asm__("FUN_08d2c62c");
    int count() const { return m_count; }
    const double &operator[](int index) const __asm__("FUN_08d35678");
    double first() const { return count() ? operator[](0) : -1.0; }
    double last() const { return count() ? operator[](count() - 1) : -1.0; }

private:
    int m_count;
    int m_4[4];
};

class CGMapReadyListener {
    int m_0[2];
};

class CGMapReadyNotifier {
public:
    void add(CGMapReadyListener *listener) __asm__("FUN_09349420");

private:
    int m_0[8];
};

struct CGMapObjectBase {
    int m_0;
};

struct CGMapObject : CGMapObjectBase, CGMapReadyListener {
};

class CGMapDataLoader : public CGMapReadyListener {
public:
    void setZoomLevels(const CGMapZoomLevels &levels) __asm__("FUN_09262738");
    CGMapObject *object() { return &m_object; }

private:
    char m_8[0x304];
    CGMapObject m_object;
};

struct CGMapLayerBase {
    int m_0[12];
};

struct CGMapLayer : CGMapLayerBase, CGMapReadyListener {
};

class CGMapObjectFactory {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual CGMapObject *createObject();
};

class CGMapView {
public:
    void setZoomLevels(const CGMapZoomLevels &levels) { m_zoomLevels = levels; }
    CGMapObjectFactory *factory() const { return m_factory; }
    void setRegion(const CGMapRegion &region, int isAnimated) __asm__("FUN_08d34bbc");
    void setVisible(int isVisible, int isUpdated) __asm__("FUN_08d3b97c");
    const CGMapViewport &viewport() const { return m_viewport; }
    const CGMapViewSettings &settings() const { return m_settings; }

private:
    int m_0[77];
    CGMapObjectFactory *m_factory;
    char m_138[0x9880];
    CGMapViewport m_viewport;
    CGMapViewSettings m_settings;
    char m_9c60[0x88];
    CGMapZoomLevels m_zoomLevels;
};

class CGMapViewImpl {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void setArea(const CGMapRect &area);
    void showDestination(const CGGeoPoint &position, const unsigned &border) __asm__("FUN_08d46638");
    void showPositions(const CGGeoPoint &first, const CGGeoPoint &second, const unsigned &border,
                       const unsigned &minimumScale) __asm__("FUN_08d46714");
    void setMessageIds(const CGMapMessageIds &ids) __asm__("FUN_08d46850");
    void setVisible(const int &isVisible) __asm__("FUN_08d46fd8");
    void setZoomLevels(const CGMapZoomLevels &levels) __asm__("FUN_08d47190");

private:
    enum { StateReady = 2, StateActive = 3, DefaultWidth = 800, DefaultHeight = 480 };

    CGMapRegion regionAround(const CGGeoPoint &first, const CGGeoPoint &second, double factor,
                             unsigned border) __asm__("FUN_08d4641c");

    int m_4[29];
    CGMapLayers m_layers;
    int m_8c[131];
    CGMapReadyListener m_listener;
    CGMapView *m_view;
    CGMapMessageLayer *m_messages;
    CGMapLayer *m_layer;
    CGMapDataLoader *m_dataLoader;
    CGMapObject *m_object;
    int m_2b4[5];
    unsigned m_state;
    CGMapZoomLevels m_zoomLevels;
    int m_2e0;
    CGMapReadyNotifier m_readyNotifier;
    int m_isVisible;
};

extern const CHBTraceInfo traceShowDestination __asm__("d_09d0ef44");
extern const CHBTraceInfo traceShowPositions __asm__("d_09d0ee84");
extern const CHBTraceInfo traceSetMessageIds __asm__("d_09d0ee48");
extern const CHBTraceInfo traceSetVisible __asm__("d_09d0f004");
extern const CHBTraceInfo traceSetZoomLevels __asm__("d_09d0ef98");
extern const char s_destinationPosition[] __asm__("s_09835564");
extern const char s_positions[] __asm__("s_098355a8");
extern const char s_messageIds[] __asm__("s_09835604");
extern const char s_messageId[] __asm__("s_09835610");
extern const char s_visible[] __asm__("s_09834e4c");
extern const char s_zoomLevels[] __asm__("s_098357f0");
extern const char s_mapReady[] __asm__("s_09835844");

enum { TRACE_INFO = 8 };

void CGMapViewImpl::showDestination(const CGGeoPoint &position, const unsigned &border)
{
    CHBTrace trace(&traceShowDestination);
    trace.info(s_destinationPosition, position.x(), position.y(), border);
    if (!m_layers.count())
        hbAssertFailed(1518, s_file);
    if (!(m_state == StateReady || m_state == StateActive))
        hbAssertFailed(1519, s_file);
    CGMapRegion region = regionAround(m_view->viewport().m_center, position, 1.05, border);
    m_view->setRegion(region, 0);
}

void CGMapViewImpl::showPositions(const CGGeoPoint &first, const CGGeoPoint &second, const unsigned &border,
                                  const unsigned &minimumScale)
{
    CHBTrace trace(&traceShowPositions);
    trace.info(s_positions, first.x(), first.y(), second.x(), second.y(), border);
    if (!m_layers.count())
        hbAssertFailed(945, s_file);
    if (!(m_state == StateReady || m_state == StateActive))
        hbAssertFailed(946, s_file);
    CGMapRegion region = regionAround(first, second, 1.05, border);
    if (minimumScale && region.m_scale < minimumScale)
        region.m_scale = minimumScale;
    m_view->setRegion(region, 0);
}

void CGMapViewImpl::setMessageIds(const CGMapMessageIds &ids)
{
    CHBTrace trace(&traceSetMessageIds);
    if (trace.isEnabled(TRACE_INFO)) {
        trace.info(s_messageIds, ids.count());
        for (int i = 0; i < ids.count(); i++)
            trace.info(s_messageId, ids[i]);
    }
    if (!m_messages)
        hbAssertFailed(2654, s_file);
    else
        m_messages->setMessages(ids);
}

void CGMapViewImpl::setVisible(const int &isVisible)
{
    CHBTrace trace(&traceSetVisible);
    trace.info(s_visible, isVisible);
    if (!m_layers.count())
        hbAssertFailed(1150, s_file);
    m_isVisible = isVisible;
    if (m_view->settings().area().isEmpty())
        setArea(CGMapRect(CGMapRectPoint(0, 0), CGMapRectPoint(DefaultWidth, DefaultHeight)));
    m_view->setVisible(isVisible, 1);
}

void CGMapViewImpl::setZoomLevels(const CGMapZoomLevels &levels)
{
    CHBTrace trace(&traceSetZoomLevels);
    trace.info(s_zoomLevels, levels.count(), levels.first(), levels.last());
    if (!m_dataLoader) {
        hbAssertFailed(1471, s_file);
    } else {
        trace.info(s_mapReady, m_layers.count());
        m_dataLoader->setZoomLevels(levels);
    }
    m_zoomLevels = levels;
    m_view->setZoomLevels(m_zoomLevels);
    m_readyNotifier.add(&m_listener);
    if (m_layer)
        m_readyNotifier.add(m_layer);
    if (m_object)
        m_readyNotifier.add(m_object);
    CGMapObject *object = m_view->factory()->createObject();
    if (object)
        m_readyNotifier.add(object);
    if (m_dataLoader) {
        m_readyNotifier.add(m_dataLoader->object());
        m_readyNotifier.add(m_dataLoader);
    }
}
