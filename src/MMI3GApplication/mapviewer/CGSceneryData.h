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

class CGHydraClient {
public:
    void releaseAccessor(void *accessor) __asm__("FUN_08c83e8c");
    void addListener(unsigned events, CGHydraListener *listener) __asm__("FUN_08c861c4");
    void removeListener(unsigned events, CGHydraListener *listener) __asm__("FUN_08c86534");
};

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

template <class T> struct CGSceneryStyleMap {
    ~CGSceneryStyleMap();

    int m_count;
    int m_capacity;
    T *m_entries;
    int m_default[6];
    int m_allowsDuplicates;
    int m_compare;
};

struct CGSceneryStyle;

struct CGSceneryStyleRules {
    ~CGSceneryStyleRules();

    int m_count;
    int m_capacity;
    void *m_rules;
    int m_default[4];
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
extern template struct CHBList<int>;
extern template struct CHBList<CGHydraTileId>;
extern template struct CHBList<CGSceneryImageContainer *>;
extern template struct CHBSortedList<CGHydraTileId, CGCompareTileIds>;
extern template struct CHBSortedList<CGSceneryImageContainer *, CGCompareContainerIds>;
extern template struct CHBSortedList<CGSceneryImageContainerRef, CGCompareContainerPointers>;
extern template struct CHBSortedList<CGSceneryImagesEntry, CHBCompareEntries<CGSceneryImagesEntry, CGCompareTileIds> >;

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

private:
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
    void requestNext() __asm__("FUN_08d17b70");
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
    CGSceneryStyleMap<CGSceneryStyle> m_styles;
    CGSceneryStyleMap<CGSceneryStyle> m_imageStyles;
    CScreenPoint m_centre;
    CHBList<int> m_layers;
    CGSceneryStyleRules m_rules;
    int m_isRequesting;
    int m_isUpdated;
};

#endif
