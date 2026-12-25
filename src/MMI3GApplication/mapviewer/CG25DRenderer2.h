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

struct SG25DMatrix;

class CG25DHighlight {
public:
    CG25DHighlight(int kind);
    ~CG25DHighlight();
    void resetArea() __asm__("FUN_09326810");
    const CScreenRect &area() const __asm__("FUN_09326d70");
    void setChanges(unsigned changes, int isChanged, int isIncomplete) __asm__("FUN_09326d82");
    void doNaming(CGGlobeSurface *graphics, const CGGlobeCamera &camera, const CGGlobeRendererBase *renderer, CGGRTile *const *tiles, unsigned count,
        const CScreenPoint &offset, unsigned zoom, const CGGlobeSigns &signs, int hasNewSigns) __asm__("FUN_09326e04");
    void release() __asm__("FUN_09326840");
    void setCamera(const double *transform, const SG25DMatrix &matrix, const CScreenSize &size) __asm__("FUN_093268d0");
    void extendTo(const CScreenRect &area) __asm__("FUN_09327260");
    void draw() __asm__("FUN_09326d54");

private:
    int m_0[12];
};

struct SGFacePosition;

struct SG25DMatrix {
    SG25DMatrix();
    SG25DMatrix(const SG25DMatrix &other);
    SG25DMatrix &operator=(const SG25DMatrix &other) __asm__("FUN_093c63da");
    SG25DMatrix operator*(const SG25DMatrix &other) const __asm__("FUN_093c6660");
    SGFacePosition operator*(const SGFacePosition &position) const __asm__("FUN_093c69d4");
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    void setTranslation(const SGFacePosition &offset) __asm__("FUN_093c6734");
    void setFrustum(float left, float right, float bottom, float top, float near, float far) __asm__("FUN_093c67ac");
    float at(int index) const { return m_values[index]; }
    operator const float *() const { return m_values; }

    float m_values[16];
};

struct SG25DPoint {
    SG25DPoint() : m_x(0), m_y(0) {}
    SG25DPoint(float x, float y) : m_x(x), m_y(y) {}
    SG25DPoint(const SG25DPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    SG25DPoint &operator=(const SG25DPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

struct SG25DCorner : SG25DPoint {
    SG25DCorner() {}
    ~SG25DCorner() {}
    using SG25DPoint::operator=;
};

struct SG25DBufferedRect {
    SG25DBufferedRect();

    int m_0[3];
    CGGlobeBufferedRect m_rect;
};

struct SG25DTarget {
    SG25DTarget(int kind);
    static int isValid(int isSet, const CGSurfaceQnx *surface) { return isSet && surface->size().width() && surface->size().height(); }
    int hasSurface() const { return isValid(m_surface != 0, m_surface); }
    int isSet() const { return m_surface != 0; }

    CG2DOverlayList m_overlays;
    int m_kind;
    CGSurfaceQnx *m_surface;
};

class CG25DRenderer2 : public CGGlobeRendererBase {
public:
    CG25DRenderer2(CGImageFactory *factory, CGAGLQnx *graphics, void *images, int unknown, CGSurfaceQnx *device, CGSurfaceQnx *painter,
        CGSurfaceQnx *listener, const CHBList<int> *configurations, CGSurfaceQnx *owner, int kind);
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
    void finishRender() __asm__("FUN_09309d6c");
    int render(CGGRTile *const *tiles, unsigned count, const CGGlobeCamera &camera, unsigned changes, int isForced, SGGlobeStyles *styles) __asm__("FUN_0930a688");
    void setCamera(const CGGlobeCamera &camera) __asm__("FUN_093087e0");
    void clearBuffer() __asm__("FUN_093085cc");
    void endMapDrawing() __asm__("FUN_09307380");
    void releaseSurface() __asm__("FUN_09306fe0");
    void createSurface(const CScreenSize &size) __asm__("FUN_09307b70");
    void fromMap(SGGlobePoint &point) const __asm__("FUN_093078f4");
    void unitsFromMap(SGGlobePoint &point) const __asm__("FUN_0930785c");
    void transform(SGGlobePosition &position) const __asm__("FUN_09307624");
    void visibleArea(CHBList<SGVisibleCorner> &corners, int &scale, const CGGlobeCamera &camera) const __asm__("FUN_0930a254");
    void cleanupSurface() __asm__("FUN_09306f20");

private:
    enum { Onscreen = 1, Offscreen = 2 };

    CGSurfaceQnx *bufferFor(int kind) const
    {
        if (kind == Onscreen) {
            if (m_target.m_surface)
                return m_target.m_surface;
            hbAssertFailed(156, fileCG25DRenderer2);
        }
        return m_context.surface();
    }
    int hasBuffer() const { return m_target.isSet() && m_buffer->size().width() && m_buffer->size().height(); }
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
    void beginScreen()
    {
        m_context.surface()->m_target.lock();
        m_context.graphics()->makeCurrent(m_context.surface());
        CScreenRect viewport(nullScreenPoint, m_context.surface()->size());
        m_context.graphics()->setViewport(m_context.surface(), viewport);
    }
    CScreenPoint viewOffset() const { return CScreenPoint((int)m_camera.viewMatrix()[2], (int)m_camera.viewMatrix()[5]); }

    int m_824;
    CGGlobeSurfaces m_surfaces;
    CScreenRect m_area;
    int m_nearWidth;
    float m_viewDistance;
    int m_farHeight;
    int m_skyHeight;
    int m_horizon;
    SG25DMatrix m_perspectiveMatrix;
    SG25DMatrix m_projectionMatrix;
    float m_eyeHeight;
    SG25DCorner m_corners[4];
    float m_scale;
    float m_pitch;
    CGGlobeCamera m_camera;
    int m_isFinished;
    CG25DImageInstanceGroup *m_group;
    CG2DGroupMap m_groups;
    unsigned m_tileCount;
    CG25DHighlight m_highlight;
    SG25DBufferedRect m_bufferedRect;
    CG2DOverlay *m_overlay;
    SG25DTarget m_target;
    CGSurfaceQnx *m_buffer;
    CScreenPoint m_viewCenter;
    CScreenRect m_surfaceArea;
    int m_hasSurface;
    int m_4028;
};

#endif
