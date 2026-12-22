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

class CGHydraListener;

class CGHydraClient;

class CGSceneryProvider {
public:
    virtual void updateArea(int area) = 0;
};

class CGHydraClientListener {
public:
    virtual void clientCreated(CGHydraClient *client) = 0;
};

class CGHydraResultListener {
public:
    virtual void handleResult(int result) = 0;
};

class CGSceneryReleaseListener {
public:
    virtual ~CGSceneryReleaseListener();
    virtual void containersReleased() = 0;

private:
    int m_listener[3];
};

class CGSceneryImageNeededEvent;

class CGSceneryImageListener {
public:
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
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    void **m_data;
    void *m_default;
};

template <class T> struct CGSceneryPointerList : CGPointerListBase {
    T *operator[](int index) { return static_cast<T *>(at(index)); }
    void clear() { resize(0, 0); }
};

typedef CGSceneryContainerPointer<CGSceneryContainer> CGSceneryContainerRef;
typedef CGSceneryContainerPointer<CGSceneryImageContainer> CGSceneryImageContainerRef;

extern template struct CHBList<CGSceneryContainerRef>;
extern template struct CHBList<CGSceneryImageContainerRef>;
extern template struct CHBList<CGSceneryRequest>;
extern template struct CHBList<CGSceneryImagesEntry>;
extern template struct CHBMapEntry<CGHydraTileId, CGSceneryTileImages>;
extern template struct CHBMapEntry<unsigned, unsigned>;
extern template struct CHBList<int>;
extern template struct CHBList<CGHydraTileId>;
extern template struct CHBList<CGSceneryImageContainer *>;
extern template struct CHBSortedList<CGHydraTileId, CGCompareTileIds>;
extern template struct CHBSortedList<CGSceneryImageContainer *, CGCompareContainerIds>;
extern template struct CHBSortedList<CGSceneryImageContainerRef, CGCompareContainerPointers>;
extern template struct CHBSortedList<CGSceneryImagesEntry, CHBCompareEntries<CGSceneryImagesEntry, CGCompareTileIds> >;

typedef CHBList<CGSceneryMapPoint> CGSceneryArea;
typedef CHBMapEntry<unsigned, CGSceneryArea> CGSceneryAreaEntry;
typedef CHBSortedList<CGSceneryAreaEntry, CHBCompareEntries<CGSceneryAreaEntry, CHBCompareKeys<unsigned> > >
    CGSceneryAreaMap;
typedef CHBMapEntry<unsigned, unsigned> CGSceneryLayerEntry;
typedef CHBSortedList<CGSceneryLayerEntry, CHBCompareEntries<CGSceneryLayerEntry, CHBCompareKeys<unsigned> > >
    CGSceneryLayerMap;

extern template struct CHBList<CGSceneryMapPoint>;
extern template struct CHBList<CGSceneryAreaEntry>;
extern template struct CHBList<CGSceneryLayerEntry>;
extern template struct CHBSortedList<CGSceneryAreaEntry,
                                     CHBCompareEntries<CGSceneryAreaEntry, CHBCompareKeys<unsigned> > >;
extern template struct CHBSortedList<CGSceneryLayerEntry,
                                     CHBCompareEntries<CGSceneryLayerEntry, CHBCompareKeys<unsigned> > >;

class CGHydraClient {
public:
    void releaseAccessor(void *accessor) __asm__("FUN_08c83e8c");
    void addListener(unsigned events, CGHydraListener *listener) __asm__("FUN_08c861c4");
    void requestTile(CGHydraListener *listener, unsigned layer, unsigned long long tile)
        __asm__("FUN_08c83da0");
    void requestArea(CGHydraListener *listener, unsigned layer, const CGSceneryArea &area) __asm__("FUN_08c84eec");
    void removeListener(unsigned events, CGHydraListener *listener) __asm__("FUN_08c86534");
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

int isAreaIntersecting(const CGSceneryMapPoint *points, int count, const CScreenRect &bounds) __asm__("FUN_09256ad4");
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

class CGSceneryLayerSource;

class CGSceneryData : public CGSceneryProvider,
                      public CGHydraClientListener,
                      public CGHydraResultListener,
                      public CGSceneryReleaseListener,
                      public CGSceneryImageListener {
public:
    virtual void updateArea(int area);
    virtual ~CGSceneryData();
    virtual void clientCreated(CGHydraClient *client);
    virtual void containersReleased();
    virtual void imageNeeded(const CGSceneryImageNeededEvent &event);
    virtual void handleResult(int result);

    int hasNewContainers();
    int hasNewImages();
    void setCentre(const CScreenPoint &centre);
    bool hasRoom(int type);
    CGSceneryContainerRef takeContainer();
    CGSceneryImageContainerRef takeImage();
    void cancelRequests(unsigned layer);
    CGHydraTileId takeCurrentRequest(CGSceneryRequest *taken);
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
    void cancelInvisible(const CGHydraTileIdList *tiles);

private:
    static int isIntersecting(const CGSceneryArea &area, const CScreenRect &bounds)
    {
        const CGSceneryMapPoint *points = &area[0];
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
    void requestAll() __asm__("FUN_08d18ca0");

    CHBMutexPair m_mutex;
    CGHydraClient *m_client;
    int m_isEnabled;
    int m_owner;
    CGSceneryPointerList<CGSceneryContainer> m_containers;
    unsigned m_containerLimit;
    CGSceneryImagesMap m_images;
    CGSceneryPointerList<CGSceneryImageContainer> m_imageContainers;
    int m_isDiscarding;
    unsigned m_imageLimit;
    CGSceneryImageContainerIndex m_imageIndex;
    CHBList<CGSceneryContainerRef> m_newContainers;
    CHBList<CGSceneryImageContainerRef> m_newImages;
    CGSceneryRequestList m_requests;
    int m_currentRequest;
    CGSceneryAreaMap m_layerAreas;
    CGSceneryAreaMap m_viewAreas;
    CScreenPoint m_centre;
    CHBList<int> m_layers;
    CGSceneryLayerMap m_layerLods;
    int m_isRequesting;
    int m_isUpdated;
};

#endif
