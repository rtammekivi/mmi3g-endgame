#ifndef CGSCENERYIMAGEMANAGER_H
#define CGSCENERYIMAGEMANAGER_H

#include "CGSceneryGeometry.h"
#include "CGSceneryTileLists.h"
#include "CGSyncMutex.h"

struct CGSceneryImageInfo {
    unsigned short m_width;
    unsigned short m_height;
    int m_format;
};

class CGSceneryImageAccessor {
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
    virtual unsigned count();
    virtual void readInfo(unsigned index, CGSceneryImageInfo &info);
    virtual void readPixels(unsigned index, short *pixels);
};

struct CGSceneryImageKey {
    CGSceneryImageKey() : m_index(0) {}
    CGSceneryImageKey(const CGHydraTileId &container, unsigned index) : m_container(container), m_index(index) {}
    CGHydraTileId m_container;
    unsigned m_index;
};

struct CGCompareImageKeys {
    ~CGCompareImageKeys() {}
    int operator()(const CGSceneryImageKey &a, const CGSceneryImageKey &b) const
    {
        if (a.m_index > b.m_index
            || (a.m_index == b.m_index
                && (a.m_container.m_layer > b.m_container.m_layer
                    || (a.m_container.m_layer == b.m_container.m_layer && a.m_container.m_tile > b.m_container.m_tile))))
            return -1;
        return isGreater(b, a) ? 1 : 0;
    }

private:
    static bool isGreater(const CGSceneryImageKey &a, const CGSceneryImageKey &b)
    {
        if (a.m_index > b.m_index
            || (a.m_index == b.m_index
                && (a.m_container.m_layer > b.m_container.m_layer
                    || (a.m_container.m_layer == b.m_container.m_layer && a.m_container.m_tile > b.m_container.m_tile))))
            return true;
        return false;
    }
};

struct CGSceneryTextureSize {
    CGSceneryTextureSize() : m_width(0), m_height(0) {}
    CGSceneryTextureSize(const CGSceneryTextureSize &other) : m_width(other.m_width), m_height(other.m_height) {}
    CGSceneryTextureSize &operator=(const CGSceneryTextureSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct CGSceneryTextureImage {
    CGSceneryTextureImage() : m_index(0), m_format(0), m_type(0), m_pixels(0), m_32(0) {}

    CGSceneryTextureSize m_size;
    unsigned m_index;
    unsigned m_texture;
    int m_format;
    int m_type;
    int m_pixelSize;
    short *m_pixels;
    int m_32;
};

typedef CHBList<CGSceneryTextureImage> CGSceneryTextureImageList;
template <> CGSceneryTextureImageList::CHBList();
template <> CGSceneryTextureImageList::~CHBList();
template <> CGSceneryTextureImage &CGSceneryTextureImageList::operator[](int index);
template <> const CGSceneryTextureImage &CGSceneryTextureImageList::operator[](int index) const;
template <> void CGSceneryTextureImageList::swap(CHBList &other);

struct CGSceneryQueuedImages {
    CGSceneryQueuedImages();
    ~CGSceneryQueuedImages();
    CGSceneryQueuedImages &operator=(const CGSceneryQueuedImages &other);

    CGSceneryContainerPointer<CGSceneryImageContainer> m_container;
    CGSceneryTextureImageList m_images;
};

template <> CHBList<CGSceneryQueuedImages>::CHBList();
template <> CHBList<CGSceneryQueuedImages>::~CHBList();
template <> CGSceneryQueuedImages &CHBList<CGSceneryQueuedImages>::operator[](int index);
template <> void CHBList<CGSceneryQueuedImages>::resize(int count, const CGSceneryQueuedImages &fill);
template <> void CHBList<CGSceneryQueuedImages>::remove(int first, int last);

struct CGSceneryLoadedImages {
    CGSceneryLoadedImages();
    ~CGSceneryLoadedImages();

    CGHydraTileId m_container;
    CGSceneryTextureImageList m_images;
};

template <> CHBList<CGSceneryLoadedImages>::CHBList();
template <> CHBList<CGSceneryLoadedImages>::~CHBList();
template <> CGSceneryLoadedImages &CHBList<CGSceneryLoadedImages>::operator[](int index);
template <> void CHBList<CGSceneryLoadedImages>::resize(int count, const CGSceneryLoadedImages &fill);
template <> void CHBList<CGSceneryLoadedImages>::remove(int first, int last);

typedef CHBMapEntry<CGSceneryImageKey, unsigned> CGSceneryImageTexture;
template <> CGSceneryImageTexture::CHBMapEntry(const CGSceneryImageKey &key, const unsigned &texture);
template <> CGSceneryImageTexture::~CHBMapEntry();
typedef CHBSortedList<CGSceneryImageTexture, CHBCompareEntries<CGSceneryImageTexture, CGCompareImageKeys> >
    CGSceneryImageTextureMap;
template <> const CGSceneryImageTexture &CHBList<CGSceneryImageTexture>::operator[](int index) const;
template <> void CHBList<CGSceneryImageTexture>::resize(int count, const CGSceneryImageTexture &fill);
#ifndef CGSCENERYIMAGETEXTURE_SEARCHES
template <> int CGSceneryImageTextureMap::insertSorted(const CGSceneryImageTexture &value);
#endif
template <> CGSceneryImageTexture::CHBMapEntry();
template <> void CHBList<CGSceneryImageTexture>::remove(int first, int last);
#ifndef CGSCENERYIMAGETEXTURE_SEARCHES
template <> int CGSceneryImageTextureMap::find(const CGSceneryImageTexture &value) const;
#endif

class CGSceneryImageManager {
public:
    CGSceneryImageManager(int memoryLimit);
    virtual ~CGSceneryImageManager();
    int isUpdateNeeded() const __asm__("FUN_09367bfc");
    int addImage(const CGSceneryContainerPointer<CGSceneryImageContainer> &container) __asm__("FUN_09369494");
    int processImages() __asm__("FUN_09368a48");
    int releaseUnused(const CGHydraTileIdList &visible) __asm__("FUN_09368f9c");
    int createNextTexture() __asm__("FUN_09369b74");
    void releaseAll() __asm__("FUN_0936a01c");
    int bind(const CGSceneryTextureId &texture, int *slot) __asm__("FUN_0936929c");

private:
    int allocateTexture(int width, int height, int format, int type) __asm__("FUN_09367c88");

    mutable CGSyncMutex m_mutex;
    CHBList<CGSceneryQueuedImages> m_queue;
    CHBList<CGSceneryLoadedImages> m_loaded;
    CGSceneryImageTextureMap m_textures;
    CGHydraTileIdList m_containers;
    unsigned m_memoryLimit;
};

#endif
