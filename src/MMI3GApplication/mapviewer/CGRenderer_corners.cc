/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CGAGLQnx11setClippingEP12CGSurfaceQnxRK11CScreenRect=0x08d09500 _ZN8CGAGLQnx15disableClippingEP12CGSurfaceQnx=0x08d09680 */
#include "CGAGLQnx.h"
#include "CGGRTransform.h"
#include "CGGlobeRenderer.h"

void CGGlobeRendererBase::transformCorners(SGGRPoint *corners, const CScreenRect &area, const CGGRTransform &transform) const
{
    if (!corners)
        return;
    corners[0] = transform * SGGRPoint(area.x(), area.bottom());
    corners[1] = transform * SGGRPoint(area.right(), area.bottom());
    corners[2] = transform * SGGRPoint(area.right(), area.y());
    corners[3] = transform * SGGRPoint(area.x(), area.y());
}

void CGGlobeRendererBase::mapCorners(CScreenPoint *corners) const
{
    if (!corners)
        return;
    corners[0] = CScreenPoint(0, 0);
    corners[1] = CScreenPoint(m_context.m_device->m_size.m_x - 1, 0);
    corners[2] = CScreenPoint(m_context.m_device->m_size.m_x - 1, m_context.m_device->m_size.m_y - 1);
    corners[3] = CScreenPoint(0, m_context.m_device->m_size.m_y - 1);
    for (int i = 0; i < 4; i++) {
        convertFromScreen(corners[i]);
        convertFromMap(corners[i]);
    }
}

void CGGlobeRendererBase::drawStyle(CGSurfaceQnx *surface, const CScreenRect &area)
{
    if (int isVisible = m_styles && area.size().width() && area.size().height()) {
        m_context.graphics()->setClipping(surface, area);
        m_styles->m_overlay->draw(this, m_context.graphics(), surface, area);
        m_context.graphics()->disableClipping(surface);
    }
}

void CGGlobeRendererBase::invertCorners(SGGRPoint *corners, const CGGRTransform &transform, float left, float top, float right, float bottom) const
{
    CGGRTransform inverse = transform.inverse();
    if (!corners)
        return;
    corners[0] = inverse * SGGRPoint(left, top);
    corners[1] = inverse * SGGRPoint(right, top);
    corners[2] = inverse * SGGRPoint(right, bottom);
    corners[3] = inverse * SGGRPoint(left, bottom);
}
