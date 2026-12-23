/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-builtin */
/* asmtree-syms: _ZTV17CGGRImageInstance=0x09a0dc04 _ZTV21CGGRRectangleInstance=0x09a0dbcc _ZTV18CGGRBitmapInstance=0x09a0dbe8 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN17CGGRImageInstanceC2ERK11CScreenRectRK14CGSurfaceColorRK12CScreenPointS5_=0x0931eb54 _ZN21CGGRRectangleInstanceC1ERK11CScreenRectRK14CGSurfaceColorRK12CScreenPointS5_S5_=0x0931e2c8 _ZN18CGGRBitmapInstanceC1EP7CGImageRK11CScreenRectRK12SGGlobePointfRK14CGSurfaceColorRK12CScreenPointSA_SD_=0x0931e8a8 __fpscr_values=0x09a61230 _ZN8CGAGLQnx20renderSolidRectangleEP12CGSurfaceQnxRK11CScreenRectRK14CGSurfaceColor=0x08d099e8 _ZN8CGAGLQnx15renderRectangleEP12CGSurfaceQnxRK11CScreenRectRK14CGSurfaceColor=0x08d0800c _ZN8CGAGLQnx12renderShadowEP14CGImageFactoryP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointRK14CGSurfaceColor=0x08d09d9c _ZN13CGGRImageList6renderEP8CGAGLQnxP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointSB_RK14CGSurfaceColorif=0x08d0ef00 _ZNK21CGGRRectangleInstance4drawERK12CScreenPointP8CGAGLQnxP12CGSurfaceQnx=0x0931e348 _ZNK21CGGRRectangleInstance10drawShadowEP14CGImageFactoryRK12CScreenPointP8CGAGLQnxP12CGSurfaceQnx=0x0931e6c8 _ZNK18CGGRBitmapInstance4drawERK12CScreenPointP8CGAGLQnxP12CGSurfaceQnx=0x0931e830 _ZNK18CGGRBitmapInstance10drawShadowEP14CGImageFactoryRK12CScreenPointP8CGAGLQnxP12CGSurfaceQnx=0x0931e7bc _ZNK17CGGRImageInstance6boundsEv=0x0931e2b4 _ZNK7CGImage6rotateERK11CScreenRectRK12CScreenPointP8CGVectorf=0x08d0f324 _ZN10CG3dBoundsC1Ev=0x080cd118 */
#include "CGGRImageInstance.h"
#include "CG3dGeometry.h"
#include "CGGlobeRenderer.h"

extern CGGRImageList imageList __asm__("d_09d0cb28");

static inline CScreenRect moved(const CScreenRect &area, const CScreenPoint &offset)
{
    return CScreenRect(area.origin() + offset, area.size());
}

CGGRRectangleInstance::CGGRRectangleInstance(const CScreenRect &area, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, const CGSurfaceColor &borderColor)
    : CGGRImageInstance(area, color, shadowOffset, shadowColor), m_borderColor(borderColor)
{
}

void CGGRRectangleInstance::draw(const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    CScreenRect area = moved(m_area, offset);
    if (area.size().width() && area.size().height()) {
        graphics->renderSolidRectangle(surface, area, m_color);
        if (m_borderColor.alpha())
            graphics->renderRectangle(surface, area, m_borderColor);
    }
}

void CGGRRectangleInstance::drawShadow(CGImageFactory *factory, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    if (m_shadowOffset.x() || m_shadowOffset.y()) {
        CScreenRect shadow = moved(moved(m_area, offset), m_shadowOffset);
        drawShadow(graphics, factory, surface, shadow, m_shadowColor);
    }
}

void CGGRBitmapInstance::draw(const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    CScreenRect area = moved(m_area, offset);
    imageList.render(graphics, surface, m_image, area, m_origin, m_centre, m_color, 1, m_rotation);
}

void CGGRBitmapInstance::drawShadow(CGImageFactory *factory, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    CScreenRect area = moved(m_area, offset + m_shadowOffset);
    graphics->renderShadow(factory, surface, m_image, area, m_origin, m_shadowColor);
}

CGGRImageInstance::CGGRImageInstance(const CScreenRect &area, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor)
    : m_area(area), m_color(color), m_shadowOffset(shadowOffset), m_shadowColor(shadowColor),
      m_bounds(area | CScreenRect(area.origin() + shadowOffset, area.size()))
{
}

CGGRBitmapInstance::CGGRBitmapInstance(CGImage *image, const CScreenRect &area, const SGGlobePoint &origin, float rotation, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, const CScreenPoint &centre)
    : CGGRImageInstance(area, color, shadowOffset, shadowColor), m_image(image), m_origin((const CScreenPoint &)origin), m_centre(centre), m_rotation(rotation)
{
    if (rotation != 0 || m_centre.x() != nullScreenPoint.x() || m_centre.y() != nullScreenPoint.y()) {
        if (image) {
            CGVector corners[4];
            image->rotate(m_area, centre, corners, rotation);
            CG3dBounds bounds;
            for (int i = 0; i <= 3; i++)
                bounds.extend((const CG3dPoint2 &)corners[i]);
            CScreenRect rotated(CScreenPoint((int)bounds.left(), (int)bounds.top()), CScreenSize((int)(bounds.right() - bounds.left()), (int)(bounds.bottom() - bounds.top())));
            m_bounds = rotated | moved(rotated, shadowOffset);
        }
    }
}

