#ifndef CGGRSURFACEALLOCATOR_H
#define CGGRSURFACEALLOCATOR_H

#include "CG3DRectangleSet.h"
#include "CGAGLQnx.h"

typedef CHBList<CGSurfaceRegion *> CGSurfaceRegionList;

template <> void CG3DRectangleList::clear();
template <> CGSurfaceRegionList::CHBList();
template <> CGSurfaceRegionList::~CHBList();
template <> CGSurfaceRegion *&CGSurfaceRegionList::operator[](int i) __asm__("FUN_08d11518");
template <> void CGSurfaceRegionList::insert(int index, int n, CGSurfaceRegion *const *values) __asm__("FUN_08d11678");
template <> void CGSurfaceRegionList::remove(int first, int last) __asm__("FUN_08d11424");
template <> void CGSurfaceRegionList::resize(int n, CGSurfaceRegion *const &fill) __asm__("FUN_08d1160c");

int indexOf(const CGSurfaceRegionList &regions, CGSurfaceRegion *const &region) __asm__("FUN_08d11372");

class CGSharedSurface {
public:
    CGSharedSurface(gf_dev_t device, int format, int flags, int size);
    int accepts(int format, int flags) const __asm__("FUN_08d11354");
    void allocate(CGSurfaceRegion *region, const CScreenSize &size) __asm__("FUN_08d11eac");
    void free(CGSurfaceRegion *region);
    void reset();
    void tryAllocate(CGSurfaceRegion *region, const CScreenSize &size);

private:
    void append(CGSurfaceRegion *region) { m_regions.insert(m_regions.m_count, 1, &region); }
    int find(CGSurfaceRegion *region) const { return indexOf(m_regions, region); }

    int m_size;
    gf_surface_t m_surface;
    int m_format;
    int m_flags;
    CG3DRectangleSet m_freeAreas;
    CGSurfaceRegionList m_regions;
    gf_dev_t m_device;
};

typedef CHBList<CGSharedSurface *> CGSharedSurfaceList;

template <> CGSharedSurface *&CGSharedSurfaceList::operator[](int i) __asm__("FUN_08d11484");
template <> void CGSharedSurfaceList::insert(int index, int n, CGSharedSurface *const *values) __asm__("FUN_08d117c8");

class CGSurfaceAllocator {
public:
    void allocate(CGSurfaceRegion *region, CGAGLQnx *graphics, const CScreenSize &size, int format, int flags);
    CGSharedSurface *findSurface(int format, int flags);
    void free(CGSurfaceRegion *region) __asm__("FUN_08d11a10");

private:
    int m_surfaceSize;
    CGSharedSurfaceList m_surfaces;
    int m_configuration;
};

extern CGSurfaceAllocator surfaceAllocator __asm__("d_09d0cb10");

#endif
