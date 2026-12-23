#ifndef CGCOLLECTOR_H
#define CGCOLLECTOR_H

#pragma interface

#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
#include "CGLayerInfo.h"
#include "CHBString.h"
#include "CHBTrace.h"
#include "CGSceneryTileLists.h"

extern const char s_CGCollector_cpp[] __asm__("s_099f7d48");

int lockMutex(int *mutex) __asm__("FUN_0804c770");
int unlockMutex(int *mutex) __asm__("FUN_0804bd28");

class CHBMutexPair {
public:
    CHBMutexPair(int isRecursive, int isLocked);
    ~CHBMutexPair();
    operator int *() { return m_mutex; }

private:
    int m_mutex[2];
};

class CGMutexGuard {
public:
    CGMutexGuard(int *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGMutexGuard() { unlockMutex(m_mutex); }

private:
    int *m_mutex;
};

template <class T> class TGReference {
public:
    TGReference() : m_object(0) {}
    TGReference(T *object) : m_object(object)
    {
        if (object)
            object->addReference();
    }
    TGReference(const TGReference &other) : m_object(other.m_object)
    {
        if (m_object)
            m_object->addReference();
    }
    ~TGReference()
    {
        if (m_object)
            m_object->release();
    }
    TGReference &operator=(const TGReference &other)
    {
        T *object = other.m_object;
        if (m_object != object) {
            if (m_object)
                m_object->release();
            m_object = object;
            if (object)
                object->addReference();
        }
        return *this;
    }
    TGReference &operator=(T *object)
    {
        if (m_object != object) {
            if (m_object)
                m_object->release();
            m_object = object;
            if (object)
                object->addReference();
        }
        return *this;
    }
    bool operator==(const TGReference &other) const { return m_object == other.m_object; }
    T *operator->() const { return m_object; }
    T *get() const { return m_object; }
    void clear()
    {
        if (m_object) {
            m_object->release();
            m_object = 0;
        }
    }

private:
    T *m_object;
};

class IGTileLayer;

class CGLayerAccessor {
public:
    CGLayerAccessor(IGTileLayer *layer);
    ~CGLayerAccessor();
    IGTileLayer *operator->() const { return m_layer; }
    IGTileLayer *get() const { return m_layer; }

private:
    IGTileLayer *m_layer;
};

class IGHydraTile {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int isOutdated();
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
    virtual unsigned elementCount();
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
    virtual void getAttributes(unsigned element, struct CGTileElementAttributes &attributes);
    virtual void slot29();
    virtual void slot30();
    virtual unsigned pointCount(unsigned element);
};

class IGHydraClient;
struct SGArea;
struct SGContainerElement;

class CGTile {
public:
    CGTile(IGHydraTile *source, const unsigned long long &id, const SGArea &area, const TGReference<IGTileLayer> &layer, IGHydraClient *client,
           void *collector);
    ~CGTile();
    static CScreenRect emptyBounds() __asm__("FUN_09262fb8");
    int isReleasable() const __asm__("FUN_09262d88");
    void addReference() { m_references++; }
    void release() __asm__("FUN_09262e50");
    void addExternalReference() { atomic_add(&m_externalReferences, 1); }
    void releaseExternal() __asm__("FUN_09263224");
    unsigned long long id() const { return m_id; }
    const unsigned long long &identifier() const { return m_id; }
    IGTileLayer *layer() const { return m_layer.get(); }
    IGHydraTile *content() const { return m_source; }
    const CScreenRect &bounds() const { return m_bounds; }

private:
    int isValid() const { return this != &nullTile; }
    int removeReference();

    static CGTile nullTile;

    IGHydraTile *m_source;
    unsigned long long m_id;
    CGLayerAccessor m_layer;
    IGHydraClient *m_client;
    void *m_collector;
    CScreenRect m_bounds;
    int m_update;
    int m_references;
    volatile unsigned m_externalReferences;
    int m_state;
};

typedef TGReference<CGTile> CGTilePointer;
typedef CHBList<CGTilePointer> CGTileList;


struct CGTileGrid {
    CGTileGrid() : m_type(0xee)
    {
        m_x = 0;
        m_y = 0;
        m_width = 0;
        m_height = 0;
    }
    CGTileGrid(const CGTileGrid &other)
    {
        m_type = other.m_type;
        m_x = other.m_x;
        m_y = other.m_y;
        m_width = other.m_width;
        m_height = other.m_height;
    }
    CGTileGrid &operator=(const CGTileGrid &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_width = other.m_width;
        m_height = other.m_height;
        m_type = other.m_type;
        return *this;
    }

    int m_x;
    int m_y;
    int m_width;
    int m_height;
    char m_type;
};

class CGClientTileLayer;

struct CGLayerDescription {
    CGLayerDescription(const CGClientTileLayer &source);
    ~CGLayerDescription();
    int id() const { return m_id; }
    int type() const { return m_type; }
    int dataSet() const { return m_dataSet; }
    int minScale() const { return m_minimumScale; }
    int maxScale() const { return m_maximumScale; }

    int m_id;
    int m_tileType;
    CGBoundingBox m_bounding;
    unsigned m_minimumScale;
    unsigned m_maximumScale;
    unsigned m_flags;
    CHBStringList m_names;
    CHBStringList m_versions;
    CHBStringList m_copyrights;
    CHBStringList m_languages;
    int m_type;
    int m_dataSet;
    CGTileGrid m_grid;
    int m_level;
};

class CGTile;
struct CGArea;
struct SGContainerElement;

class IGTileLayer {
public:
    IGTileLayer();
    virtual ~IGTileLayer();
    virtual void addReference();
    virtual void addObjectReference();
    virtual void release();
    virtual void releaseObject();
    virtual void requestArea(const CGArea &area, const CGArea &drawArea, int scale, int isUpdate);
    virtual void setTilesInArea(const CHBList<SGContainerElement> &tiles);
    virtual void setDummyTilesInArea();
    virtual void addTile(const TGReference<CGTile> &tile, const unsigned long long &outdated, int mode);
    virtual int id();
    virtual int isInScale(int scale);
    virtual int dataType();
    virtual const CGLayerDescription *description();
    virtual void cancelUpdate();
    virtual void tileUpdateDone(class CGTileUpdate *update, int isTileUpdate);
    virtual void areaUpdateDone(int isSuccessful);
    virtual int isValid();
    virtual void collectTiles(CGTileList &tiles);
    virtual void removeTiles();
    virtual void setObsolete();
    virtual int isObsolete();
    virtual void setZoomLevel(const int &level);
    virtual unsigned zoomLevel();
    virtual void setPitchAngle(const int &angle);
    virtual int pitchAngle();
    virtual int isDiscarded();
};

typedef TGReference<IGTileLayer> CGTileLayerPointer;
typedef CHBList<CGTileLayerPointer> CGTileLayerList;

class IGHydraClientEvents {
public:
    virtual void processEvent(const int *event);
};

class IGHydraClient {
public:
    IGHydraClient();
    virtual ~IGHydraClient();
    virtual void addConnectListener(class IGHydraConnectListener *listener);
    virtual void requestArea(class CGLayerUpdateEvents *listener, unsigned layer, const CHBList<CGSceneryMapPoint> &points);
    virtual void requestTile(class CGLayerUpdateEvents *listener, unsigned layer, const unsigned long long tile);
    virtual void slot5();
    virtual void releaseTile(IGHydraTile *tile);
    virtual class IGHydraTileAccessor *tile();
    virtual const CHBList<SGContainerElement> *tilesInArea();
    virtual void *layerDescriptions();
    virtual const struct CGLayerChange *lastChange();
    virtual void addListener(unsigned layer, IGHydraClientEvents *listener);
    virtual void removeListener(unsigned layer, IGHydraClientEvents *listener);
    virtual const CGBoundingBox &navigableRange();
};

struct CGArea {
    CGArea();
    CGArea(const CGArea &area);
    ~CGArea();
    int isIntersecting(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4) const __asm__("FUN_09261d50");
    void setScale(unsigned scale) __asm__("FUN_092620f8");
    void setScale(unsigned scale, CScreenPoint &center) __asm__("FUN_09261ef4");
    int isCongruent(const CHBList<CScreenPoint> &other) const __asm__("FUN_092622ac");
    int contains(int x, int y) const __asm__("FUN_09262344");
    CHBList<CGSceneryMapPoint> points() __asm__("FUN_0926242c");
    const CScreenPoint &center() const { return m_center; }
    const unsigned &scale() const { return m_scale; }
    const int &level() const { return m_level; }
    int count() const { return m_points.count(); }
    CScreenPoint &operator[](int index) { return m_points[index]; }
    void reset(const unsigned &scale, const int &level)
    {
        m_points.resize(0, CScreenPoint());
        m_scale = scale;
        m_level = level;
    }
    void setCenter(const CScreenPoint &center) { m_center = center; }
    void append(const CScreenPoint &point) { m_points.insert(m_points.count(), 1, &point); }

    CHBList<CScreenPoint> m_points;
    CScreenPoint m_center;
    unsigned m_scale;
    int m_level;
};

struct CGAreaQuery {
    const CHBList<CScreenPoint> &points() const { return m_points; }
    const CScreenPoint &center() const { return m_center; }

    CHBList<CScreenPoint> m_points;
    CHBList<CScreenPoint> m_prefetchPoints;
    unsigned m_scale;
    int m_level;
    int m_pitch;
    CScreenPoint m_center;
    int m_isScrolling;
    int m_notification;
};

class CGGdbTileAccessor {
public:
    CGGdbTileAccessor();
    CGGdbTileAccessor(CGTile *tile);
    ~CGGdbTileAccessor();
    CGGdbTileAccessor &operator=(const CGGdbTileAccessor &other) __asm__("FUN_0925a66c");
    CGTile *operator->() const { return m_tile; }

private:
    CGTile *m_tile;
};

class CGPoiTileAccessor {
public:
    CGPoiTileAccessor();
    CGPoiTileAccessor(CGTile *tile);
    ~CGPoiTileAccessor();
    CGPoiTileAccessor &operator=(const CGPoiTileAccessor &other) __asm__("FUN_0925a66c");
    CGTile *operator->() const { return m_tile; }

private:
    CGTile *m_tile;
};

class CGRouteTileAccessor {
public:
    CGRouteTileAccessor();
    CGRouteTileAccessor(CGTile *tile);
    ~CGRouteTileAccessor();
    CGRouteTileAccessor &operator=(const CGRouteTileAccessor &other) __asm__("FUN_0925a66c");
    CGTile *operator->() const { return m_tile; }

private:
    CGTile *m_tile;
};

class CGTrailTileAccessor {
public:
    CGTrailTileAccessor();
    CGTrailTileAccessor(CGTile *tile);
    ~CGTrailTileAccessor();
    CGTrailTileAccessor &operator=(const CGTrailTileAccessor &other) __asm__("FUN_0925a66c");
    CGTile *operator->() const { return m_tile; }

private:
    CGTile *m_tile;
};

struct CGTileStatistics {
    int m_values[10];
    const CGArea *m_drawArea;
    const CGTileLayerList *m_layers;
};

class IGTileConsumer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void updateStarted();
    virtual void tilesChanged();
    virtual void layerChanged(int dataSet, const CGTileGrid &grid, int level);
    virtual void layerRemoved(int dataSet, const CGTileGrid &grid, int level);
};

class IGStatisticsListener {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void statisticsChanged(const struct CGStatistics &statistics);
};

class IGRequestListener {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void requestStarted();
};

class CGPointerListBase {
public:
    CGPointerListBase();
    ~CGPointerListBase();

    int m_count;
    int m_capacity;
    void **m_data;
};

template <class T> class CGListenerList : public CGPointerListBase {
public:
    CGListenerList() : m_default(0) {}
    int count() const { return m_count; }
    T *operator[](int index) const { return at(index); }
    void remove(T *const &listener);

private:
    T *const &at(int index) const;

    T *m_default;
};

class IGCollector {
public:
    IGCollector();
    virtual ~IGCollector();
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
    virtual void tilesRequested(const CGTileLayerPointer &layer);
    virtual void layerUpdated(const CGTileLayerPointer &layer, int isUpdated);
    virtual void tilesUpdated(const CGTileLayerPointer &layer);
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void handleErrors(const CGTileLayerList &failed) = 0;
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
};

class IGHydraConnectListener {
public:
    IGHydraConnectListener();
    virtual ~IGHydraConnectListener();
    virtual void connected();
};

class CGLayerUpdateReceiver {
public:
    CGLayerUpdateReceiver();
    virtual ~CGLayerUpdateReceiver();
    void registerReceiver() __asm__("FUN_0925a72c");
    void unregisterReceiver() __asm__("FUN_0925a748");

private:
    int m_receiver[3];
};

class IGLayerUpdate {
public:
    virtual ~IGLayerUpdate();
};

class CGLayerUpdate : public IGLayerUpdate {
};

class CGRetryTimer {
public:
    CGRetryTimer(IGHydraClient *client, class CGCollector *collector);
    ~CGRetryTimer();
    void start() __asm__("FUN_0926394c");

private:
    int m_timer[3];
};

class IGLayerConfiguration {
public:
    virtual ~IGLayerConfiguration();
    virtual void slot2();
    virtual void setCollector(CGCollector *collector);
};

class CGCollector : public IGCollector, public IGHydraConnectListener, public IGHydraClientEvents, public CGLayerUpdateReceiver {
public:
    enum { Layer_Static, Layer_Poi, Layer_Route, Layer_Trail, DataTypes };

    CGCollector(IGHydraClient *client, IGLayerConfiguration *configuration, CGTileStatistics *statistics);
    virtual ~CGCollector();
    int hasConsumers(unsigned dataType) const __asm__("FUN_0925bc64");
    void removeAllTiles() __asm__("FUN_0925be84");
    CGTileLayerPointer &findLayer(const int &id) __asm__("FUN_0925c40c");
    void updateZoomLevels() __asm__("FUN_0925c4b4");
    int updateCenter(const CScreenPoint &center) __asm__("FUN_0925ca40");
    void addLayer(const CGTileLayerPointer &layer) __asm__("FUN_0925cccc");
    void addPendingLayer(CGTileLayerList &pending, const CGTileLayerPointer &layer, int level, int &currentCount) __asm__("FUN_0925cda0");
    void notifyLayerRemoved(const CGTileLayerPointer &layer) __asm__("FUN_0925d784");
    void updateStatistics() __asm__("FUN_0925e470");
    void updateConsumers() __asm__("FUN_0925df9c");
    void notifyRequest() __asm__("FUN_0925e4dc");
    void updateLayers() __asm__("FUN_0925e540");
    void connect() __asm__("FUN_0925ebf0");
    void restartUpdate() __asm__("FUN_0925ce40");
    void tilesLoaded(const CGTileLayerPointer &layer, int isNotifying) __asm__("FUN_0925dbd8");
    virtual void tilesUpdated(const CGTileLayerPointer &layer) __asm__("FUN_0925e0b0");
    void handleErrors(const CGTileLayerList &failed) __asm__("FUN_0925d880");
    void layerUpdateTerminated(CGLayerUpdate *update) __asm__("FUN_092613fc");
    void processPendingLayers(CGTileLayerList &pending, const int currentCount, int &processed) __asm__("FUN_0925bef8");
    void setArea(const CGAreaQuery &query) __asm__("FUN_0925d0bc");
    void setZoomLevels(const CHBList<double> &levels, const CHBList<double> &optimizedLevels, const CHBList<float> &pitchAngles) __asm__("FUN_0925ecf4");
    void removeLayer(const CGTileLayerPointer &layer) __asm__("FUN_0925d858");
    void processLayerEvent(const int *event) __asm__("FUN_0925ec5c");
    void handleTileDeletion(const struct CGTileDeletionEvent &event) __asm__("FUN_0925a788");
    const struct CGStatistics *statistics() const __asm__("FUN_0925a764");

    int getGdbTiles(CHBList<CGGdbTileAccessor> &tiles) __asm__("FUN_0925f810");
    int getPoiTiles(CHBList<CGPoiTileAccessor> &tiles) __asm__("FUN_0925ffe4");
    int getRouteTiles(CHBList<CGRouteTileAccessor> &tiles) __asm__("FUN_09260a40");
    int getTrailTiles(CHBList<CGTrailTileAccessor> &tiles) __asm__("FUN_09261214");

private:
    template <class T> int restoreTiles(CHBList<T> &tiles, const CHBList<T> &notified);
    template <class T> void collectTiles(CHBList<T> &tiles, CHBList<T> &duplicates, int dataType);
    template <class T> int storeTiles(CHBList<T> &tiles, CHBList<T> &notified);
    const CGTileLayerList &layers(int dataType) const { return m_layers[dataType]; }

    IGHydraClient *m_client;
    CHBMutexPair m_mutex;
    unsigned m_scale;
    int m_level;
    unsigned m_centerLevel;
    CHBList<int> m_zoomLevels;
    CHBList<int> m_optimizedZoomLevels;
    CHBList<int> m_pitchAngles;
    CGArea m_drawArea;
    CGArea m_notifiedArea;
    CGArea m_prefetchArea;
    CGArea m_scaledDrawArea;
    CGArea m_centeredArea;
    CGArea m_allowedArea;
    CHBList<CGGdbTileAccessor> m_gdbTiles;
    CHBList<CGRouteTileAccessor> m_routeTiles;
    IGLayerConfiguration *m_configuration;
    CGTileLayerList m_layers[DataTypes];
    CGTileLayerList m_pendingLayers;
    CGTileLayerPointer m_currentLayer;
    int m_processedLayers;
    int m_currentPendingLayers;
    CGListenerList<IGLayerUpdate> m_layerUpdates;
    CGListenerList<IGTileConsumer> m_poiConsumers;
    CGListenerList<IGTileConsumer> m_routeConsumers;
    CGListenerList<IGTileConsumer> m_staticConsumers;
    CGListenerList<IGTileConsumer> m_trailConsumers;
    CGListenerList<IGRequestListener> m_requestListeners;
    CGListenerList<IGStatisticsListener> m_statisticsListeners;
    CGTileLayerList m_removedLayers;
    CGTileStatistics *m_tileStatistics;
    int m_isScrolling;
    int m_isPrefetching;
    int m_restartUpdate;
    int m_useScaledAreas;
    int m_isRequestNotified;
    int m_isPrefetchNotified;
    CHBList<CHBString> m_messages;
    int m_isScrollingFinished;
    int m_notification;
    int m_isTileRemovalDone;
    CGRetryTimer m_retryTimer;
    int m_poiNotifications;
    int m_routeNotifications;
    CScreenPoint m_prefetchCenter;
    CScreenPoint m_scaledCenter;
    int m_pitch;
};

#endif
