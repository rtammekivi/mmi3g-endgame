/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGlobeGeometry.h"

void CGGlobeFrustum::setView(const CGGlobeVector &origin, const CGGlobeVector &direction, const CGGlobeVector &up)
{
    CGGlobeVector nearCenter;
    CGGlobeVector farCenter;
    CGGlobeVector x;
    CGGlobeVector y;
    CGGlobeVector z;
    m_origin = origin;
    z = -direction;
    x = up.cross(z);
    x.normalize();
    y = z.cross(x);
    y.normalize();
    nearCenter = origin - z * m_near;
    farCenter = origin - z * m_far;
    float oy = m_offset.y();
    float top = 1 - oy;
    float bottom = 1 + oy;
    float ox = m_offset.x();
    float right = 1 - ox;
    float left = 1 + ox;
    CGGlobeVector nearTopLeft = nearCenter + y * m_nearSize.y() * top - x * m_nearSize.x() * left;
    CGGlobeVector nearTopRight = nearCenter + y * m_nearSize.y() * top + x * m_nearSize.x() * right;
    CGGlobeVector nearBottomLeft = nearCenter - y * m_nearSize.y() * bottom - x * m_nearSize.x() * left;
    CGGlobeVector nearBottomRight = nearCenter - y * m_nearSize.y() * bottom + x * m_nearSize.x() * right;
    CGGlobeVector farTopLeft = farCenter + y * m_farSize.y() * top - x * m_farSize.x() * left;
    CGGlobeVector farTopRight = farCenter + y * m_farSize.y() * top + x * m_farSize.x() * right;
    CGGlobeVector farBottomLeft = farCenter - y * m_farSize.y() * bottom - x * m_farSize.x() * left;
    CGGlobeVector farBottomRight = farCenter - y * m_farSize.y() * bottom + x * m_farSize.x() * right;
    m_origin *= m_scale;
    nearTopLeft *= m_scale;
    nearTopRight *= m_scale;
    nearBottomLeft *= m_scale;
    nearBottomRight *= m_scale;
    farTopLeft *= m_scale;
    farTopRight *= m_scale;
    farBottomLeft *= m_scale;
    farBottomRight *= m_scale;
    m_planes[2].set(nearTopRight, nearTopLeft, farTopLeft);
    m_planes[3].set(nearBottomLeft, nearBottomRight, farBottomRight);
    m_planes[0].set(nearTopLeft, nearBottomLeft, farBottomLeft);
    m_planes[1].set(nearBottomRight, nearTopRight, farBottomRight);
    m_planes[4].set(nearTopLeft, nearTopRight, nearBottomRight);
    m_planes[5].set(farTopRight, farTopLeft, farBottomLeft);
}
