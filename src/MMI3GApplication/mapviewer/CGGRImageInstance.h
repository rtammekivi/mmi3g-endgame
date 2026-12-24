#ifndef CGGRIMAGEINSTANCE_H
#define CGGRIMAGEINSTANCE_H

#pragma interface

#include "CGAGLQnx.h"

CScreenRect operator|(const CScreenRect &a, const CScreenRect &b) __asm__("FUN_08d526e0");
CScreenRect operator&(const CScreenRect &a, const CScreenRect &b) __asm__("FUN_08cfd3e4");

extern const CScreenPoint nullScreenPoint __asm__("d_09a6c514");

struct SGGlobePoint;

class CGGRImageInstance {
public:
    CGGRImageInstance(const CScreenRect &area, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor);
    virtual ~CGGRImageInstance();
    virtual void draw(const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const = 0;
    virtual void drawShadow(CGImageFactory *factory, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const = 0;
    virtual const CScreenRect &bounds() const;
    const CScreenPoint &shadowOffset() const { return m_shadowOffset; }

protected:
    CScreenRect m_area;
    CGSurfaceColor m_color;
    CScreenPoint m_shadowOffset;
    CGSurfaceColor m_shadowColor;
    CScreenRect m_bounds;
};

class CGGRRectangleInstance : public CGGRImageInstance {
public:
    CGGRRectangleInstance(const CScreenRect &area, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, const CGSurfaceColor &borderColor);
    virtual ~CGGRRectangleInstance();
    virtual void draw(const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const;
    virtual void drawShadow(CGImageFactory *factory, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const;

private:
    void drawShadow(CGAGLQnx *graphics, CGImageFactory *factory, CGSurfaceQnx *surface, const CScreenRect &area, const CGSurfaceColor &color) const __asm__("FUN_0931e3c8");

    CGSurfaceColor m_borderColor;
};

class CGGRBitmapInstance : public CGGRImageInstance {
public:
    CGGRBitmapInstance(CGImage *image, const CScreenRect &area, const SGGlobePoint &origin, float rotation, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, const CScreenPoint &centre);
    virtual ~CGGRBitmapInstance();
    virtual void draw(const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const;
    virtual void drawShadow(CGImageFactory *factory, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const;

private:
    CGImage *m_image;
    CScreenPoint m_origin;
    CScreenPoint m_centre;
    float m_rotation;
};

typedef CHBList<CGGRImageInstance *> CGGRImageInstances;

template <> CGGRImageInstances::~CHBList();
template <> CGGRImageInstance *const &CGGRImageInstances::operator[](int index) const;
template <> void CGGRImageInstances::insert(int index, int count, CGGRImageInstance *const *values);

class CGGRImageInstanceGroup {
public:
    CGGRImageInstanceGroup(int kind) __asm__("FUN_0931ec58");
    virtual ~CGGRImageInstanceGroup();
    int count() const { return m_instances.count(); }
    int kind() const { return m_kind; }
    int isRedrawNeeded() const __asm__("FUN_0931ec0e");
    void clearRedraw() __asm__("FUN_0931ec1e");
    int isDrawn() const __asm__("FUN_0931ebec");
    const CScreenRect &bounds() const __asm__("FUN_0931ebfc");
    void intersect(const CScreenRect &area) __asm__("FUN_0931ece8");
    CGGRImageInstance *at(int index) const __asm__("FUN_0931ed54");
    int isOverlapping(const CGGRImageInstanceGroup &other) __asm__("FUN_0931ee40");
    void drawShadows(CGImageFactory *factory, const CScreenRect &area, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) __asm__("FUN_0931efa0");
    void draw(const CScreenRect &area, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) __asm__("FUN_0931f088");
    void append(CGGRImageInstance *instance) __asm__("FUN_0931f3e4");

private:
    void enter()
    {
        if (m_isBusy)
            *(int *)1 = 0;
        else
            m_isBusy = 1;
    }
    void leave()
    {
        if (!m_isBusy)
            *(int *)1 = 0;
        else
            m_isBusy = 0;
    }

    CGGRImageInstances m_instances;
    CScreenRect m_bounds;
    int m_isHidden;
    int m_40;
    int m_44;
    int m_kind;
    int m_isBusy;
};

#endif
