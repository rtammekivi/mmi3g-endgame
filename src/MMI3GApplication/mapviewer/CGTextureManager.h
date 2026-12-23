#ifndef CGTEXTUREMANAGER_H
#define CGTEXTUREMANAGER_H

#include "CGTextureCorners.h"
#include "CGSyncMutex.h"

struct CHBMutexPair {
    int m_mutex[2];
};

int lockMutex(CHBMutexPair *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutexPair *mutex) __asm__("FUN_0804bd28");

struct SGMapStyleTexture {
    void clear()
    {
        m_x = 0;
        m_y = 0;
        m_width = 0;
        m_height = 0;
        m_texture = 0;
    }

    int m_texture;
    unsigned short m_x;
    unsigned short m_y;
    unsigned short m_width;
    unsigned short m_height;
};

struct SGTexturePage {
    SGTexturePage() {}

    int m_format;
    CGTextureAreaList m_areas;
};

typedef CHBMapEntry<int, SGTexturePage> CGTexturePageEntry;

class CGTexturePages : public CHBList<CGTexturePageEntry> {
public:
    int find(const CGTexturePageEntry &entry) const __asm__("FUN_092b072c");
};

class CGTextureManager;

class IGTextureListener {
public:
    virtual ~IGTextureListener();
    virtual void texturesRemoved(CGTextureManager *manager);
};

class CGTextureListeners {
public:
    IGTextureListener *&operator[](int index) { return at(index); }
    void append(IGTextureListener *listener) { insert(m_count, 1, &listener); }
    void resize(int count, IGTextureListener *const &listener) __asm__("FUN_080774b0");

    int m_count;
    int m_capacity;
    IGTextureListener **m_data;
    IGTextureListener *m_default;

private:
    IGTextureListener *&at(int index) __asm__("FUN_0805f3e4");
    void insert(int index, int count, IGTextureListener *const *listeners) __asm__("FUN_0805f480");
};

class CGTextureManager {
public:
    void removeListeners() __asm__("FUN_092b0660");
    int update(const SGMapStyleTexture &texture, const void *pixels, const SGTextureSize &size, const SGTexturePosition &offset, int alignment) __asm__("FUN_092b0790");
    unsigned createPage(SGTexturePage &page) __asm__("FUN_092b1b44");
    void release(const SGMapStyleTexture &texture) __asm__("FUN_092b1a48");
    int contains(const SGMapStyleTexture &texture) __asm__("FUN_092b0a10");
    void addListener(IGTextureListener *listener) __asm__("FUN_092b0a7c");
    int allocate(const SGTextureSize &size, SGMapStyleTexture &texture) __asm__("FUN_092b12b4");

private:
    const CGTexturePages &pages() const { return m_pages; }

    CGTexturePages m_pages;
    int m_40[2];
    CGSyncMutex m_mutex;
    CGTextureListeners m_listeners;
    CHBMutexPair m_lock;
};

#endif
