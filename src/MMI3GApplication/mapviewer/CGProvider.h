#ifndef CGPROVIDER_H
#define CGPROVIDER_H

#pragma interface

extern "C" void *memset(void *dst, int value, unsigned size);

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGProvider_cpp[] __asm__("s_09a10f70");

class CHBMutex {
public:
    CHBMutex(int recursive, int shared);
    ~CHBMutex();

private:
    int m_0[2];
};

int lockMutex(CHBMutex *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutex *mutex) __asm__("FUN_0804bd28");

class CGMutexLock {
public:
    CGMutexLock(CHBMutex *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGMutexLock() { unlockMutex(m_mutex); }

private:
    CHBMutex *m_mutex;
};

struct CGMapPosition {
    CGMapPosition(double x) : m_x(x) {}
    CGMapPosition &operator=(const CGMapPosition &other)
    {
        m_x = other.m_x;
        return *this;
    }

    double m_x;
};

struct CGProviderClient {
    int m_id;
    void *m_client;
};

struct CGProviderConfig {
    int m_areas[5];
    int m_maxScale;
    int m_minScale;
    int m_style;
    int m_32;
    int m_mode;
};

class CGProviderNotifier;
class CGProviderMap;
class CGRouteListener;

struct CGProviderClientList {
    CGProviderClient &at(int index) __asm__("FUN_0933fb10");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGProviderClient *m_data;
    CGProviderClient m_default;
};

class CGPositionedArea;

class CGAreaHistory {
public:
    int add(const CGPositionedArea &area) __asm__("FUN_08d2c62c");
    int count() const { return m_count; }

    int m_count;
};

const CGMapPosition &positionOf(const CGAreaHistory &history, int index) __asm__("FUN_08d35678");
const CGMapPosition &positionOf(const CGPositionedArea &area, int index) __asm__("FUN_08d35678");

struct CGProviderPlace {
    CGProviderPlace() : m_kind(-18)
    {
        m_route[0] = 0;
        m_route[1] = 0;
        m_route[2] = 0;
        m_route[3] = 0;
    }
    CGProviderPlace &operator=(const CGProviderPlace &other)
    {
        m_route[0] = other.m_route[0];
        m_route[1] = other.m_route[1];
        m_route[2] = other.m_route[2];
        m_route[3] = other.m_route[3];
        m_kind = other.m_kind;
        return *this;
    }

    int m_route[4];
    char m_kind;
};

class CGProviderAccessor {
public:
    virtual ~CGProviderAccessor();
    virtual void v2();
    virtual int isEmpty() const;
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual unsigned count() const;
};

struct CGProviderSettings {
    int isVisible() const
    {
        if (!m_setting)
            hbAssertFailed(324, s_CGProvider_cpp);
        return *m_setting;
    }

    int *m_setting;
};

struct CGProviderRoute {
    int isReady() const { return m_accessor && !m_accessor->isEmpty(); }
    int hasPoints() const { return m_accessor && m_accessor->count(); }
    int isShown() const { return m_accessor && m_settings.isVisible(); }

    int m_0[4];
    CGProviderPlace m_place;
    int m_36[5];
    CGProviderAccessor *m_accessor;
    CGProviderSettings m_settings;
};

class CGProviderRoutes {
public:
    CGProviderRoutes(CGRouteListener *listener, CGProviderMap *map, CGProviderNotifier *notifier,
                     const CGProviderConfig &config);
    void start() __asm__("FUN_093464fc");
    ~CGProviderRoutes();
    void cancel() __asm__("FUN_093464e4");
    int firstVisible(CGProviderPlace &place) const
    {
        if (m_first && m_first->isReady() && m_first->hasPoints()) {
            if (m_first->isShown()) {
                place = m_first->m_place;
                return true;
            }
        }
        return false;
    }

    int m_0[7];
    CGProviderClientList m_clients;
    int m_48[4];
    CGAreaHistory m_history;
    int m_68[57];
    CGProviderRoute *m_first;
    int m_300[41];
};

struct CGProviderPoint {
    void set(int x, int y)
    {
        m_x = x;
        m_y = y;
    }
    CGProviderPoint() : m_x(0), m_y(0) {}
    CGProviderPoint(int x, int y) : m_x(x), m_y(y) {}
    CGProviderPoint(const CGProviderPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct CGProviderSize {
    CGProviderSize() : m_x(0), m_y(0) {}
    CGProviderSize(int x, int y) : m_x(x), m_y(y) {}
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct CGProviderCenter {
    CGProviderCenter() {}
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct CGProviderArea {
    CGProviderArea();
    CGProviderArea(const CGProviderPoint &origin, const CGProviderSize &size);
    CGProviderArea &operator=(const CGProviderArea &other) __asm__("FUN_080bbd40");
    int left() const { return m_origin.m_x; }
    int top() const { return m_origin.m_y; }
    const CGProviderSize &size() const { return m_size; }
    int width() const { return m_size.x(); }
    int height() const { return m_size.y(); }
    int right() const { return m_origin.m_x + m_size.x(); }
    int bottom() const { return m_origin.m_y + m_size.y(); }
    int operator==(const CGProviderArea &other) const __asm__("FUN_08d67eac");
    void setOrigin(const CGProviderPoint &point)
    {
        m_origin.m_x = point.m_x;
        m_origin.m_y = point.m_y;
    }

    CGProviderPoint m_origin;
    CGProviderSize m_size;
};

class CGProviderCamera {
public:
    CGProviderCamera();
    const CGProviderPoint &position() const __asm__("FUN_08d30c90");
    void setCenter(const CGProviderCenter &center) __asm__("FUN_08d30bc0");
    const CGProviderCenter &center() const { return m_center; }

    CGProviderCenter m_center;
    int m_16[2];
    short m_24;
    short m_26;
    float m_zoom;
};

struct CGProviderLabel {
    CGProviderLabel();
    ~CGProviderLabel();

    int m_0;
};

struct CGProviderSymbol {
    CGProviderLabel m_label;
    int m_4[7];
};

struct CGProviderFrame {
    CGProviderFrame() { memset(this, 0, sizeof(*this)); }
    void clear()
    {
        m_x = 0;
        m_y = 0;
        m_8 = 0;
        m_12 = 0;
        m_14 = 0;
    }

    int m_x;
    int m_y;
    int m_8;
    short m_12;
    short m_14;
};

struct CGProviderElement {
    CGProviderElement() : m_first(0), m_last(-1) { m_frame.clear(); }
    ~CGProviderElement() {}

    CGProviderPlace m_place;
    int m_first;
    int m_last;
    CGProviderFrame m_frame;
};

struct CGProviderRatio {
    CGProviderRatio(const CGProviderRatio &other);

    float m_x;
    float m_y;
};

class CGProviderView {
public:
    CGProviderRatio ratio() const __asm__("FUN_09335788");
    const CGProviderPoint &screen() const __asm__("FUN_09335774");
    const CGProviderPoint &topLeft() const __asm__("FUN_09335896");
    const CGProviderPoint &bottomRight() const __asm__("FUN_093358aa");
    float scale() const { return m_scale; }

    int m_0[40];
    int m_160;
    int m_164;
    int m_168[26];
    float m_scale;
};

class CGProviderBox {
public:
    CGProviderBox();
    ~CGProviderBox();
    void add(const CGProviderPoint &point) __asm__("FUN_09267e54");
    int minX() const { return m_minX; }
    int minY() const { return m_minY; }
    int maxX() const { return m_maxX; }
    int maxY() const { return m_maxY; }

    int m_0;
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
};

class CGProviderBitmap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int extent(CGProviderPoint &size, CGProviderPoint &hotspot, int state);
    int width() const __asm__("FUN_08d0f238");
    int height() const __asm__("FUN_08d0f248");
};

class CGProviderBitmaps {
public:
    int count() const __asm__("FUN_0926d930");
    CGProviderBitmap *at(int index, CGProviderPoint &hotspot) __asm__("FUN_0926d990");
    CGProviderBitmap *find(int kind, unsigned short number) __asm__("FUN_0926de0c");
};

class CGProviderMap {
public:
    CGProviderBitmaps &bitmaps() { return *(CGProviderBitmaps *)(m_0 + 752); }
    const CGProviderCamera &camera() const { return *(const CGProviderCamera *)(m_0 + 39352); }
    CGProviderView &view() { return *(CGProviderView *)(m_0 + 39856); }
    void setCamera(const CGProviderCamera &camera, int animate) __asm__("FUN_08d34bbc");
    void requestRedraw(int priority) __asm__("FUN_08d3a3e4");

private:
    char m_0[40400];
};

class CGProviderInterface {
public:
    virtual void v0();
    virtual void v1();
};

class CGProviderNotifier {
public:
    virtual void v0();
};

class CGProvider : public CGProviderInterface, public CGProviderNotifier {
public:
    CGProvider(CGProviderMap *map, CGRouteListener *listener, const CGProviderConfig &config);
    virtual ~CGProvider();
    void setElement(const CGProviderPlace &place, int first, int last, const CGProviderPoint &position) __asm__("FUN_0933e7fc");
    const CGProviderCamera &overviewCamera() __asm__("FUN_0933f820");
    void *findClient(int id) __asm__("FUN_0933fb48");
    void setArea(const CGPositionedArea &area) __asm__("FUN_0933fe74");
    bool hasVisibleRoute() __asm__("FUN_0933ee94");
    int visibleRoute(CGProviderPlace &place) __asm__("FUN_0933ef34");
    int currentElement(CGProviderPlace &place, int &first, int &last, CGProviderFrame *frame) const __asm__("FUN_0933e93c");
    int nextElement(CGProviderPlace &place, int &first, int &last, CGProviderFrame *frame) __asm__("FUN_0933e9cc");
    void zoomToBoxAndScale(const CGProviderArea &box, double scale) __asm__("FUN_0933f360");
    void zoomToRoutes() __asm__("FUN_0933f988");
    void zoomToRoutes(int fromCar, int keepScale) __asm__("FUN_0933fa3c");

private:
    float resolution() const
    {
        CGProviderRatio ratio = m_map->view().ratio();
        float resolution = ratio.m_x;
        CGProviderPoint screen = m_map->view().screen();
        return resolution / screen.x();
    }
    void updateArea() __asm__("FUN_0933fbc4");
    void updateViewport(const CGProviderArea &box, double scale) __asm__("FUN_0933f0ec");
    double overviewBoxAndScale(CGProviderArea &box, int fromCar) __asm__("FUN_0933f420");

    CGProviderMap *m_map;
    CGProviderRoutes m_routes;
    double m_maxScale;
    double m_minScale;
    CGMapPosition m_position;
    double m_scale;
    CGProviderCamera m_camera;
    int m_style;
    CGProviderArea m_viewport;
    int m_fromCar;
    CGProviderSymbol m_symbols[3];
    int m_isActive;
    CGProviderLabel m_label;
    int m_isChanged;
    int m_hasNext;
    CGProviderElement m_elements[2];
    int m_current;
    int m_mode;
    CHBMutex m_mutex;
};

#endif
