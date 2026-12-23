#ifndef CGTEXRENDERER_H
#define CGTEXRENDERER_H

#pragma interface

#include "CGAGLQnx.h"
#include "CGSceneryData.h"

class CGGRTileRenderer;

class CGTexRenderer {
public:
    CGTexRenderer(CGSurfaceQnx *device, CGGRTileRenderer *tiles, const CGAGLQnx &graphics);
    virtual void render();
    virtual ~CGTexRenderer();

private:
    CGGRTileRenderer *m_tiles;
    int m_8;
    CGSurfaceQnx *m_device;
    float m_scale;
    CGSceneryPointerList<CGGRTileRenderer> m_visible;
    CGAGLQnx m_graphics;
};

#endif
