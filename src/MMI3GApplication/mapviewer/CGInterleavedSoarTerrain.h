#ifndef CGINTERLEAVEDSOARTERRAIN_H
#define CGINTERLEAVEDSOARTERRAIN_H

#include "CGRegularMesh.h"
#include "CGSoarTriangle.h"

class CGSoarTerrainProxy;

struct CGSoarCoordinate {
    float m_x;
    float m_y;
};

class CGInterleavedSoarTerrain {
public:
    void fillArray(CGMeshIndexCache &heights, const CGMeshIndex &index) __asm__("FUN_093549fc");
    int getHeight(unsigned short &height, const CGMeshIndex &index) __asm__("FUN_09354c80");
    float getError(const CGSoarCoordinate &position, const CGMeshIndex &index) __asm__("FUN_09355058");

private:
    void setHeight(CGMeshIndexCache &heights, const CGSoarVertex &vertex) __asm__("FUN_0935411c");
    void refine(CGMeshIndexCache &heights, const CGSoarTriangle &triangle, unsigned short depth, unsigned char level)
        __asm__("FUN_09354310");
    void select(CGSoarTriangle &bottom, CGSoarTriangle &right, CGSoarTriangle &top, CGSoarTriangle &left,
                const CGMeshIndex &index) __asm__("FUN_09354548");
    void refineAll(CGMeshIndexCache &heights, int isRefined, const CGSoarTriangle &bottom,
                   const CGSoarTriangle &right, const CGSoarTriangle &top, const CGSoarTriangle &left, int depth,
                   unsigned char level) __asm__("FUN_09354948");

    CGSoarTriangle m_roots[4];
    CGSoarTerrainProxy *m_proxy;
    int m_shift;
    int m_isComplete;
};

#endif
