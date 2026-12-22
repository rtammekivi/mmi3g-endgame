#ifndef CGGRTEXTUREALLOCATOR_H
#define CGGRTEXTUREALLOCATOR_H

#include "CG3DRectangleSet.h"
#include "CGAGLQnx.h"

template <> void CG3DRectangleList::resize(int n, const CG3DRectangle &fill);

typedef CHBList<CGTextureRegion *> CGTextureRegionList;

template <> CGTextureRegionList::CHBList();
template <> CGTextureRegionList::~CHBList();
template <> CGTextureRegion *&CGTextureRegionList::operator[](int i) __asm__("FUN_08d0b93c");
template <> void CGTextureRegionList::insert(int index, int n, CGTextureRegion *const *values) __asm__("FUN_08d0c00c");
template <> void CGTextureRegionList::remove(int first, int last) __asm__("FUN_08d0b858");
template <> void CGTextureRegionList::resize(int n, CGTextureRegion *const &fill) __asm__("FUN_08d0bfa0");

int indexOf(const CGTextureRegionList &regions, CGTextureRegion *const &region) __asm__("FUN_08d0b52c");

class CGTextureLock {
public:
    CGTextureLock() {}
    ~CGTextureLock() {}
};

class CGTexture {
public:
    CGTexture(int size);
    int size() const __asm__("FUN_08d0b414");
    unsigned name() const __asm__("FUN_08d0b55a");
    int hasSpace() const __asm__("FUN_08d0b51c");
    void allocate(CGTextureRegion *region, const CScreenSize &size);
    void free(CGTextureRegion *region);
    void reset();

private:
    void tryAllocate(CGTextureRegion *region, const CScreenSize &size);
    void append(CGTextureRegion *region) { m_regions.insert(m_regions.m_count, 1, &region); }
    int find(CGTextureRegion *region) const { return indexOf(m_regions, region); }

    int m_size;
    unsigned m_name;
    CG3DRectangleSet m_freeAreas;
    CGTextureRegionList m_regions;
};

typedef CHBList<CGTexture *> CGTextureList;

template <> CGTexture *&CGTextureList::operator[](int i) __asm__("FUN_08d0b8b8");
template <> void CGTextureList::insert(int index, int n, CGTexture *const *values) __asm__("FUN_08d0bde0");

class CGTextureAllocator {
public:
    void allocate(CGTextureRegion *region, CGAGLQnx *graphics, const CScreenSize &size);
    CGTexture *findTexture();

private:
    int m_textureSize;
    CGTextureList m_textures;
    int m_configuration;
};

struct CGTextureCoordinates {
    float m_left;
    float m_right;
    float m_bottom;
    float m_top;
    unsigned m_texture;
};

class CGImageBatches {
public:
    void add(const CGVector *corners, const CGTextureCoordinates &coordinates, unsigned color, int isAxisAligned)
        __asm__("FUN_08d11070");
    void flush(int isForced) __asm__("FUN_08d10c88");
};

extern CGTextureAllocator textureAllocator __asm__("d_09d0cacc");
extern CGImageBatches imageBatches __asm__("d_09d0cae4");
extern const char s_0982fca0[] __asm__("s_0982fca0");

#endif
