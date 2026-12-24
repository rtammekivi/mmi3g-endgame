#ifndef CGTEXRENDERER_H
#define CGTEXRENDERER_H

#pragma interface

#include "CGAGLQnx.h"
#include "CGSceneryData.h"

class CGGRStopFlag;
class CGGRTile;
class CGGRTileRenderer;
class CGGRTileSource;
class CGGRTransform;
class CGMapRenderTarget;

class CGTexPattern {
public:
    virtual ~CGTexPattern();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void draw(const CScreenRect &cells, const CScreenPoint &offset);
};

class CGTexRenderer {
public:
    CGTexRenderer(CGSurfaceQnx *device, CGGRTileRenderer *tiles, const CGAGLQnx &graphics);
    virtual void render(const CGGRTransform &transform, const CScreenRect &area, CGMapRenderTarget *target, float scale, float longest, const CGGRStopFlag *isStopped, int level, int features, int isMarked, CGGRTileSource *source) __asm__("FUN_093109e4");
    virtual ~CGTexRenderer();

private:
    CGGRTileRenderer *m_tiles;
    CGTexPattern *m_pattern;
    CGSurfaceQnx *m_device;
    float m_scale;
    CGSceneryPointerList<CGGRTile> m_visible;
    CGAGLQnx m_graphics;
};

#endif
