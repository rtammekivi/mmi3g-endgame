#ifndef CGSURFACETEXTUREJOB_H
#define CGSURFACETEXTUREJOB_H

#include "CGSurfaceData.h"

struct SGSurfaceCoordinate {
    SGSurfaceCoordinate(float x, float y) : m_x(x), m_y(y) {}
    ~SGSurfaceCoordinate() {}

    float m_x;
    float m_y;
};

struct SGSurfaceTextureArea {
    SGSurfaceTextureArea(const SGSurfaceCoordinate &corner, const SGSurfaceCoordinate &size);
    SGSurfaceTextureArea(const SGSurfaceTextureArea &other);

    SGSurfaceCoordinate m_corner;
    SGSurfaceCoordinate m_size;
};

class CGSurfaceTextureJob {
public:
    CGSurfaceTextureJob(int priority);

private:
    int m_0[10];
};

class CGSurfaceTexturePrimitive {
public:
    CGSurfaceTexturePrimitive(CGSurfaceTextureJob *job, unsigned texture, const CGSurfaceArea &area, const SGSurfaceTextureArea &textureArea);
    void draw() __asm__("FUN_093612c8");
    CGSurfaceTexturePrimitive *next() const { return m_next; }

private:
    CGSurfaceTextureJob *m_job;
    CGSurfaceTexturePrimitive *m_next;
    int m_8[7];
    unsigned m_texture;
    CGSurfaceArea m_area;
    SGSurfaceTextureArea m_textureArea;
};

#endif
