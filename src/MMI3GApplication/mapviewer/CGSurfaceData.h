#ifndef CGSURFACEDATA_H
#define CGSURFACEDATA_H

#pragma interface

#include "CGSyncMutex.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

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

struct CGSurfacePoint {
    CGSurfacePoint()
    {
        m_v[0] = 0;
        m_v[1] = 0;
    }
    CGSurfacePoint(int x, int y)
    {
        m_v[0] = x;
        m_v[1] = y;
    }
    ~CGSurfacePoint() {}
    CGSurfacePoint &operator=(const CGSurfacePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int &x() { return m_v[0]; }
    int &y() { return m_v[1]; }
    int x() const { return m_v[0]; }
    int y() const { return m_v[1]; }

    union {
        struct {
            int m_x;
            int m_y;
        };
        int m_v[2];
    };
};

struct CGSurfaceCorner {
    int m_x;
    int m_y;
};

struct CGSurfaceArea {
    CGSurfaceArea();
    CGSurfaceArea(const CGSurfacePoint &corner, const CGSurfacePoint &size);
    CGSurfaceArea(const CGSurfaceArea &other);
    ~CGSurfaceArea() {}
    CGSurfaceArea &operator=(const CGSurfaceArea &other) __asm__("FUN_080bbd40");
    CGSurfaceArea &intersect(const CGSurfaceArea &other) __asm__("FUN_08d51ac0");
    int right() const { return m_corner.x() + m_size.x(); }
    int bottom() const { return m_corner.y() + m_size.y(); }
    bool isEmpty() const { return m_size.x() == 0 || m_size.y() == 0; }
    CGSurfaceArea &normalize() __asm__("FUN_080bc260");
    void setCorner(int x, int y)
    {
        m_corner.m_x = x;
        m_corner.m_y = y;
    }
    void setSize(const CGSurfacePoint &size)
    {
        m_size = size;
        normalize();
    }

    CGSurfacePoint m_corner;
    CGSurfacePoint m_size;
};

struct CGSurfaceBox {
    CGSurfaceBox() {}

    CGSurfaceCorner m_first;
    CGSurfaceCorner m_last;
};

struct CGSurfaceTile {
    int operator==(const CGSurfaceTile &other) const { return m_x == other.m_x && m_y == other.m_y; }

    int m_x;
    int m_y;
};

struct CGSurfaceTileList {
    CGSurfaceTileList();
    ~CGSurfaceTileList();
    const CGSurfaceTile &at(int index) const __asm__("FUN_08c84ebc");
    CGSurfaceTile &item(int index) __asm__("FUN_08c8fbb0");
    CGSurfaceTileList &operator=(const CGSurfaceTileList &other) __asm__("FUN_08c89d84");
    int operator==(const CGSurfaceTileList &other) const __asm__("FUN_093478c0");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGSurfaceTile *m_data;
    CGSurfaceTile m_default;
};

struct CGSurfaceRequest {
    CGSurfaceRequest() : m_layer(0), m_container(0) {}
    CGSurfaceRequest(const unsigned &layer, const unsigned long long &container) : m_layer(layer), m_container(container) {}
    void set(const unsigned &layer, const unsigned long long &container)
    {
        m_layer = layer;
        m_container = container;
    }
    unsigned layer() const { return m_layer; }
    unsigned long long container() const { return m_container; }
    int operator==(const CGSurfaceRequest &other) const
    {
        return m_layer == other.m_layer && m_container == other.m_container;
    }

    unsigned m_layer;
    unsigned long long m_container;
};

struct CGSurfaceRequestList {
    CGSurfaceRequestList();
    ~CGSurfaceRequestList();
    CGSurfaceRequest &at(int index) __asm__("FUN_08d13678");
    void remove(int first, int last) __asm__("FUN_08d145a0");
    void insert(int index, int n, const CGSurfaceRequest *requests) __asm__("FUN_08d15cf8");
    void append(const CGSurfaceRequest &request) { insert(m_count, 1, &request); }
    void resize(int n, const CGSurfaceRequest &fill = CGSurfaceRequest()) __asm__("FUN_08d143a4");
    void clear() { resize(0, CGSurfaceRequest()); }
    void removeLast() __asm__("FUN_09346ecc");
    int find(const CGSurfaceRequest &request) const __asm__("FUN_093485a4");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGSurfaceRequest *m_data;
    CGSurfaceRequest m_default;
};

struct CGSurfaceContainer {
    const CGSurfaceRequest &request() const { return m_request; }

    CGSurfaceRequest m_request;
    int m_12[6];
};

struct CGSurfaceContainerList {
    const CGSurfaceContainer &at(int index) const __asm__("FUN_08c84368");
    int count() const { return m_count; }

    int m_count;
};

struct CGSurfaceImageSize {
    unsigned short m_width;
    unsigned short m_height;
};

class CGSurfaceAccessor {
public:
    virtual ~CGSurfaceAccessor();
    virtual void v2();
    virtual void v3();
    virtual int type() const;
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual CGSurfaceAccessor *surface();
    virtual unsigned long long container() const;
    virtual void getBox(CGSurfaceBox &box) const;
    virtual void getSize(CGSurfaceImageSize &size) const;
    virtual void v17();
    virtual int pixelFormat() const;
    virtual int level() const;
    virtual const void *pixels() const;
};

class CGSurfaceTexture {
public:
    CGSurfaceTexture(const CGSurfaceRequest &request, CGSurfaceAccessor *accessor, int isVisible, int flags);
    ~CGSurfaceTexture();
    void releaseAccessor() __asm__("FUN_09348fe8");
    unsigned texture() const __asm__("FUN_09348f9c");
    void setTexture(unsigned texture) __asm__("FUN_09348f64");
    int flags() const __asm__("FUN_09349018");
    CGSurfaceAccessor *accessor() const { return m_accessor; }
    unsigned char level() const { return m_level; }
    const CGSurfaceArea &area() const { return m_area; }
    unsigned layer() const { return m_request.m_layer; }
    unsigned long long container() const { return m_request.m_container; }
    const CGSurfaceRequest &request() const { return m_request; }
    int isVisible() const { return m_isVisible; }
    int hasTexture() const { return m_texture != 0; }

    CGSurfaceTexture *m_next;
    CGSurfaceTexture *m_previous;
    CGSurfaceRequest m_request;
    CGSurfaceAccessor *m_accessor;
    signed char m_level;
    int m_texture;
    int m_isVisible;
    CGSurfaceArea m_area;
    int m_flags;
};

enum {
    WithAccessor = 1,
    WithoutAccessor = 2,
    WithTexture = 4,
    WithoutTexture = 8,
    Visible = 16,
    Invisible = 32
};

class CGSurfaceTextureIterator {
public:
    CGSurfaceTextureIterator(unsigned filter, CGSurfaceTexture *first);
    ~CGSurfaceTextureIterator();
    int next() __asm__("FUN_09348b3c");
    CGSurfaceTexture *current() const __asm__("FUN_09348c18");

private:
    unsigned m_filter;
    CGSurfaceTexture *m_next;
    CGSurfaceTexture *m_current;
};

class CGSurfaceTextureContainer {
public:
    CGSurfaceTextureContainer();
    ~CGSurfaceTextureContainer();
    CGSurfaceTextureIterator textures(unsigned filter) const __asm__("FUN_09348b18");
    unsigned count() const __asm__("FUN_093487e8");
    int contains(const CGSurfaceRequest &request) const __asm__("FUN_09348714");
    void addSurfaceTexture(const CGSurfaceRequest &request, CGSurfaceAccessor *accessor, int flags) __asm__("FUN_093485fc");
    void deleteElement(CGSurfaceTexture *texture) __asm__("FUN_09348880");
    void markUsed(CGSurfaceTexture *texture) __asm__("FUN_09348a08");
    CGSurfaceTexture *leastRecentlyUsed() __asm__("FUN_093489ac");
    void setVisible(const CGSurfaceContainerList *containers) __asm__("FUN_09348cac");

private:
    CGSurfaceTexture *m_first;
    CGSurfaceTexture *m_last;
    int m_count;
    CGSurfaceRequestList m_visible;
    mutable CGSyncMutex m_mutex;
};

struct CGSurfaceHydraEvent {
    unsigned code() const { return m_event; }

    int m_type;
    unsigned m_event;
};

class CGSurfaceData;

extern const char surfaceDataSource[] __asm__("s_09a12b7c");

class CGSurfaceHydraClient {
public:
    virtual void processEvent(const CGSurfaceHydraEvent *event) = 0;
};

class CGSurfaceHydraListener {
public:
    virtual void setHydra(class CGSurfaceHydra *hydra) = 0;
};

class CHBTimerClient {
public:
    CHBTimerClient();
    virtual ~CHBTimerClient();
    virtual void processTimerEvent() = 0;

private:
    int m_4[3];
};

class CGSurfaceDataResponseHandler : public CGSurfaceHydraClient {
public:
    CGSurfaceDataResponseHandler(CGSurfaceData *data);
    const CGSurfaceRequest &request() const { return m_request; }
    void setRequest(const CGSurfaceRequest &request, int flags)
    {
        m_request = request;
        m_flags = flags;
    }
    virtual void processEvent(const CGSurfaceHydraEvent *event) __asm__("FUN_0934844c");
    virtual ~CGSurfaceDataResponseHandler();

    CGSurfaceRequest m_request;
    CGSurfaceData *m_data;
    int m_flags;
};

class CGPointerListBase {
public:
    CGPointerListBase();
    ~CGPointerListBase();

    int m_count;
    int m_capacity;
    CGSurfaceDataResponseHandler **m_data;
};

struct CGSurfaceHandlerList : CGPointerListBase {
    CGSurfaceHandlerList() : m_default(0) {}
    CGSurfaceDataResponseHandler *&at(int index) __asm__("FUN_0805f3e4");
    void removeLast() __asm__("FUN_0805f304");
    void insert(int index, int n, CGSurfaceDataResponseHandler *const *handlers) __asm__("FUN_0805f480");
    void append(CGSurfaceDataResponseHandler *handler) { insert(m_count, 1, &handler); }
    int count() const { return m_count; }

    CGSurfaceDataResponseHandler *m_default;
};

class CGSurfaceTimer {
public:
    CGSurfaceTimer(CHBTimerClient *client);
    ~CGSurfaceTimer();
    int isRunning() const { return m_id != 0; }
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[3];
    int m_id;
};

class CGSurfaceLayer {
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
    virtual int level() const;

    unsigned m_id;
};

class CGSurfaceLayerSource {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual CGSurfaceLayer *surfaceLayer();
};

struct CGSurfaceLayerSources {
    CGSurfaceLayerSource *&at(int index) __asm__("FUN_0807193c");
    int count() const { return m_count; }

    int m_count;
    int m_values[3];
};

struct CGSurfaceResult {
    CGSurfaceAccessor *takeAccessor()
    {
        CGSurfaceAccessor *accessor = m_accessor;
        m_accessor = 0;
        m_isTaken = 1;
        return accessor;
    }

    int m_0[11];
    CGSurfaceAccessor *m_accessor;
    int m_isTaken;
    CGSurfaceContainerList *m_containers;
    int m_state;
};

class CGSurfaceHydra {
public:
    void removeListener(unsigned events, CGSurfaceHydraClient *client) __asm__("FUN_08c86534");
    void release(CGSurfaceAccessor *accessor) __asm__("FUN_08c83e8c");
    void start(CGSurfaceDataResponseHandler *handler, unsigned layer, unsigned long long container) __asm__("FUN_08c83da0");
    void requestContainers(CGSurfaceData *data, unsigned layer, const CGSurfaceTileList &area) __asm__("FUN_08c84eec");
    CGSurfaceResult &result() { return m_result; }
    int hasContainers() const { return (m_result.m_state == 2) & (m_result.m_containers != 0); }
    int hasLayers() const { return m_layerState == 2; }
    const CGSurfaceContainerList *containers() const
    {
        return m_result.m_containers;
    }
    CGSurfaceLayerSources &layers() { return m_layers; }

    char m_0[4220];
    CGSurfaceResult m_result;
    int m_4280[2];
    CGSurfaceLayerSources m_layers;
    int m_layerState;
};

struct CGSurfaceSignal {
    CGSurfaceSignal() : m_target(0) {}
    void post() __asm__("FUN_09347e90");

    int m_target;
};

class CGSurfaceData : public CGSurfaceHydraClient, public CGSurfaceHydraListener, public CHBTimerClient {
public:
    CGSurfaceData(unsigned tileLimit);
    virtual void processEvent(const CGSurfaceHydraEvent *event) __asm__("FUN_09347d30");
    virtual ~CGSurfaceData();
    virtual void setHydra(CGSurfaceHydra *hydra);
    virtual void processTimerEvent();
    bool checkTileLimit() __asm__("FUN_09346e50");
    void freeObsoleteAccessors() __asm__("FUN_09346ee8");
    void startTimer() __asm__("FUN_09347000");
    void stopTimer() __asm__("FUN_0934701c");
    void setArea(const CGSurfaceTileList &area, unsigned char level) __asm__("FUN_093478ec");
    void requestContainersInArea() __asm__("FUN_09347520");
    void cancelRequests(unsigned layer) __asm__("FUN_09347648");
    void processLayerUpdate() __asm__("FUN_093476f0");
    void processContainersInArea() __asm__("FUN_09347bc4");
    void processContainerRequestError(CGSurfaceDataResponseHandler *handler) __asm__("FUN_093479f0");
    void processContainer(CGSurfaceDataResponseHandler *handler) __asm__("FUN_09347ecc");
    void requestNext() __asm__("FUN_09347048");

private:
    CGSurfaceData *self() __asm__("FUN_09346de8") __attribute__((const));
    int isConnected() const
    {
        if (!m_hydra) {
            hbAssertFailed(440, surfaceDataSource);
            return 0;
        }
        return 1;
    }

    CHBMutex m_mutex;
    CGSurfaceHydra *m_hydra;
    CGSurfaceRequestList m_requests;
    CGSurfaceTileList m_area;
    unsigned char m_level;
    int m_state;
    unsigned m_tileLimit;
    CGSurfaceTimer m_timer;
    unsigned m_layers[32];
    int m_flags[32];
    CGSurfaceHandlerList m_handlers;
    CGSurfaceTextureContainer m_tiles;
    int m_requestedFlags;
    int m_currentFlags;
};

int equalTiles(const CGSurfaceTile *a, const CGSurfaceTile *b, int n) __asm__("FUN_09347860");

#endif
