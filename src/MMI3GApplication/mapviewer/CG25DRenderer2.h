#ifndef CG25DRENDERER2_H
#define CG25DRENDERER2_H

#pragma interface

#include "CG2DOverlay.h"

extern const char fileCG25DRenderer2[] __asm__("s_09a0c034");
extern const CHBString rendererName __asm__("d_09d8a160");

class CG25DImageInstanceGroup : public CGGRImageInstanceGroup {
public:
    CG25DImageInstanceGroup(int kind);
    virtual ~CG25DImageInstanceGroup();
    const CScreenPoint &position() const { return m_position; }
    void setPosition(const CScreenPoint &position) { m_position = position; }
    void setPriority(int priority) { m_priority = priority; }
    const int &priority() const { return m_priority; }

private:
    CScreenPoint m_position;
    int m_priority;
};

class CG25DHighlight {
public:
    ~CG25DHighlight();
    void release() __asm__("FUN_09326840");

private:
    int m_0[15];
};

struct SG25DTarget {
    static int isValid(int isSet, const CGSurfaceQnx *surface) { return isSet && surface->size().width() && surface->size().height(); }
    int hasSurface() const { return isValid(m_surface != 0, m_surface); }
    int isSet() const { return m_surface != 0; }
    int isValid() const { return isSet() && m_buffer->size().width() && m_buffer->size().height(); }

    CG2DOverlayList m_overlays;
    int m_kind;
    CGSurfaceQnx *m_surface;
    CGSurfaceQnx *m_buffer;
};

class CG25DRenderer2 : public CGGlobeRendererBase {
public:
    virtual ~CG25DRenderer2();
    CG2DOverlay *createOverlay(int x, int y) __asm__("FUN_09307970");
    void addOverlayImage(CGImage *image, const CGSurfaceColor &color, int x, int y, int originX, int originY, int width, int height, int isImage) __asm__("FUN_09308334");
    void addBitmap(CGImage *image, const CGSurfaceColor &color, const CScreenPoint &position, float rotation, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, int originX, int originY, unsigned width, unsigned height, const CScreenPoint &centre) __asm__("FUN_09308464");
    void drawGroups() __asm__("FUN_093086c4");
    void drawMarkers(SGGlobeStyles *styles) __asm__("FUN_09308150");
    void drawBackground() __asm__("FUN_09307440");
    int drawOverlays() __asm__("FUN_0930828c");
    void clearGroups() __asm__("FUN_0930b9a0");
    void removeGroup(CGGRImageInstanceGroup *group) __asm__("FUN_0930bae8");
    void endGroup() __asm__("FUN_0930beb0");
    void beginMapDrawing() __asm__("FUN_093070a4");
    void beginModelDrawing(const SGGlobeStyle *style) __asm__("FUN_09307cd4");
    void drawTexturedFaces() __asm__("FUN_093099c0");
    void endMapDrawing() __asm__("FUN_09307380");
    void releaseSurface() __asm__("FUN_09306fe0");
    void createSurface(const CScreenSize &size) __asm__("FUN_09307b70");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_093078f4");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_0930785c");
    void transform(SGGlobePosition &position) const __asm__("FUN_09307624");
    void visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CGGlobeCamera &camera) const __asm__("FUN_0930a254");
    void cleanupSurface() __asm__("FUN_09306f20");

private:
    enum { Offscreen = 2 };

    static int isEmpty(const CScreenSize &size) { return !size.width() || !size.height(); }

    CGSurfaceQnx *renderSurface() const
    {
        if (m_target.m_kind == Offscreen) {
            if (m_target.m_surface)
                return m_target.m_surface;
            hbAssertFailed(1088, fileCG25DRenderer2);
        }
        return (CGSurfaceQnx *)m_context.m_device;
    }
    CGSurfaceQnx *modelSurface() const
    {
        if (m_target.m_kind == Offscreen) {
            if (m_target.m_surface)
                return m_target.m_surface;
            hbAssertFailed(993, fileCG25DRenderer2);
        }
        return m_context.surface();
    }
    CScreenPoint viewOffset() const { return CScreenPoint((int)m_camera.viewMatrix()[2], (int)m_camera.viewMatrix()[5]); }

    int m_824;
    CGGlobeSurfaces m_surfaces;
    SGGlobeWindow m_area;
    int m_3364[3];
    int m_skyHeight;
    int m_horizon;
    float m_perspectiveMatrix[16];
    float m_projectionMatrix[16];
    int m_3512;
    CScreenPoint m_corners[4];
    int m_3548;
    float m_skyScale;
    CGGlobeCamera m_camera;
    int m_3832;
    CG25DImageInstanceGroup *m_group;
    CG2DGroupMap m_groups;
    int m_3880;
    CG25DHighlight m_highlight;
    CGGlobeBufferedRect m_bufferedRect;
    CG2DOverlay *m_overlay;
    SG25DTarget m_target;
    CScreenPoint m_viewCenter;
    CScreenRect m_surfaceArea;
    int m_hasSurface;
};

#endif
