/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-builtin */
/* asmtree-syms: _ZTV17CGGRImageInstance=0x09a0dc04 _ZTV21CGGRRectangleInstance=0x09a0dbcc _ZTV18CGGRBitmapInstance=0x09a0dbe8 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN17CGGRImageInstanceC2ERK11CScreenRectRK14CGSurfaceColorRK12CScreenPointS5_=0x0931eb54 _ZN21CGGRRectangleInstanceC1ERK11CScreenRectRK14CGSurfaceColorRK12CScreenPointS5_S5_=0x0931e2c8 _ZN18CGGRBitmapInstanceC1EP7CGImageRK11CScreenRectRK12CScreenPointfRK14CGSurfaceColorS7_SA_S7_=0x0931e8a8 __fpscr_values=0x09a61230 _ZN8CGAGLQnx20renderSolidRectangleEP12CGSurfaceQnxRK11CScreenRectRK14CGSurfaceColor=0x08d099e8 _ZN8CGAGLQnx15renderRectangleEP12CGSurfaceQnxRK11CScreenRectRK14CGSurfaceColor=0x08d0800c _ZN8CGAGLQnx12renderShadowEP14CGImageFactoryP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointRK14CGSurfaceColor=0x08d09d9c _ZN13CGGRImageList6renderEP8CGAGLQnxP12CGSurfaceQnxP7CGImageRK11CScreenRectRK12CScreenPointSB_RK14CGSurfaceColorif=0x08d0ef00 _ZNK17CGGRImageInstance6boundsEv=0x0931e2b4 _ZNK7CGImage6rotateERK11CScreenRectRK12CScreenPointP8CGVectorf=0x08d0f324 _ZN10CG3dBoundsC1Ev=0x080cd118 */
#include "CGGRImageInstance.h"

extern CGGRImageList imageList __asm__("d_09d0cb28");

CGGRRectangleInstance::CGGRRectangleInstance(const CScreenRect &area, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, const CGSurfaceColor &borderColor)
    : CGGRImageInstance(area, color, shadowOffset, shadowColor), m_borderColor(borderColor)
{
}

void CGGRRectangleInstance::draw(const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    CScreenRect area(m_area.origin() + offset, m_area.size());
    if (area.size().width() && area.size().height()) {
        graphics->renderSolidRectangle(surface, area, m_color);
        if (m_borderColor.alpha())
            graphics->renderRectangle(surface, area, m_borderColor);
    }
}

void CGGRRectangleInstance::drawShadow(CGImageFactory *factory, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    if (m_shadowOffset.x() || m_shadowOffset.y()) {
        CScreenRect area(m_area.origin() + offset, m_area.size());
        CScreenRect shadow(area.origin() + m_shadowOffset, area.size());
        drawShadow(graphics, factory, surface, shadow, m_shadowColor);
    }
}

void CGGRBitmapInstance::draw(const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    CScreenRect area(m_area.origin() + offset, m_area.size());
    imageList.render(graphics, surface, m_image, area, m_origin, m_centre, m_color, 1, m_rotation);
}

void CGGRBitmapInstance::drawShadow(CGImageFactory *factory, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface) const
{
    CScreenPoint shadowOffset = offset + m_shadowOffset;
    CScreenRect area(shadowOffset + m_area.origin(), m_area.size());
    graphics->renderShadow(factory, surface, m_image, area, m_origin, m_shadowColor);
}

CGGRImageInstance::CGGRImageInstance(const CScreenRect &area, const CGSurfaceColor &color, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor)
    : m_area(area), m_color(color), m_shadowOffset(shadowOffset), m_shadowColor(shadowColor),
      m_bounds(area | CScreenRect(area.origin() + shadowOffset, area.size()))
{
}
