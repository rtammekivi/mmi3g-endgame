#ifndef CGSCENERYDATA_H
#define CGSCENERYDATA_H

#pragma interface

#include "CGSceneryTileLists.h"

class CHBMutexPair {
public:
    CHBMutexPair(int recursive, int shared);
    ~CHBMutexPair();

    int m_count;
    unsigned m_owner;
};

int lockMutex(CHBMutexPair *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutexPair *mutex) __asm__("FUN_0804bd28");

class CGSceneryLock {
public:
    CGSceneryLock(CHBMutexPair *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGSceneryLock() { unlockMutex(m_mutex); }

private:
    CHBMutexPair *m_mutex;
};

struct CGHydraEvent {
    enum { TileResult = 512, RequestResult, AreaResult };

    const int &type() const { return m_type; }
    const unsigned &event() const { return m_event; }

    int m_type;
    unsigned m_event;
};

class CGHydraClient;

class CGHydraListener {
public:
    virtual void processEvent(const CGHydraEvent &event) = 0;
};

class CGHydraClientListener {
public:
    virtual void clientCreated(CGHydraClient *client) = 0;
};

class CGSceneryReleaseListener {
public:
    CGSceneryReleaseListener() __asm__("FUN_08d12cd0");
    virtual ~CGSceneryReleaseListener();
    virtual void containersReleased() = 0;

private:
    int m_listener[3];
};

class CGSceneryImageNeededEvent;

class CGSceneryImageListener {
public:
    CGSceneryImageListener() __asm__("FUN_08d12cf4");
    virtual ~CGSceneryImageListener();
    virtual void imageNeeded(const CGSceneryImageNeededEvent &event) = 0;

private:
    int m_listener[3];
};

struct CGPointerListBase {
    CGPointerListBase() __asm__("FUN_0805f2ec");
    ~CGPointerListBase();
    void *&at(int index) __asm__("FUN_0805f3e4");
    void remove(int first, int last) __asm__("FUN_080772e0");
    void resize(int count, void *const &value) __asm__("FUN_080774b0");
    void insert(int index, int count, void *const *values) __asm__("FUN_0805f480");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    void **m_data;
    void *m_default;
};

template <class T> struct CGSceneryPointerList : CGPointerListBase {
    CGSceneryPointerList() { m_default = 0; }
    T *operator[](int index) { return static_cast<T *>(at(index)); }
    void clear() { resize(0, 0); }
    void append(void *item) { insert(m_count, 1, &item); }
    T *last() { return operator[](m_count - 1); }
};

typedef CGSceneryContainerPointer<CGSceneryContainer> CGSceneryContainerRef;
typedef CGSceneryContainerPointer<CGSceneryImageContainer> CGSceneryImageContainerRef;

extern template struct CHBList<CGSceneryContainerRef>;
extern template struct CHBList<CGSceneryImageContainerRef>;
extern template struct CHBList<CGSceneryRequest>;
extern template struct CHBList<CGSceneryImagesEntry>;
extern template struct CHBMapEntry<CGHydraTileId, CGSceneryTileImages>;
extern template struct CHBMapEntry<unsigned, unsigned>;
extern template struct CHBMapEntry<unsigned, CHBList<CScreenPoint> >;
extern template struct CHBList<int>;
extern template struct CHBList<CGHydraTileId>;
extern template struct CHBList<CGSceneryImageContainer *>;
extern template struct CHBSortedList<CGHydraTileId, CGCompareTileIds>;
extern template struct CHBSortedList<CGSceneryImageContainer *, CGCompareContainerIds>;
extern template struct CHBSortedList<CGSceneryImageContainerRef, CGCompareContainerPointers>;
extern template struct CHBSortedList<CGSceneryImagesEntry, CHBCompareEntries<CGSceneryImagesEntry, CGCompareTileIds> >;

typedef CHBList<CScreenPoint> CGSceneryArea;
typedef CHBMapEntry<unsigned, CGSceneryArea> CGSceneryAreaEntry;
typedef CHBSortedList<CGSceneryAreaEntry, CHBCompareEntries<CGSceneryAreaEntry, CHBCompareKeys<unsigned> > >
    CGSceneryAreaMap;
typedef CHBMapEntry<unsigned, unsigned> CGSceneryLayerEntry;
typedef CHBSortedList<CGSceneryLayerEntry, CHBCompareEntries<CGSceneryLayerEntry, CHBCompareKeys<unsigned> > >
    CGSceneryLayerMap;

extern template struct CHBList<CGSceneryMapPoint>;
extern template struct CHBList<CScreenPoint>;
extern template struct CHBList<CGSceneryAreaEntry>;
extern template struct CHBList<CGSceneryLayerEntry>;
extern template struct CHBSortedList<CGSceneryAreaEntry,
                                     CHBCompareEntries<CGSceneryAreaEntry, CHBCompareKeys<unsigned> > >;
extern template struct CHBSortedList<CGSceneryLayerEntry,
                                     CHBCompareEntries<CGSceneryLayerEntry, CHBCompareKeys<unsigned> > >;

class CGHydraLayer {
public:
    unsigned id() const { return m_id; }
    unsigned lods() const { return m_lods; }

private:
    int m_type;
    unsigned m_id;
    int m_reserved[4];
    unsigned m_lods;
};

class CGHydraLayerProvider {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual CGHydraLayer *sceneryLayer() = 0;
    virtual CGHydraLayer *imageLayer() = 0;
};

struct CGHydraLayerProviderList {
    CGHydraLayerProvider *&operator[](int index) __asm__("FUN_0807193c");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGHydraLayerProvider **m_data;
    CGHydraLayerProvider *m_default;
};

struct CGSceneryLayerIdList : CHBList<int> {
    CGSceneryLayerIdList() {}
    CGSceneryLayerIdList(int capacity) : CHBList<int>(capacity) {}
    int indexOf(const int &id) const __asm__("FUN_08073e94");
};

struct CGSceneryImagesTable : CGSceneryImagesMap {
    CGSceneryImagesTable() __asm__("FUN_08d15114");
};

struct CGSceneryAreaTable : CGSceneryAreaMap {
    CGSceneryAreaTable() __asm__("FUN_08d151bc");
};

struct CGSceneryLayerTable : CGSceneryLayerMap {
    CGSceneryLayerTable() __asm__("FUN_08074368");
};

void registerReleaseListener(CGSceneryReleaseListener *listener) __asm__("FUN_08d129e0");
void registerImageListener(CGSceneryImageListener *listener) __asm__("FUN_08d129fc");

class CGSceneryImageSource;
class CGSceneryLayerSource;

class CGHydraAccessor {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual CGSceneryLayerSource *scenery() = 0;
    virtual void *image() = 0;
};

struct CGHydraTileBounds {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct CGHydraTileInfo {
    CGHydraTileId m_id;
    CGHydraTileBounds m_bounds;
    int m_reserved[2];
};

struct CGHydraTileInfoList {
    const CGHydraTileInfo &operator[](int index) const __asm__("FUN_08c84368");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGHydraTileInfo *m_data;
};

class CGHydraClient {
public:
    void releaseAccessor(void *accessor) __asm__("FUN_08c83e8c");
    void addListener(unsigned events, CGHydraListener *listener) __asm__("FUN_08c861c4");
    void requestTile(CGHydraListener *listener, unsigned layer, unsigned long long tile)
        __asm__("FUN_08c83da0");
    void requestArea(CGHydraListener *listener, unsigned layer, const CHBList<CGSceneryMapPoint> &area) __asm__("FUN_08c84eec");
    void removeListener(unsigned events, CGHydraListener *listener) __asm__("FUN_08c86534");
    int state() const { return m_state; }
    CGHydraLayerProviderList &providers() { return m_providers; }

    CGHydraAccessor *takeAccessor()
    {
        CGHydraAccessor *accessor = m_accessor;
        m_accessor = 0;
        m_isAccessorTaken = 1;
        return accessor;
    }
    const CGHydraTileInfoList *tiles() const { return m_tiles; }

private:
    char m_connection[4264];
    CGHydraAccessor *m_accessor;
    int m_isAccessorTaken;
    CGHydraTileInfoList *m_tiles;
    int m_reserved[3];
    CGHydraLayerProviderList m_providers;
    int m_state;
};

class CGSceneryImageNeededEvent {
public:
    int m_event[5];
    const CGHydraTileId &image() const { return m_image; }
    const CScreenRect &bounds() const { return m_bounds; }

    CGHydraTileId m_image;
    CGHydraTileId m_tile;
    CScreenRect m_bounds;
};

inline int hbCheckFailed(int line, const char *file)
{
    hbAssertFailed(line, file);
    return 0;
}

int isAreaIntersecting(const CScreenPoint *points, int count, const CScreenRect &bounds) __asm__("FUN_09256ad4");
void postNewContainer(const CGSceneryContainerRef &container) __asm__("FUN_08d183dc");
void postNewImage(const CGSceneryImageContainerRef &container) __asm__("FUN_08d184f8");
void postStatus(const int &status) __asm__("FUN_08d17b34");

float squareRoot(float value) __asm__("FUN_08049788");

struct CGSceneryOffset {
    ~CGSceneryOffset() {}
    CGSceneryOffset(float x, float y) : m_x(x), m_y(y) {}
    float length() const __asm__("FUN_08d12bac");

    float m_x;
    float m_y;
};

struct CGSceneryRemovedTile {
    CGSceneryRemovedTile(const CGHydraTileId &id, int isImage);

    CGHydraTileId m_id;
    int m_isImage;
};

void postRemovedTile(const CGSceneryRemovedTile &tile) __asm__("FUN_08d17978");

struct CGSceneryCorners {
    int m_left;
    int m_top;
    int m_right;
    int m_bottom;
};

struct CGScenerySourcePoint {
    int m_x;
    int m_y;
    int m_z;
};

struct CGSceneryGroupInfo {
    int m_id;
    int m_count;
    unsigned char m_flags;
};

struct CGSceneryLevelInfo {
    unsigned char m_flags;
    int m_level;
};

struct CGScenerySourceTile {
    unsigned m_layer;
    unsigned long long m_tile;
};

class CGSceneryImageSource {
public:
    virtual void addReference() = 0;
    virtual void queryInterface() = 0;
    virtual void release() = 0;
    virtual void centre(CGScenerySourcePoint *centre) const = 0;
    virtual void corners(CGSceneryCorners *corners) const = 0;
    virtual int nextLevel(CGSceneryLevelInfo *info) = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual int nextTile(CGScenerySourceTile *tile) = 0;
};

class CGSceneryLayerSource {
public:
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void unused4() = 0;
    virtual void unused5() = 0;
    virtual void unused6() = 0;
    virtual void unused7() = 0;
    virtual void unused8() = 0;
    virtual void unused9() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual unsigned groupCount() const = 0;
    virtual void groupInfo(unsigned group, CGSceneryGroupInfo *info) const = 0;
    virtual unsigned imageCount(unsigned group) const = 0;
    virtual void unused18() = 0;
    virtual int image(unsigned group, unsigned index, int flags, CGSceneryImageSource **image) const = 0;
};

class CGSceneryData : public CGHydraListener,
                      public CGHydraClientListener,
                      public CGSceneryContainerOwner,
                      public CGSceneryReleaseListener,
                      public CGSceneryImageListener {
public:
    CGSceneryData(int owner, unsigned containerLimit, unsigned imageLimit);
    virtual void processEvent(const CGHydraEvent &event);
    virtual ~CGSceneryData();
    virtual void clientCreated(CGHydraClient *client);
    virtual void containersReleased();
    virtual void imageNeeded(const CGSceneryImageNeededEvent &event);
    virtual void containerReleased();

    int hasNewContainers();
    int hasNewImages();
    void setCentre(const CScreenPoint &centre);
    bool hasRoom(int type);
    CGSceneryContainerRef takeContainer();
    CGSceneryImageContainerRef takeImage();
    void cancelRequests(unsigned layer);
    CGHydraTileId takeCurrentRequest(CGSceneryTileImages *taken);
    void freeContainers();
    void collectTileIds(CGHydraTileIdList *tiles, CGHydraTileIdList *images);
    void discardImages();
    void discardCurrentRequest();
    void removeImages(int index);
    int isEnabled() const __asm__("FUN_08d12a18");
    void queueRequests(const CHBList<CGSceneryRequest> &requests);
    int requestImage(const CGHydraTileId &id, CGSceneryImageContainerSet *images);
    void dropInvisible();
    void requestNext();
    void requestAreas();
    void setEnabled(int isEnabled);
    void postAreaRequest();
    void updateLayers();
    int layerFlags(const CGSceneryLayerSource *source);
    void requestLayerImages(const CGSceneryLayerSource *source, CGSceneryImageContainerSet *images);
    void requestSourceImages(CGSceneryImageSource *source, CGSceneryImageContainerSet *images,
                             CHBList<CGSceneryRequest> *requests);
    const CGSceneryArea &layerArea(unsigned layer) const;
    void cancelInvisible(const CGHydraTileIdList *tiles);
    int hasNoRequest() const __asm__("FUN_08d12b0c");
    void postAreaStatus() __asm__("FUN_08d18290");
    void processContainerUpdate();
    void processContainersInArea();
    void discardSceneryTiles();
    void discardImageTiles();
    void setAreas(const CGSceneryAreaMap &areas);
    void traceCoverage() __asm__("FUN_08d195a0");

private:
    static int isIntersecting(const CGSceneryArea &area, const CScreenRect &bounds)
    {
        const CScreenPoint *points = &area[0];
        return isAreaIntersecting(points, area.count(), bounds);
    }
    CGSceneryImageContainerSet &imagesAt(int index)
    {
        return const_cast<CGSceneryImageContainerSet &>(m_images.at(index).m_value.m_images);
    }
    void releaseImageContainer(CGSceneryImageContainer *container)
    {
        if (!container) {
            hbAssertFailed(136, s_CGSceneryData_cpp);
        } else {
            void *accessor = container->exchangeAccessor(0);
            if (accessor)
                m_client->releaseAccessor(accessor);
            delete container;
        }
    }

    CHBMutexPair m_mutex;
    CGHydraClient *m_client;
    int m_isEnabled;
    int m_owner;
    CGSceneryPointerList<CGSceneryContainer> m_containers;
    unsigned m_containerLimit;
    CGSceneryImagesTable m_images;
    CGSceneryPointerList<CGSceneryImageContainer> m_imageContainers;
    int m_isDiscarding;
    unsigned m_imageLimit;
    CGSceneryImageContainerIndex m_imageIndex;
    CHBList<CGSceneryContainerRef> m_newContainers;
    CHBList<CGSceneryImageContainerRef> m_newImages;
    CGSceneryRequestList m_requests;
    int m_currentRequest;
    CGSceneryAreaTable m_layerAreas;
    CGSceneryAreaTable m_viewAreas;
    CScreenPoint m_centre;
    CGSceneryLayerIdList m_layers;
    CGSceneryLayerTable m_layerLods;
    int m_isRequesting;
    int m_isUpdated;
};

#endif
