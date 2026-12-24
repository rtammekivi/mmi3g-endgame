/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN13CGGRTransformC1Ev=0x08d59844 */
#include "CGGRJobContext.h"
#include "CGGRTileRenderer.h"

static inline SGGRPoint operator*(const SGGRPoint &point, double factor)
{
    return SGGRPoint(point.x() * factor, point.y() * factor);
}

static inline SGGRPoint operator+(const SGGRPoint &a, const SGGRPoint &b)
{
    return SGGRPoint(a.x() + b.x(), a.y() + b.y());
}

static inline void subtract(CGGRTransform &result, const CGGRTransform &a, const CGGRTransform &b)
{
    result.m_values[0][0] = a.m_values[0][0] - b.m_values[0][0];
    result.m_values[0][1] = a.m_values[0][1] - b.m_values[0][1];
    result.m_values[1][0] = a.m_values[1][0] - b.m_values[1][0];
    result.m_values[1][1] = a.m_values[1][1] - b.m_values[1][1];
}

void CGGRTileRenderer::setScale(const CGGRTransform &transform, CGMapRenderTarget *target)
{
    SGGRPoint middle = SGGRPoint(target->width(), target->height()) * 0.5;
    SGGRPoint center = transform.inverse() * middle;
    CGGRTransform view(transform, CGGRTransform::Linear);
    CGGRTransform change;
    subtract(change, m_view, view);
    SGGRPoint offset = change * center + SGGRPoint(m_view.m_values[0][2], m_view.m_values[1][2]);
    view.translate(offset);
    m_view = view;
    float scale = transform.lineScale();
    float height = -scale;
    float x = m_screen.m_values[0][0] - scale;
    float y = m_screen.m_values[1][1] - height;
    double moveX = center.x() * x;
    double moveY = center.y() * y;
    m_screen.m_values[0][0] = scale;
    m_screen.m_values[0][1] = 0;
    m_screen.m_values[1][0] = 0;
    m_screen.m_values[1][1] = height;
    m_screen.m_values[0][2] += moveX;
    m_screen.m_values[1][2] += moveY;
}
