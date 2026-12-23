#ifndef CGLANDMARKICONSSTORE_H
#define CGLANDMARKICONSSTORE_H

#pragma interface

#include "CHBSortedList.h"
#include "CGSyncMutex.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char iconsStoreFile[] __asm__("s_09a01490");

struct SGLandmarkSize {
    int width() const { return m_width; }
    int height() const { return m_height; }
    int isEmpty() const { return !m_width || !m_height; }
    void setWidth(int width) { m_width = width; }
    void setHeight(int height) { m_height = height; }
    SGLandmarkSize() : m_width(0), m_height(0) {}
    SGLandmarkSize(int width, int height) : m_width(width), m_height(height) {}
    ~SGLandmarkSize() {}
    SGLandmarkSize &operator=(const SGLandmarkSize &other)
    {
        m_width = other.m_width;
        m_height = other.m_height;
        return *this;
    }

    int m_width;
    int m_height;
};

struct SGLandmarkPoint {
    SGLandmarkPoint(int x, int y) : m_x(x), m_y(y) {}
    ~SGLandmarkPoint() {}

    int m_x;
    int m_y;
};

struct SGLandmarkImage {
    SGLandmarkImage() : m_0(0), m_4(0), m_pixels(0), m_texture(0) {}

    int x() const { return m_0; }
    int y() const { return m_4; }

    int m_0;
    int m_4;
    SGLandmarkSize m_size;
    unsigned char *m_pixels;
    int m_texture;
};

class CGLandmarkIconsStore;

struct SGLandmarkPlacement {
    SGLandmarkPlacement() : m_x(0), m_y(0), m_id(0), m_store(0) {}
    SGLandmarkPlacement(const SGLandmarkImage &image, unsigned id, CGLandmarkIconsStore *store) : m_x(image.m_0), m_y(image.m_4), m_id(id), m_store(store) {}
    ~SGLandmarkPlacement() {}
    SGLandmarkPlacement &operator=(const SGLandmarkPlacement &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_id = other.m_id;
        m_store = other.m_store;
        return *this;
    }

    int m_x;
    int m_y;
    unsigned m_id;
    CGLandmarkIconsStore *m_store;
};

struct SGLandmarkTile {
    SGLandmarkTile() : m_level(0), m_id(0) {}
    SGLandmarkTile(const unsigned &level, const unsigned long long &id) : m_level(level), m_id(id) {}
    int operator>(const SGLandmarkTile &other) const
    {
        if (m_level > other.m_level || (m_level == other.m_level && m_id > other.m_id))
            return 1;
        return 0;
    }
    int operator==(const SGLandmarkTile &other) const { return m_level == other.m_level && m_id == other.m_id; }

    unsigned m_level;
    unsigned long long m_id;
};

struct SGLandmarkIconKey {
    SGLandmarkIconKey() : m_size(0) {}
    SGLandmarkIconKey(const SGLandmarkTile &tile, const SGLandmarkTile &image, unsigned size) : m_tile(tile), m_image(image), m_size(size) {}
    int operator>(const SGLandmarkIconKey &other) const
    {
        if (m_tile > other.m_tile
               || (m_tile == other.m_tile
                   && (m_image > other.m_image || (m_image == other.m_image && m_size > other.m_size))))
            return 1;
        return 0;
    }

    SGLandmarkTile m_tile;
    SGLandmarkTile m_image;
    unsigned m_size;
};

struct SGLandmarkBounds {
    SGLandmarkBounds();
    SGLandmarkBounds(const SGLandmarkBounds &other);
    SGLandmarkBounds(const SGLandmarkPoint &origin, const SGLandmarkSize &size);
    SGLandmarkBounds &operator=(const SGLandmarkBounds &other) __asm__("FUN_080bbd40");
    SGLandmarkBounds &unite(const SGLandmarkBounds &other) __asm__("FUN_08cf9dd0");

    int m_0[4];
};

template <class E, class K> struct CGLandmarkCompare {
    CGLandmarkCompare() {}
    CGLandmarkCompare(const CGLandmarkCompare &) {}
    int operator()(const E &a, const E &b) const { return compare(a.m_key, b.m_key); }
    int compare(const K &a, const K &b) const
    {
        if (a > b)
            return -1;
        return b > a;
    }
};

typedef CHBMapEntry<SGLandmarkIconKey, int> CGLandmarkIconEntry;
typedef CHBMapEntry<SGLandmarkTile, SGLandmarkBounds> CGLandmarkBoundsEntry;
typedef CGLandmarkCompare<CGLandmarkIconEntry, SGLandmarkIconKey> CGLandmarkIconCompare;
typedef CGLandmarkCompare<CGLandmarkBoundsEntry, SGLandmarkTile> CGLandmarkBoundsCompare;

struct SGLandmarkIconInfo {
    SGLandmarkTile m_tile;
    SGLandmarkTile m_image;
    SGLandmarkBounds m_bounds;
};

struct SGLandmarkEvent {
    int m_0[5];
    SGLandmarkIconInfo m_info;
};

struct SGLandmarkPicture {
    unsigned short m_width;
    unsigned short m_height;
    int m_format;
};

class CGLandmarkTileSource {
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
    virtual void picture(unsigned index, SGLandmarkPicture *picture);
    virtual void readPicture(unsigned index, unsigned char *pixels);
};

struct SGLandmarkTileData {
    int m_0;
    CGLandmarkTileSource *m_source;
    SGLandmarkTile m_tile;
};

class CGLandmarkTilePointer {
public:
    const SGLandmarkTileData *operator->() const { return m_data; }

private:
    const SGLandmarkTileData *m_data;
};

class CGLandmarkBuildingSource;

struct SGLandmarkBuildingData {
    int m_0;
    CGLandmarkBuildingSource *m_source;
    SGLandmarkTile m_tile;
};

class CGLandmarkBuildingPointer {
public:
    const SGLandmarkBuildingData *operator->() const { return m_data; }

private:
    const SGLandmarkBuildingData *m_data;
};

struct SGLandmarkBuildingEvent {
    int m_0[5];
    CGLandmarkBuildingPointer m_tile;
};

struct SGLandmarkTileEvent {
    int m_0[5];
    CGLandmarkTilePointer m_tile;
};

class CGLandmarkRenderer;

class CGLandmarkIconsStore {
public:
    virtual ~CGLandmarkIconsStore();
    virtual void convert(unsigned id, int format, int options, int buffer, unsigned char **pixels, int width, int height) __asm__("FUN_092a3948");
    virtual int format();
    virtual void slot4();
    virtual void iconSize(unsigned id, SGLandmarkSize *size, SGLandmarkPoint *centre) __asm__("FUN_092a3ba8");
    virtual int slot6();
    virtual int blit(unsigned id, int format, unsigned char *to, int x, int y, int width, int height) __asm__("FUN_092a3710");
    virtual void iconLoaded(SGLandmarkBuildingEvent *event) __asm__("FUN_092a59e8");
    virtual void picturesLoaded(SGLandmarkTileEvent *event) __asm__("FUN_092a415c");
    virtual void tileRemoved(SGLandmarkEvent *event) __asm__("FUN_092a4d48");

    int texture(unsigned id, CGLandmarkRenderer *renderer) __asm__("FUN_092a3a40");
    void releaseImage(unsigned id) __asm__("FUN_092a3b08");
    unsigned allocateImage() __asm__("FUN_092a47f0");
    void clear() __asm__("FUN_092a5c18");
    void addIcons(const CGLandmarkBuildingPointer &tile) __asm__("FUN_092a55b8");
    void readPictures(const CGLandmarkTilePointer &tile) __asm__("FUN_092a3ff8");
    void traceIcons() const __asm__("FUN_092a41f0");
    void placeIcons(CHBList<SGLandmarkPlacement> &placements) __asm__("FUN_092a4390");

private:
    const CGLandmarkIconEntry &icon(int index) const;
    const SGLandmarkImage &image(int index) const;

    int m_4[17];
    CHBSortedList<CGLandmarkIconEntry, CGLandmarkIconCompare> m_icons;
    CHBList<SGLandmarkImage> m_images;
    CHBList<unsigned> m_freeIds;
    CHBList<unsigned> m_releasedIds;
    CGSyncMutex m_mutex;
};

class CGLandmarkRenderer {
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
    virtual int createTexture(int width, int height, unsigned id, CGLandmarkIconsStore *store) = 0;
};

#endif
